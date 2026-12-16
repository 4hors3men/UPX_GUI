#include "../src/core.hpp"
#include <cassert>
#include <iostream>
int main(){
 using namespace core;
 assert(quote(L"a b")==L"\"a b\"");
 assert(quote(L"C:\\diretório\\")==L"\"C:\\diretório\\\\\"");
 assert(quote(L"a\"b")==L"\"a\\\"b\"");
 auto e=extensions(L"*.exe; DLL, .sys");
 assert(matches(L"PROGRAMA.EXE",e));assert(matches(L"driver.SYS",e));assert(!matches(L"readme.txt",e));
 assert(!matches(L"teste.exe.upxgui.bak.2",extensions(L"*")));
 assert(!matches(L"teste.~up",extensions(L"*")));
 Options o;o.level=10;o.algorithm=1;o.icons=1;o.filter=2;
 auto args=arguments(o,0);assert(std::find(args.begin(),args.end(),L"--best")!=args.end());
 assert(std::find(args.begin(),args.end(),L"--lzma")!=args.end());
 assert(std::find(args.begin(),args.end(),L"--compress-icons=0")!=args.end());
 assert(arguments(o,1)==std::vector<std::wstring>({L"--no-env",L"--no-color",L"-d"}));
 assert(arguments(o,2).back()==L"-t");assert(arguments(o,3).back()==L"-l");
 for(int n=1;n<=9;++n){o.level=n;auto a=arguments(o,0);assert(a[2]==L"-"+std::to_wstring(n));}
 Stats s;assert(stats("  500000 -> 150000 30.00% win64/pe file name.exe",s));assert(s.original==500000&&s.packed==150000&&s.format=="win64/pe");
 assert(stats("  500000 <- 150000 30.00% win64/pe file name.exe",s));assert(s.original==500000&&s.packed==150000);
 assert(stats("  500000 150000 30.00% win64/pe file name.exe",s));
 assert(!stats("123 error.exe",s));
 assert(progress(" 500000 -> 150000 30.00% win64/pe file name.exe")==-1);
 assert(progress(" [****....] 47.3%")==50);assert(progress("working")==-1);
 assert(progress("101%")==-1);assert(progress("100%")==-1);
 std::cout<<"Core: quoting, extension filters, action flags, levels, stats and progress passed.\n";
}
