#pragma once
#include "core.hpp"
#include "i18n.hpp"
#define PICOJSON_USE_LOCALE 0
#include "vendor/picojson.h"
#include "unicode.hpp"
namespace profiles {
struct Profile {core::Options compression;int action=0,language=0;bool backup=true,recursive=false,english=false,dark=false;std::wstring extensions=L"*.exe;*.dll;*.sys;*.ocx;*.cpl;*.scr;*.com;*.acm;*.ax";};
inline std::string encode(const std::wstring& s){return unicode::encode(s);}
inline std::wstring decode(const std::string& s){return unicode::decode<wchar_t>(s);}
struct Integer {const char* key;int core::Options::*member;int max;};
inline constexpr Integer integers[]={
 {"level",&core::Options::level,12},{"algorithm",&core::Options::algorithm,5},{"filter",&core::Options::filter,3},
 {"icons",&core::Options::icons,4},{"exports",&core::Options::exports,2},{"resources",&core::Options::resources,1},
 {"relocs",&core::Options::relocs,2},{"overlay",&core::Options::overlay,3}};
struct Flag{const char* key;bool core::Options::*member;};
inline constexpr Flag flags[]={
 {"allMethods",&core::Options::allMethods},{"exact",&core::Options::exact},{"force",&core::Options::force},{"noTime",&core::Options::noTime},
 {"dos8086",&core::Options::dos8086},{"noReloc",&core::Options::noReloc},{"coff",&core::Options::coff},{"le",&core::Options::le},
 {"ps8bit",&core::Options::ps8bit},{"ps8mib",&core::Options::ps8mib},{"bootOnly",&core::Options::bootOnly},{"noAlign",&core::Options::noAlign},
 {"buildId",&core::Options::buildId},{"catchSegv",&core::Options::catchSegv}};
inline int integer(const picojson::value& v,int max){if(!v.is<double>()||!std::isfinite(v.get<double>())||v.get<double>()<0||v.get<double>()>max||floor(v.get<double>())!=v.get<double>())throw std::runtime_error("Invalid numeric option");return static_cast<int>(v.get<double>());}
inline bool boolean(const picojson::value& v){if(!v.is<bool>())throw std::runtime_error("Invalid boolean option");return v.get<bool>();}
inline std::string string(const picojson::value& v){if(!v.is<std::string>())throw std::runtime_error("Invalid text option");auto s=v.get<std::string>();if(s.size()>4096||s.find('\0')!=std::string::npos)throw std::runtime_error("Invalid text length or NUL character");return s;}
inline void validate(const Profile& p) {
 if(p.language<0||p.language>8)throw std::runtime_error("Invalid language");
 auto& o=p.compression;
 if(core::extensions(p.extensions).empty())throw std::runtime_error("Empty extensions");
 if(o.filter==3){wchar_t* end=nullptr;auto n=wcstoul(o.filterId.c_str(),&end,0);if(o.filterId.empty()||!end||*end||n>255)throw std::runtime_error("Invalid custom filter ID");}
 if((o.level>=11||o.allMethods)&&(o.algorithm==1||o.algorithm>=3))throw std::runtime_error("Incompatible compression methods");
 if(o.level>=11&&o.filter>=2)throw std::runtime_error("Incompatible compression filters");
}
inline std::string save(const Profile& p,bool runnable=true){
 using picojson::value;using picojson::object;if(runnable)validate(p);object c;
 for(auto f:integers)c[f.key]=value(static_cast<double>(p.compression.*f.member));
 for(auto f:flags)c[f.key]=value(p.compression.*f.member);
 c["filterId"]=value(encode(p.compression.filterId));c["keepResource"]=value(encode(p.compression.keepResource));
 object root;root["format"]=value("UPX_GUI.profile");root["version"]=value(1.0);root["compression"]=value(c);
 root["action"]=value(static_cast<double>(p.action));root["backup"]=value(p.backup);root["recursive"]=value(p.recursive);
 root["darkMode"]=value(p.dark);root["extensions"]=value(encode(p.extensions));root["language"]=value(i18n::codes[p.language>=2?p.language:p.english?1:0]);return value(root).serialize(true)+"\n";
}
inline Profile load(std::string text,bool runnable=true){
 if(text.size()>262144)throw std::runtime_error("Profile exceeds 256 KiB");
 if(text.compare(0,3,"\xEF\xBB\xBF")==0)text.erase(0,3);
 // Validate encoding and bound nesting before handing untrusted JSON to the recursive parser.
 (void)decode(text);int depth=0;bool quoted=false,escape=false;
 for(char c:text){if(quoted){if(escape)escape=false;else if(c=='\\')escape=true;else if(c=='"')quoted=false;}else if(c=='"')quoted=true;else if(c=='{'||c=='['){if(++depth>16)throw std::runtime_error("Profile nesting too deep");}else if(c=='}'||c==']')--depth;}
 picojson::value root;std::string err;auto end=picojson::parse(root,text.begin(),text.end(),&err);
 while(end!=text.end()&&isspace(static_cast<unsigned char>(*end)))++end;
 if(!err.empty()||end!=text.end()||!root.is<picojson::object>())throw std::runtime_error("Invalid JSON");
 if(string(root.get("format"))!="UPX_GUI.profile"||integer(root.get("version"),1)!=1)throw std::runtime_error("Unsupported profile format/version");
 auto& c=root.get("compression");if(!c.is<picojson::object>())throw std::runtime_error("Missing compression object");Profile p;
 for(auto f:integers)if(c.contains(f.key))p.compression.*f.member=integer(c.get(f.key),f.max);
 for(auto f:flags)if(c.contains(f.key))p.compression.*f.member=boolean(c.get(f.key));
 if(c.contains("filterId"))p.compression.filterId=decode(string(c.get("filterId")));
 if(c.contains("keepResource"))p.compression.keepResource=decode(string(c.get("keepResource")));
 if(root.contains("darkMode"))p.dark=boolean(root.get("darkMode"));
 p.action=integer(root.get("action"),3);p.backup=boolean(root.get("backup"));p.recursive=boolean(root.get("recursive"));
 p.extensions=decode(string(root.get("extensions")));auto lang=string(root.get("language"));p.language=i18n::fromCode(lang);if(p.language<0)throw std::runtime_error("Invalid language");p.english=p.language!=0;
 if(runnable)validate(p);return p;
}
}
