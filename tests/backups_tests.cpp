#include "../src/backups.hpp"
#include "../src/core.hpp"
#include <cassert>
#include <chrono>
#include <iostream>
void write(const std::filesystem::path& p,const char* s){std::ofstream(p)<<s;}
std::string read(const std::filesystem::path& p){std::ifstream f(p);return {std::istreambuf_iterator<char>(f),{}};}
template<class F>void fails(F f){bool failed=false;try{f();}catch(const std::exception&){failed=true;}assert(failed);}
int main(){
 namespace fs=std::filesystem;
 auto dir=fs::temp_directory_path()/std::to_string(std::chrono::steady_clock::now().time_since_epoch().count());fs::create_directory(dir);
 auto pendingFile=dir/"pending.exe";write(pendingFile,"original");
 auto pending=backups::prepare(pendingFile);assert(backups::find(pendingFile).empty());
 backups::discard(pending);assert(!fs::exists(pending)&&backups::find(pendingFile).empty());
 pending=backups::prepare(pendingFile);write(pendingFile,"compressed");auto saved=backups::publish(pendingFile,pending);
 assert(saved==fs::path(pendingFile.wstring()+L".UPX.bak"));
 assert(read(saved)=="original"&&read(pendingFile)=="compressed"&&!fs::exists(pending));
 pending=backups::prepare(pendingFile);auto saved2=backups::publish(pendingFile,pending);
 assert(saved2==fs::path(pendingFile.wstring()+L".1.UPX.bak")&&read(saved)=="original");
 pending=backups::prepare(pendingFile);backups::discard(pending);assert(backups::find(pendingFile).size()==2);
 assert(core::menuMnemonic(L"Todos",L'T')==L"&Todos");
 assert(core::menuMnemonic(L"Com erro",L'E')==L"Com &erro");
 assert(core::menuMnemonic(L"全部",L'T')==L"全部 (&T)");
 auto file=dir/"test.exe";write(file,"packed");assert(backups::find(file).empty());
 fails([&]{backups::restore(file,dir/"missing.bak");});assert(read(file)=="packed");
 write(dir/"test.exe.bak","first");write(dir/"test.exe.1.bak","second");write(dir/"test.exe.10.bak","latest");
 write(dir/"test.exe.other.bak","unrelated");write(dir/"test.exe.01.bak","unrelated");write(dir/"another.exe.bak","other");
 auto candidates=backups::find(file);assert(candidates.size()==3&&candidates.front().number==10);
 auto inventory=backups::inspect({file,pendingFile,dir/"no-backup.exe"});assert(inventory.count==5&&inventory.files.size()==3&&inventory.filesWithBackups==2);
 assert(inventory.files[0].size()==3&&inventory.files[1].size()==2);
 assert(backups::inspect({dir/"absent.exe"}).count==0&&backups::inspect({dir/"absent.exe"}).filesWithBackups==0);
 write(dir/"test.exe.11.bak","created after confirmation");
 assert(inventory.count==5&&inventory.files[0].size()==3);fs::remove(dir/"test.exe.11.bak");
 backups::restore(file,candidates.front().path);assert(read(file)=="latest");assert(read(candidates.front().path)=="latest");
 fs::remove(file);backups::restore(file,candidates.front().path);assert(read(file)=="latest");
 fs::remove(file);fs::create_directory(file);fails([&]{backups::restore(file,candidates.front().path);});assert(fs::is_directory(file));fs::remove(file);
 fs::create_symlink(dir/"another.exe.bak",file);fails([&]{backups::restore(file,candidates.front().path);});assert(read(dir/"another.exe.bak")=="other");fs::remove(file);
 backups::erase(candidates.front().path);assert(backups::find(file).size()==2);
 assert(fs::exists(dir/"test.exe.bak")&&fs::exists(dir/"test.exe.1.bak"));
 for(auto c:backups::find(file))backups::erase(c.path);
 assert(backups::find(file).empty());assert(fs::exists(dir/"test.exe.other.bak")&&fs::exists(dir/"another.exe.bak"));
 auto mixed=dir/"mixed.dll";write(mixed,"packed");
 write(dir/"mixed.dll.99.bak","legacy");write(dir/"mixed.dll.UPX.bak","first-new");write(dir/"mixed.dll.2.UPX.bak","latest-new");
 write(dir/"mixed.dll.other.UPX.bak","unrelated");write(dir/"mixed.dll.01.UPX.bak","unrelated");
 auto versions=backups::find(mixed);assert(versions.size()==3&&versions.front().number==2&&versions.front().tagged);
 backups::restore(mixed,versions.front().path);assert(read(mixed)=="latest-new");
 backups::erase(versions.front().path);assert(backups::find(mixed).size()==2);
 for(const auto& candidate:backups::find(mixed))backups::erase(candidate.path);
 assert(fs::exists(dir/"mixed.dll.other.UPX.bak")&&fs::exists(dir/"mixed.dll.01.UPX.bak"));
 assert(!core::matches(L"mixed.dll.UPX.bak",{L"*"}));assert(!core::matches(L"mixed.dll.2.upx.BAK",{L"*"}));
 // Forced-stop recovery uses a private snapshot even without permanent backups.
 auto interrupted=dir/"interrupted.exe";write(interrupted,"complete original data");
 auto recovery=backups::prepare(interrupted);write(interrupted,"partial output");
 backups::restore(interrupted,recovery);backups::discard(recovery);
 assert(read(interrupted)=="complete original data"&&backups::find(interrupted).empty()&&!fs::exists(recovery));
 auto oldBackup=backups::publish(interrupted,backups::prepare(interrupted));
 recovery=backups::prepare(interrupted);fs::remove(interrupted); // UPX may be between replacement operations
 backups::restore(interrupted,recovery);backups::discard(recovery);
 assert(read(interrupted)=="complete original data"&&read(oldBackup)=="complete original data");
 recovery=backups::prepare(interrupted);fs::remove(interrupted);fs::create_directory(interrupted);
 fails([&]{backups::restore(interrupted,recovery);});assert(read(recovery)=="complete original data");
 fs::remove(interrupted);backups::discard(recovery);
 core::BatchTotals totals({100,300,50,800,450});totals.record(0,100,40,true);totals.record(1,300,300,false);
 auto t=totals.sum();assert(t.resulting==1640&&t.successPercent()==50);
 assert(std::abs(t.failedPercent()-100.0*1600/1700)<1e-8);
 assert(std::abs(t.resultingPercent()-100.0*1640/1700)<1e-8);
 assert(t.total==1700&&t.attempted==2&&t.succeeded==1&&t.failed==1&&t.processed==100&&t.unprocessed==1600&&t.reduced==60);
 assert(std::abs(t.processedPercent()-100.0*100/1700)<1e-8);assert(std::abs(t.reductionPercent()-100.0*60/1700)<1e-8);
 core::BatchTotals empty({0});assert(empty.sum().processedPercent()==0&&empty.sum().reductionPercent()==0);
 core::BatchTotals unpack({20});unpack.record(0,20,100,true);assert(unpack.sum().reductionPercent()==-400);
 core::BatchTotals failedOnly({300});failedOnly.record(0,300,0,false,false);
 assert(failedOnly.sum().resulting==300&&failedOnly.sum().resultingPercent()==100&&failedOnly.sum().successPercent()==0);
 core::BatchTotals failedChanged({300});failedChanged.record(0,300,250,false,true);assert(failedChanged.sum().resulting==250);
 core::BatchTotals allSuccess({100,300});allSuccess.record(0,100,50,true);allSuccess.record(1,300,150,true);
 assert(allSuccess.sum().successPercent()==100&&allSuccess.sum().resulting==200&&allSuccess.sum().resultingPercent()==50);
 assert(empty.sum().successPercent()==0&&empty.sum().failedPercent()==0&&empty.sum().resultingPercent()==0);
 assert(unpack.sum().resulting==100&&unpack.sum().resultingPercent()==500);
 fs::remove_all(dir);std::cout<<"Backup restore/delete, unrelated files, missing backups, links, totals and cancellation: PASS\n";
}
