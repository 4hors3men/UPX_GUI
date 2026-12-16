#include "../src/i18n.hpp"
#include "../src/core.hpp"
#include <cassert>
#include <iostream>
int main() {
    using namespace i18n;
    for(const auto& e:catalog) {
        english=true;assert(std::wstring(tr(e.pt))==e.en);assert(std::wstring(tr(e.en))==e.en);
        english=false;assert(std::wstring(tr(e.en))==e.pt);assert(std::wstring(tr(e.pt))==e.pt);
    }
    std::wstring summary=L"Concluídos: 3/4 | Sucessos: 2 | Erros: 1 | Lote interrompido.";
    english=true;
    auto translated=status(summary);
    assert(translated==L"Completed: 3/4 | Successful: 2 | Errors: 1 | Batch stopped.");
    assert(status(L"47% (etapa UPX)")==L"47% (UPX stage)");
    assert(tr(L"--best")==std::wstring(L"--best"));
    english=false;assert(status(translated)==summary);
    assert(status(L"47% (UPX stage)")==L"47% (etapa UPX)");
    core::Options o;o.level=10;o.algorithm=1;o.icons=2;
    auto ptArgs=core::arguments(o,0);english=true;assert(core::arguments(o,0)==ptArgs);
    std::cout<<"Catalog entries round-trip; summaries, progress and language-independent UPX arguments: PASS\n";
}
