#pragma once
#include "core.hpp"
namespace output {
inline std::wstring trim(std::wstring text){
    auto first=text.find_first_not_of(L" \t\r\n");if(first==std::wstring::npos)return L"";
    return text.substr(first,text.find_last_not_of(L" \t\r\n")-first+1);
}
inline std::wstring description(std::wstring text,const std::wstring& path){
    text=trim(text);if(core::lower(text).rfind(L"upx:",0)!=0)return text;
    text=trim(text.substr(4));
    auto slash=path.find_last_of(L"/\\");
    for(const auto& name:{path,slash==std::wstring::npos?path:path.substr(slash+1)}){
        if(name.empty())continue;
        for(const auto& label:{name,L"\""+name+L"\""}){
            if(text.size()>label.size()&&text[label.size()]==L':'&&core::lower(text.substr(0,label.size()))==core::lower(label))
                return trim(text.substr(label.size()+1));
        }
    }
    return text;
}
struct Capture {
    std::wstring path;
    explicit Capture(std::wstring file=L""):path(std::move(file)){}
    std::wstring last,errors;
    void line(std::wstring text){
        text=description(std::move(text),path);
        auto start=text.find_first_not_of(L" \t\r\n");if(start==std::wstring::npos)return;
        text=text.substr(start,text.find_last_not_of(L" \t\r\n")-start+1);last=text;
        auto low=core::lower(text);
        if(low.find(L"exception")!=std::wstring::npos||low.find(L"error")!=std::wstring::npos){if(!errors.empty())errors+=L"; ";errors+=text;}
    }
    std::wstring message(bool success)const{return success?L"":!errors.empty()?errors:last;}
};
}
