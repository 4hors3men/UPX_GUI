#include "../src/profile.hpp"
#include <cassert>
#include <iostream>
void reject(const std::string& text){bool failed=false;try{profiles::load(text);}catch(const std::exception&){failed=true;}assert(failed);}
int main(){
 profiles::Profile p;p.compression.level=10;p.compression.algorithm=1;p.compression.filter=3;p.compression.filterId=L"0x49";
 p.compression.keepResource=L"ícone, recurso";p.action=1;p.recursive=true;p.english=true;p.dark=true;p.backup=false;
 for(auto f:profiles::flags)p.compression.*f.member=true;
 p.compression.allMethods=false;
 auto data=profiles::save(p);auto q=profiles::load(data);
 assert(profiles::save(q)==data);assert(q.dark);assert(profiles::save(profiles::load("\xEF\xBB\xBF"+data))==data);
 for(auto key:{"action","backup","compression","language","version"}){
  picojson::value json;assert(picojson::parse(json,data).empty());json.get<picojson::object>()[key]=picojson::value();reject(json.serialize());
 }
 reject(data+"garbage");reject(std::string(262145,' '));reject("{\"invalid\":\"\xff\"}");
 picojson::value json;assert(picojson::parse(json,data).empty());
 auto invalid=json;invalid.get("compression").get<picojson::object>()["level"]=picojson::value(13.0);reject(invalid.serialize());
 invalid=json;invalid.get<picojson::object>()["action"]=picojson::value(1.5);reject(invalid.serialize());
 invalid=json;invalid.get<picojson::object>()["extensions"]=picojson::value("");reject(invalid.serialize());
 invalid=json;invalid.get("compression").get<picojson::object>()["allMethods"]=picojson::value(true);reject(invalid.serialize());
 using namespace tracking;
 assert(barPercent("[****....] 12.0%")==50);assert(barPercent("100% complete")==-1);
 assert(barPercent("1000 -> 100 10% win64/pe file.exe")==-1);
 auto r=reading(" 2/4 [****....] 12.0%");assert(r.percent==50&&r.pass==2&&r.total==4);
 Terminal term;std::vector<std::string> lines;auto emit=[&](const std::string& l){lines.push_back(l);};
 std::string a="\x1b[2J\x1b[H[****....] 12.0%";term.feed(a.data(),a.size(),emit);assert(barPercent(lines.back())==50);
 a="\x1b[1;6";term.feed(a.data(),a.size(),emit);a="H**";term.feed(a.data(),a.size(),emit);assert(barPercent(lines.back())==75);
 a="\r\x1b[2K 1000 -> 100 10.0% win64/pe file.exe\r\n";term.feed(a.data(),a.size(),emit);
 core::Stats stats;assert(core::stats(lines.back(),stats)&&stats.format=="win64/pe");
 Terminal unicode;lines.clear();a="ação [****....] 12%";unicode.feed(a.data(),a.size(),emit);
 a="\x1b[1;11H**";unicode.feed(a.data(),a.size(),emit);assert(lines.back()=="ação [******..] 12%");
 // Batch fractions use frozen input sizes only; there is no clock or throughput input.
 Meter m;std::vector<Weight> weights={{100,L"pe"},{300,L"pe"},{50,L"pe"},{800,L"pe"},{450,L"pe"}};
 m.reset(weights);double done=0;
 for(int i=0;i<5;++i){m.start(i,i);assert(std::abs(m.snapshot().overall-done/1700)<1e-9);
  m.observe(50);auto snap=m.snapshot();assert(std::abs(snap.overall-(done+weights[i].bytes*.5)/1700)<1e-9);
  for(int repeat=0;repeat<100;++repeat)assert(m.snapshot().overall==snap.overall);
  m.finish();done+=weights[i].bytes;assert(std::abs(m.snapshot().overall-done/1700)<1e-9);
 }
 assert(m.snapshot().overall==1);
 m.reset({{123,L"pe"}});m.start(0,5);assert(m.snapshot().overall==0);
 for(int percent:{0,25,50,80,100}){m.observe(percent);auto snap=m.snapshot();assert(snap.overall==snap.current);}
 m.finish();assert(m.snapshot().overall==1&&m.snapshot().current==1);
 m.reset({{100,L"pe"},{900,L"pe"}});m.start(0,0);m.finish();assert(std::abs(m.snapshot().overall-.1)<1e-9);
 m.start(1,1);assert(std::abs(m.snapshot().overall-.1)<1e-9);m.observe(0,1,4);m.observe(50,2,4);auto snap=m.snapshot();
 assert(snap.current==.375);assert(std::abs(snap.overall-(100+900*.375)/1000)<1e-9);
 m.observe(10,1,4);assert(m.snapshot().overall==snap.overall);
 m.reset({{0,L""},{0,L""}});m.start(0,0);m.finish();assert(m.snapshot().overall==.5);
 // First emitted pass is 2/2 because the prior filter was skipped: start at 0, not 50.
 m.reset({{1024.0*1024*1024,L"win64/pe"}});m.start(0,0);m.observe(0,2,2);
 assert(m.snapshot().current==0&&m.snapshot().overall==0);
 m.observe(25,2,2);assert(m.snapshot().current==.25&&m.snapshot().overall==.25);
 m.observe(75,2,2);assert(m.snapshot().current==.75);m.finish();assert(m.snapshot().overall==1);
 // Normal consecutive passes still contribute their completed fraction.
 m.reset({{100,L"pe"}});m.start(0,0);m.observe(0,1,2);m.observe(50,1,2);assert(m.snapshot().overall==.25);
 m.observe(0,2,2);assert(m.snapshot().overall==.5);m.observe(50,2,2);assert(m.snapshot().overall==.75);
 // A gap between observed passes represents skipped work, not extra processed bytes.
 m.reset({{100,L"pe"}});m.start(0,0);m.observe(0,1,4);m.observe(0,3,4);assert(std::abs(m.snapshot().overall-1.0/3)<1e-9);
 m.start(0,0);m.observe(0,2,2);assert(m.snapshot().overall==0); // state resets per file
 // Prefix and bar redraw may arrive in separate chunks; do not pair new pass with old fill.
 Terminal redraw;std::vector<std::string> frames;
 auto capture=[&](const std::string& l){frames.push_back(l);};
 a="1/2 [********] 20.0% |";redraw.feed(a.data(),a.size(),capture);assert(frames.size()==1);
 a="\r1/2 [********] 20.0% |";redraw.feed(a.data(),a.size(),capture);assert(frames.size()==1);
 a="\r2/2 ";redraw.feed(a.data(),a.size(),capture);assert(frames.size()==1);
 a="[....";redraw.feed(a.data(),a.size(),capture);assert(frames.size()==1);
 a="....] 100.0% /";redraw.feed(a.data(),a.size(),capture);assert(frames.size()==2);
 auto next=reading(frames.back());assert(next.percent==0&&next.pass==2&&next.total==2);
 // UTF-8 names have more bytes than terminal cells; redraw boundaries use cells.
 Terminal accented;std::vector<std::string> localized;
 auto localizedEmit=[&](const std::string& l){localized.push_back(l);};
 a="ação 1/2 [********] 20.0% |";accented.feed(a.data(),a.size(),localizedEmit);
 a="\ração 2/2 ";accented.feed(a.data(),a.size(),localizedEmit);assert(localized.size()==1);
 a="[........] 100.0% /";accented.feed(a.data(),a.size(),localizedEmit);assert(localized.size()==2&&reading(localized.back()).percent==0);
 assert(core::differencePercent(100,250)==150);assert(core::difference(100,250)==150);
 assert(core::differencePercent(1000,250)==-75);assert(core::difference(1000,250)==-750);
 assert(core::differencePercent(250,1000)==300);assert(core::difference(250,1000)==750);
 assert(core::difference(250,250)==0);assert(core::differencePercent(250,250)==0);
 assert(core::difference(0,250)==250);assert(core::differencePercent(0,250)==0);
 // Reduced-byte totals retain their savings convention independently of grid differences.
 assert(core::reduction(1000,250)==750);
 assert(core::extensionLabel(L".eXe")==L"EXE");assert(core::extensionLabel(L"").empty());
 assert(core::isPE(L"win64/pe"));assert(!core::isPE(L"ELF64"));
 core::Options opts;opts.exact=true;opts.noTime=true;opts.overlay=1;
 auto args=core::arguments(opts,1);assert(std::find(args.begin(),args.end(),L"--exact")==args.end());
 assert(std::find(args.begin(),args.end(),L"--no-time")!=args.end());assert(std::find(args.begin(),args.end(),L"--overlay=copy")!=args.end());
 // Session persistence retains even a temporarily incompatible UI selection; manual profiles remain strict.
 p.compression.level=12;p.compression.algorithm=1;
 data=profiles::save(p,false);q=profiles::load(data,false);assert(profiles::save(q,false)==data);reject(data);
 profiles::Profile defaults;assert(defaults.compression.level==0&&!defaults.compression.exact&&defaults.action==0&&defaults.backup);
 assert(core::reduction(100,250)==-150);assert(core::reduction(1000,250)==750);
 core::BatchTotals totals({100,300,50});totals.record(0,100,40,true);totals.record(1,300,300,false);
 auto aggregate=totals.sum();assert(aggregate.unprocessed==350&&aggregate.processed==100&&aggregate.reduced==60);
 totals.record(2,50,150,true);aggregate=totals.sum();assert(aggregate.unprocessed==300&&aggregate.processed==150&&aggregate.reduced==-40);
 for(bool marked:{false,true})for(bool failed:{false,true}){
  assert(core::markedByCommand(1,marked,failed));assert(core::markedByCommand(2,marked,failed)==failed);
  assert(core::markedByCommand(3,marked,failed)==!marked);assert(!core::markedByCommand(4,marked,failed));
 }
 m.reset({{100,L"pe"}});m.start(0,0);m.observeBytes(0,0);assert(m.snapshot().current==0);
 m.observeBytes(250,1000);assert(m.snapshot().current==.25&&m.snapshot().overall==.25);
 m.observeBytes(100,1000);assert(m.snapshot().current==.25);
 m.observeBytes(1200,1000);assert(m.snapshot().current==.99);m.finish();assert(m.snapshot().current==1);
 m.reset({{100,L"pe"},{300,L"pe"}});m.start(0,0);m.observeBytes(500,1000);assert(m.snapshot().overall==.125);
 m.finish();m.start(1,1);m.observeBytes(500,1000);assert(m.snapshot().overall==.625);
 for(bool marked:{false,true})for(bool selected:{false,true})
  assert(core::markedByCommand(5,marked,false,selected)==(marked||selected));
 for(bool marked:{false,true})for(bool selected:{false,true})
  assert(core::markedByCommand(6,marked,false,selected)==(marked&&!selected));
 UnpackEstimate estimator;
 assert(estimator.duration(32*1024*1024)>estimator.duration(16*1024*1024));
 assert(UnpackEstimate::fraction(-1,10)==0&&UnpackEstimate::fraction(5,10)==.5&&UnpackEstimate::fraction(20,10)==.99);
 double original=estimator.duration(1000);estimator.record(1000,4.2,false);assert(estimator.duration(1000)==original);
 estimator.record(1000,4.2,true);assert(std::abs(estimator.duration(2000)-8.2)<1e-9);
 m.reset({{100,L"pe"}});m.start(0,0);m.estimate(.5);assert(m.snapshot().current==.5&&m.snapshot().overall==.5);
 m.estimate(.1);assert(m.snapshot().current==.5);m.estimate(1.5);assert(m.snapshot().current==.99);m.finish();assert(m.snapshot().current==1);
 // Cancelling an active file freezes its fraction; it must not complete the batch.
 m.reset({{1024,L"pe"}});m.start(0,0);m.observe(25);m.abort();
 assert(m.snapshot().interrupted&&!m.snapshot().running&&m.snapshot().completed==0);
 assert(m.snapshot().overall==.25&&m.snapshot().current==.25);
 m.reset({{100,L"pe"},{300,L"pe"}});m.start(0,0);m.finish();m.start(1,1);m.observe(50);m.abort();
 assert(m.snapshot().completed==1&&m.snapshot().overall==.625&&m.snapshot().current==.5);
 m.reset({{100,L"pe"}});m.start(0,0);m.abort();assert(m.snapshot().overall==0);
 m.start(0,0);assert(!m.snapshot().interrupted);m.finish();assert(m.snapshot().overall==1);
 std::cout<<"JSON round-trip/validation, terminal stream, size-weighted progress, single-file equality and session settings: PASS\n";
}
