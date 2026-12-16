#pragma once
#include <string>
#include <vector>
#include <sstream>
#include <cwctype>
#include <algorithm>
#include <cstdint>
#include "progress.hpp"

namespace core {
inline std::wstring lower(std::wstring s) {
    for (auto& c:s) c=static_cast<wchar_t>(std::towlower(c));
    return s;
}
// Windows CommandLineToArgvW / CRT quoting, including trailing backslashes.
inline std::wstring quote(const std::wstring& s) {
    std::wstring out=L"\""; size_t slashes=0;
    for (auto c:s) {
        if (c==L'\\') { ++slashes; continue; }
        if (c==L'\"') out.append(slashes*2+1,L'\\');
        else out.append(slashes,L'\\');
        slashes=0; out+=c;
    }
    out.append(slashes*2,L'\\'); return out+L"\"";
}
inline std::vector<std::wstring> extensions(std::wstring s) {
    for (auto& c:s) if (c==L';'||c==L','||c==L'\n') c=L' ';
    std::wistringstream in(lower(s)); std::vector<std::wstring> out; std::wstring t;
    while(in>>t) {
        if(t==L"*"||t==L"*.*") return {L"*"};
        if(t.rfind(L"*.",0)==0) t.erase(0,1);
        if(!t.empty() && t[0]!=L'.') t=L"."+t;
        out.push_back(t);
    }
    return out;
}
inline bool matches(const std::wstring& name,const std::vector<std::wstring>& ext) {
    auto n=lower(name);
    // Never sweep backups or temporary output into subsequent batches.
    if(n.find(L".upxgui.bak")!=std::wstring::npos ||
       (n.size()>=8&&n.substr(n.size()-8)==L".upx.bak") ||
       (n.size()>=4 && (n.substr(n.size()-4)==L".upx"||n.substr(n.size()-4)==L".~up"))) return false;
    for(const auto& e:ext) {
        if(e==L"*") return true;
        if(n.size()>=e.size()&&n.substr(n.size()-e.size())==e) return true;
    }
    return false;
}
inline std::wstring extensionLabel(std::wstring value){
    if(!value.empty()&&value[0]==L'.')value.erase(0,1);
    for(auto& c:value)c=static_cast<wchar_t>(std::towupper(c));return value;
}
inline int64_t difference(uint64_t before,uint64_t after){return static_cast<int64_t>(after)-static_cast<int64_t>(before);}
inline double differencePercent(uint64_t before,uint64_t after){
    if(!before)return 0;return 100.0*static_cast<double>(difference(before,after))/before;
}
inline bool isPE(const std::wstring& format){auto s=lower(format);return s==L"pe"||s.find(L"/pe")!=std::wstring::npos||s.find(L"pe/")==0;}
inline std::wstring menuMnemonic(const std::wstring& label,wchar_t key){
    std::wstring result;bool inserted=false;
    for(wchar_t c:label){
        if(!inserted&&std::towupper(c)==std::towupper(key)){result+=L'&';inserted=true;}
        if(c==L'&')result+=L'&';result+=c;
    }
    if(!inserted)result+=L" (&"+std::wstring(1,key)+L")";
    return result;
}
inline bool markedByCommand(unsigned command,bool marked,bool failed,bool selected=false){
    switch(command){case 1:return true;case 2:return failed;case 3:return !marked;case 4:return false;case 5:return marked||selected;case 6:return selected?false:marked;default:return marked;}
}
struct Options {
    int level=0, algorithm=0, filter=0;
    int icons=0, exports=0, resources=0, relocs=0, overlay=0;
    bool allMethods=false, exact=false, force=false, noTime=false;
    bool dos8086=false, noReloc=false, coff=false, le=false;
    bool ps8bit=false, ps8mib=false, bootOnly=false, noAlign=false;
    bool buildId=false, catchSegv=false;
    std::wstring filterId, keepResource;
};
inline std::vector<std::wstring> arguments(const Options& o,int action) {
    std::vector<std::wstring> a={L"--no-env",L"--no-color"};
    if(action) { a.push_back(action==1?L"-d":action==2?L"-t":L"-l");
        if(action==1){if(o.noTime)a.push_back(L"--no-time");if(o.overlay)a.push_back(o.overlay==1?L"--overlay=copy":o.overlay==2?L"--overlay=skip":L"--overlay=strip");}
        return a; }
    if(o.level>=1&&o.level<=9) a.push_back(L"-"+std::to_wstring(o.level));
    else if(o.level==10) a.push_back(L"--best");
    else if(o.level==11) a.push_back(L"--brute");
    else if(o.level==12) a.push_back(L"--ultra-brute");
    if(o.allMethods && o.level<11) a.push_back(L"--all-methods");
    const wchar_t* algorithms[]={L"",L"--lzma",L"--no-lzma",L"--nrv2b",L"--nrv2d",L"--nrv2e"};
    if(o.algorithm>0&&o.algorithm<6) a.push_back(algorithms[o.algorithm]);
    if(o.filter==1) a.push_back(L"--all-filters");
    if(o.filter==2) a.push_back(L"--no-filter");
    if(o.filter==3) a.push_back(L"--filter="+o.filterId);
    if(o.icons) a.push_back(L"--compress-icons="+std::to_wstring(o.icons-1));
    if(o.exports) a.push_back(L"--compress-exports="+std::to_wstring(o.exports-1));
    if(o.resources) a.push_back(L"--compress-resources=0");
    if(o.relocs) a.push_back(L"--strip-relocs="+std::to_wstring(o.relocs-1));
    if(o.overlay) a.push_back(o.overlay==1?L"--overlay=copy":o.overlay==2?L"--overlay=skip":L"--overlay=strip");
    if(!o.keepResource.empty()) a.push_back(L"--keep-resource="+o.keepResource);
    const std::pair<bool,const wchar_t*> flags[]={
        {o.exact,L"--exact"},{o.force,L"--force"},{o.noTime,L"--no-time"},
        {o.dos8086,L"--8086"},{o.noReloc,L"--no-reloc"},{o.coff,L"--coff"},
        {o.le,L"--le"},{o.ps8bit,L"--8-bit"},{o.ps8mib,L"--8mib-ram"},
        {o.bootOnly,L"--boot-only"},{o.noAlign,L"--no-align"},
        {o.buildId,L"--preserve-build-id"},{o.catchSegv,L"--catch-sigsegv"}
    };
    for(auto& f:flags) if(f.first) a.push_back(f.second);
    return a;
}
inline int64_t reduction(uint64_t before,uint64_t after){return static_cast<int64_t>(before)-static_cast<int64_t>(after);}
struct BatchTotals {
 struct Item{uint64_t before=0,after=0;bool success=false,attempted=false,afterKnown=false;};std::vector<Item> files;
 explicit BatchTotals(const std::vector<uint64_t>& sizes){for(auto n:sizes)files.push_back({n,0,false});}
 void record(size_t i,uint64_t before,uint64_t after,bool success,bool afterKnown=true){files.at(i)={before,after,success,true,afterKnown};}
 struct Result{uint64_t unprocessed=0,processed=0,total=0,attempted=0,succeeded=0,failed=0,resulting=0;int64_t reduced=0;
  double successPercent()const{return attempted?100.0*succeeded/attempted:0;}
  double failedPercent()const{return total?100.0*unprocessed/total:0;}
  double resultingPercent()const{return total?100.0*resulting/total:0;}
  double processedPercent()const{return total?100.0*processed/total:0;}
  double reductionPercent()const{return total?100.0*reduced/total:0;}
 };
 Result sum()const{Result r;for(auto& f:files){r.total+=f.before;r.resulting+=f.afterKnown?f.after:f.before;if(f.attempted){++r.attempted;if(f.success)++r.succeeded;else ++r.failed;}
  if(f.success){r.processed+=f.before;r.reduced+=reduction(f.before,f.after);}else r.unprocessed+=f.before;}return r;}

};
struct Stats { uint64_t original=0,packed=0; double ratio=0; std::string format; };
inline bool stats(const std::string& line,Stats& s) {
    std::istringstream in(line); uint64_t a,b; std::string arrow,r,fmt;
    if(!(in>>a>>arrow)) return false;
    if(arrow=="->"||arrow=="<-"||arrow=="=>") {
        if(!(in>>b>>r>>fmt)) return false;
    } else {
        // -l has no arrow: original packed ratio format name
        std::istringstream n(arrow); char extra;
        if(!(n>>b)||(n>>extra)||!(in>>r>>fmt)) return false;
    }
    if(r.empty()||r.back()!='%'||fmt.find('/')==std::string::npos) return false;
    try {s={a,b,std::stod(r),fmt};} catch(...) {return false;}
    return true;
}
// Percentage beside the UPX bar is ratio; derive progress only from its fill.
inline int progress(const std::string& line) {
    Stats s;if(stats(line,s))return -1;
    return tracking::barPercent(line);
}

} // namespace core
