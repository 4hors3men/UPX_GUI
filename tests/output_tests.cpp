#include "../src/output.hpp"
#include <cassert>
#include <iostream>
int main(){
 const std::wstring path=LR"(C:\Users\Caio Fonseca\arquivo.exe)";
 const std::wstring error=L"AlreadyPackedException: already packed by UPX.";
 assert(output::description(L"upx: "+path+L": "+error,path)==error);
 assert(output::description(L"upx: \""+path+L"\": "+error,path)==error);
 assert(output::description(L"upx: arquivo.exe: "+error,path)==error);
 assert(output::description(L"UPX: "+path+L": CantPackException: .NET files are not yet supported",path)==L"CantPackException: .NET files are not yet supported");
 assert(output::description(error,path)==error);
 assert(output::description(L"upx: error: invalid option",path)==L"error: invalid option");
 output::Capture labeled(path);labeled.line(L"upx: "+path+L": "+error);assert(labeled.message(false)==error);
 output::Capture c;c.line(L"UPX banner");c.line(L"  AlreadyPackedException: already packed by UPX. \r");c.line(L"Packed 0 files.");
 assert(c.message(false)==L"AlreadyPackedException: already packed by UPX.");assert(c.message(true).empty());
 output::Capture net;net.line(L"CantPackException: .NET files are not yet supported");net.line(L"\t");assert(net.message(false)==L"CantPackException: .NET files are not yet supported");
 output::Capture fallback;fallback.line(L"Cannot open input");assert(fallback.message(false)==L"Cannot open input");
 std::cout<<"UPX error extraction: PASS\n";
}
