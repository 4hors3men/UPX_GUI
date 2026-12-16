#pragma once
#include <filesystem>
#include <fstream>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <cwctype>
#ifdef _WIN32
#include <windows.h>
#endif
namespace backups {
namespace fs=std::filesystem;
inline bool regular(const fs::path& p){
#ifdef _WIN32
 auto a=GetFileAttributesW(p.c_str());
 if(a!=INVALID_FILE_ATTRIBUTES&&(a&FILE_ATTRIBUTE_REPARSE_POINT))return false;
#endif
 return fs::symlink_status(p).type()==fs::file_type::regular;
}
// Keep the original bytes privately until UPX reports success.
inline fs::path prepare(const fs::path& original){
 for(unsigned i=0;i<10000;++i){
  auto staged=fs::path(original.wstring()+L".upx-pending-"+std::to_wstring(i)+L".tmp");
  std::error_code error;
  if(fs::copy_file(original,staged,fs::copy_options::none,error))return staged;
  if(error!=std::errc::file_exists)throw fs::filesystem_error("Prepare backup",original,staged,error);
 }
 throw std::runtime_error("No free temporary backup filename");
}
inline void discard(const fs::path& staged){
 if(staged.empty())return;
#ifdef _WIN32
 auto attrs=GetFileAttributesW(staged.c_str());
 if(attrs!=INVALID_FILE_ATTRIBUTES&&(attrs&FILE_ATTRIBUTE_READONLY))
  if(!SetFileAttributesW(staged.c_str(),attrs&~FILE_ATTRIBUTE_READONLY))
   throw fs::filesystem_error("Remove temporary backup",staged,std::error_code(GetLastError(),std::system_category()));
#endif
 fs::remove(staged);
}
inline fs::path publish(const fs::path& original,const fs::path& staged){
 for(unsigned i=0;i<10000;++i){
  auto destination=fs::path(original.wstring()+(i?L"."+std::to_wstring(i):L"")+L".UPX.bak");
#ifdef _WIN32
  // MoveFile refuses an existing destination; never replace an older backup.
  if(MoveFileW(staged.c_str(),destination.c_str()))return destination;
  auto code=GetLastError();
  if(code!=ERROR_FILE_EXISTS&&code!=ERROR_ALREADY_EXISTS)
   throw fs::filesystem_error("Publish backup",staged,destination,std::error_code(code,std::system_category()));
#else
  std::error_code error;fs::create_hard_link(staged,destination,error);
  if(!error){fs::remove(staged);return destination;}
  if(error!=std::errc::file_exists)throw fs::filesystem_error("Publish backup",staged,destination,error);
#endif
 }
 throw std::runtime_error("No free backup filename");
}
struct Candidate{fs::path path;unsigned number;bool tagged=false;};
inline std::wstring lowerName(std::wstring name){for(auto& c:name)c=static_cast<wchar_t>(std::towlower(c));return name;}
inline std::vector<Candidate> find(const fs::path& original){
 std::vector<Candidate> result;auto base=lowerName(original.filename().wstring());
 for(const auto& entry:fs::directory_iterator(original.parent_path())){
  auto name=lowerName(entry.path().filename().wstring());
  for(const auto& suffix:{std::wstring(L".upx.bak"),std::wstring(L".bak")}){
   unsigned number=0;
   if(name!=base+suffix){
    auto prefix=base+L".";
    if(name.size()<=prefix.size()+suffix.size()||name.compare(0,prefix.size(),prefix)!=0||name.substr(name.size()-suffix.size())!=suffix)continue;
    auto digits=name.substr(prefix.size(),name.size()-prefix.size()-suffix.size());
    if(digits.empty()||digits[0]==L'0'||digits.size()>4||digits.find_first_not_of(L"0123456789")!=std::wstring::npos)continue;
    number=static_cast<unsigned>(std::stoul(digits));
   }
   if(!regular(entry.path()))throw std::runtime_error("Backup is not a regular file");
   result.push_back({entry.path(),number,suffix==L".upx.bak"});break;
  }
 }
 // Prefer the new family after migration, then its highest numbered version.
 std::sort(result.begin(),result.end(),[](const Candidate& a,const Candidate& b){return a.tagged!=b.tagged?a.tagged>b.tagged:a.number>b.number;});return result;
}
// Snapshot the exact candidates displayed in the deletion confirmation.
struct Inventory{std::vector<std::vector<Candidate>> files;size_t count=0,filesWithBackups=0;};
inline Inventory inspect(const std::vector<fs::path>& originals){
 Inventory result;for(const auto& original:originals){auto found=find(original);result.count+=found.size();if(!found.empty())++result.filesWithBackups;result.files.push_back(std::move(found));}return result;
}
// Stage a complete readable copy before removing the destination. Keep the backup.
inline void restore(const fs::path& original,const fs::path& backup){
 if(!regular(backup))throw std::runtime_error("Backup is not a regular file");
 auto type=fs::symlink_status(original).type();
 if(type!=fs::file_type::not_found&&!regular(original))throw std::runtime_error("Destination is not a regular file");
 fs::path staged;bool created=false;
 for(unsigned i=0;i<10000;++i){
  staged=original;staged+=L".upx-restore-"+std::to_wstring(i)+L".tmp";
  std::error_code error;
  if(fs::copy_file(backup,staged,fs::copy_options::none,error)){created=true;break;}
  if(error!=std::errc::file_exists){throw fs::filesystem_error("Stage backup",backup,staged,error);}
 }
 if(!created)throw std::runtime_error("No free restoration temporary filename");
 try{fs::remove(original);}catch(...){std::error_code ignored;fs::remove(staged,ignored);throw;}
 // On failure preserve both the original backup and the staged copy for recovery.
 fs::rename(staged,original);
}
inline void erase(const fs::path& p){
 if(!regular(p))throw std::runtime_error("Backup is not a regular file");
 if(!fs::remove(p))throw std::runtime_error("Backup disappeared before deletion");
}
}
