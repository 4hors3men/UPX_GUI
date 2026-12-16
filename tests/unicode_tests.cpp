#include "../src/profile.hpp"
#include <cassert>
#include <iostream>
template<class F> void rejects(F f){bool rejected=false;try{f();}catch(const std::range_error&){rejected=true;}assert(rejected);}
int main(){
 const std::string text=u8"Caio — ação 中文 हिन्दी Русский 🌐";
 assert(unicode::encode(unicode::decode<char16_t>(text))==text);
 assert(unicode::encode(unicode::decode<char32_t>(text))==text);
 assert(profiles::encode(profiles::decode(text))==text);
 assert(profiles::encode(profiles::decode(std::string("a\0b",3)))==std::string("a\0b",3));
 assert(profiles::decode("").empty());
 for(auto bad:{"\x80","\xC0\x80","\xE0\x80\x80","\xED\xA0\x80","\xF4\x90\x80\x80","\xF0\x9F","\xE2x\x80","\xFF"})
  rejects([&]{profiles::decode(bad);});
 rejects([]{unicode::encode(std::u16string(1,0xD800));});
 rejects([]{unicode::encode(std::u16string(1,0xDC00));});
 rejects([]{unicode::encode(std::u16string{0xD800,u'A'});});
 rejects([]{unicode::encode(std::u32string(1,0x110000));});
 profiles::Profile p;p.compression.keepResource=profiles::decode(text);
 assert(profiles::load(profiles::save(p)).compression.keepResource==p.compression.keepResource);
 std::cout<<"Unicode UTF-8/16/32, invalid sequences and JSON round-trip: PASS\n";
}
