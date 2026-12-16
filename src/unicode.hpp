#pragma once
#include <cstdint>
#include <stdexcept>
#include <string>

// Strict UTF-8 conversion, independent of locale and deprecated codecvt APIs.
// Supports UTF-16 (Windows wchar_t) and UTF-32 (portable test hosts).
namespace unicode {
template<class Wide> std::string encode(const std::basic_string<Wide>& input) {
    static_assert(sizeof(Wide)==2||sizeof(Wide)==4,"Unsupported character width");
    std::string out;
    for(size_t i=0;i<input.size();++i){
        uint32_t c=static_cast<uint32_t>(input[i]);
        if constexpr(sizeof(Wide)==2){
            if(c>=0xD800&&c<=0xDBFF){
                if(++i==input.size())throw std::range_error("Incomplete UTF-16 surrogate pair");
                uint32_t low=static_cast<uint32_t>(input[i]);
                if(low<0xDC00||low>0xDFFF)throw std::range_error("Invalid UTF-16 surrogate pair");
                c=0x10000+((c-0xD800)<<10)+(low-0xDC00);
            }
        }
        if(c>0x10FFFF||(c>=0xD800&&c<=0xDFFF))throw std::range_error("Invalid Unicode scalar");
        if(c<0x80)out+=static_cast<char>(c);
        else if(c<0x800){out+=static_cast<char>(0xC0|(c>>6));out+=static_cast<char>(0x80|(c&63));}
        else if(c<0x10000){out+=static_cast<char>(0xE0|(c>>12));out+=static_cast<char>(0x80|((c>>6)&63));out+=static_cast<char>(0x80|(c&63));}
        else {out+=static_cast<char>(0xF0|(c>>18));out+=static_cast<char>(0x80|((c>>12)&63));out+=static_cast<char>(0x80|((c>>6)&63));out+=static_cast<char>(0x80|(c&63));}
    }
    return out;
}
template<class Wide> std::basic_string<Wide> decode(const std::string& input) {
    static_assert(sizeof(Wide)==2||sizeof(Wide)==4,"Unsupported character width");
    std::basic_string<Wide> out;
    for(size_t i=0;i<input.size();){
        uint32_t c=static_cast<unsigned char>(input[i++]);
        unsigned remaining=0;uint32_t minimum=0;
        if(c<0x80){}
        else if(c>=0xC2&&c<=0xDF){c&=31;remaining=1;minimum=0x80;}
        else if(c>=0xE0&&c<=0xEF){c&=15;remaining=2;minimum=0x800;}
        else if(c>=0xF0&&c<=0xF4){c&=7;remaining=3;minimum=0x10000;}
        else throw std::range_error("Invalid UTF-8 leading byte");
        if(input.size()-i<remaining)throw std::range_error("Incomplete UTF-8 sequence");
        while(remaining>0){
            --remaining;
            auto next=static_cast<unsigned char>(input[i++]);
            if((next&0xC0)!=0x80)throw std::range_error("Invalid UTF-8 continuation");
            c=(c<<6)|(next&63);
        }
        if(c<minimum||c>0x10FFFF||(c>=0xD800&&c<=0xDFFF))throw std::range_error("Invalid UTF-8 scalar");
        if constexpr(sizeof(Wide)==2){
            if(c>=0x10000){c-=0x10000;out+=static_cast<Wide>(0xD800+(c>>10));out+=static_cast<Wide>(0xDC00+(c&1023));continue;}
        }
        out+=static_cast<Wide>(c);
    }
    return out;
}
}
