#include "../src/csv.hpp"
#include "../src/profile.hpp"
#include <cassert>
#include <iostream>
int main(){
 auto rows=csvio::parse("\xef\xbb\xbfName;Path\r\n\"semi;colon\";\"C:\\a\"\"b.exe\"\r\n\"two\nlines\";\"D:\\x.dll\"\r\n");
 assert(rows.size()==3&&rows[1][0]=="semi;colon"&&rows[1][1]=="C:\\a\"b.exe"&&rows[2][0]=="two\nlines");
 for(auto bad:{"a;b\n1\n","a;b\n\"unclosed","a;b\n\"x\"z;y",""}){bool rejected=false;try{csvio::parse(bad);}catch(...){rejected=true;}assert(rejected);}
 for(int lang=0;lang<9;++lang){
  i18n::setLanguage(lang);profiles::Profile p;p.language=lang;p.english=lang!=0;
  auto loaded=profiles::load(profiles::save(p));assert(loaded.language==lang);
  for(auto key:{L"Arquivo",L"Caminho",L"Comprimido",L"Descomprimido",L"Teste OK",L"Consultado",L"Na fila",L"Não iniciado",L"Erro / não processado",L"Erro"})
   assert(i18n::canonical(i18n::tr(key))==key);
  for(size_t i=0;i<std::size(i18n::catalog);++i)assert(wcslen(i18n::translated(i,lang))>0);
  auto header=i18n::tr(L"Arquivo;Status;Progresso;Antes (bytes);Depois (bytes);Diferença (bytes);Ratio (%);")+std::wstring(i18n::tr(L"Diferença (%)"))+i18n::tr(L";Formato;Extensão;Caminho\r\n");
  auto newHeader=i18n::tr(L"Arquivo;Status;Progresso;Antes (bytes);Depois (bytes);Diferença (bytes);Ratio (%);")+std::wstring(i18n::tr(L"Diferença (%)"))+L";"+i18n::tr(L"Formato")+L";"+i18n::tr(L"Extensão")+L";"+i18n::tr(L"Detalhes (output)")+L";"+i18n::tr(L"Caminho")+L"\r\n";
  assert(std::wstring(i18n::tr(L"Detalhes (output)")).find(L"(output)")!=std::wstring::npos);
  auto newer=csvio::parse(profiles::encode(newHeader));assert(newer[0].size()==12);
  assert(i18n::canonical(profiles::decode(newer[0][10]))==L"Detalhes (output)");
  assert(i18n::canonical(profiles::decode(newer[0].back()))==L"Caminho");
  auto parsed=csvio::parse(profiles::encode(header));assert(parsed[0].size()==11);
  assert(i18n::canonical(profiles::decode(parsed[0][0]))==L"Arquivo");assert(i18n::canonical(profiles::decode(parsed[0][10]))==L"Caminho");
 }
 i18n::setLanguage(1);assert(std::wstring(i18n::tr(L"Marcar"))==L"Mark");
 std::cout<<"CSV quoting/validation, nine-language headers, status identity and profile persistence: PASS\n";
}
