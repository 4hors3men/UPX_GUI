#pragma once
#include <string>
#include <vector>
#include <map>
#include <functional>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cctype>
namespace tracking {
// UPX's printed percentage is a compression ratio. The [***...] fill is progress.
inline int barPercent(const std::string& line) {
 for(size_t a=0;(a=line.find('[',a))!=std::string::npos;++a){auto b=line.find(']',a+1);if(b==std::string::npos)break;
  auto n=b-a-1;if(n<8)continue;size_t stars=0;bool valid=true;
  for(size_t i=a+1;i<b;++i){if(line[i]=='*')++stars;else if(line[i]!='.')valid=false;}
  if(valid)return static_cast<int>(100*stars/n);
 }return -1;
}
struct Reading{int percent=-1,pass=0,total=0;};
inline Reading reading(const std::string& line){
 Reading r;r.percent=barPercent(line);if(r.percent<0)return r;
 auto bar=line.find('[');while(bar!=std::string::npos){auto end=line.find(']',bar+1);if(end!=std::string::npos&&barPercent(line.substr(bar,end-bar+1))>=0)break;bar=line.find('[',bar+1);}auto slash=line.rfind('/',bar);if(slash==std::string::npos)return r;
 auto a=slash;while(a&&line[a-1]==' ')--a;auto end=a;while(a&&isdigit(static_cast<unsigned char>(line[a-1])))--a;
 auto b=slash+1;while(b<bar&&line[b]==' ')++b;auto finish=b;while(finish<bar&&isdigit(static_cast<unsigned char>(line[finish])))++finish;
 if(a==end||b==finish)return r;
 try{int pass=std::stoi(line.substr(a,end-a)),total=std::stoi(line.substr(b,finish-b));
  if(pass>=1&&total>=pass&&total<=10000000){r.pass=pass;r.total=total;}}catch(...){}
 return r;
}
// Small VT screen model: ConPTY can send only changed cells, not complete lines.
class Terminal {
 static constexpr int width=240,height=40;
 using Line=std::vector<std::string>;
 std::vector<Line> screen=std::vector<Line>(height,Line(width," "));
 std::string utf8;int continuation=0;
 std::vector<std::string> last=std::vector<std::string>(height);
 std::vector<int> touched=std::vector<int>(height,-1);
 int x=0,y=0,state=0;std::string sequence;
 void down(){if(++y>=height){screen.erase(screen.begin());screen.emplace_back(width," ");last.erase(last.begin());last.emplace_back();touched.erase(touched.begin());touched.push_back(-1);y=height-1;}}
 void command(char final){
  x=std::clamp(x,0,width-1);y=std::clamp(y,0,height-1);
  std::vector<int> p;int n=0;bool have=false;
  for(char c:sequence){if(c>='0'&&c<='9'){n=std::min(9999,n*10+c-'0');have=true;}else if(c==';'){p.push_back(have?n:0);n=0;have=false;}}
  p.push_back(have?n:0);auto arg=[&](int i,int fallback){return i<static_cast<int>(p.size())&&p[i]?p[i]:fallback;};
  if(final=='H'||final=='f'){y=arg(0,1)-1;x=arg(1,1)-1;}
  else if(final=='A')y-=arg(0,1);else if(final=='B')y+=arg(0,1);else if(final=='C')x+=arg(0,1);else if(final=='D')x-=arg(0,1);
  else if(final=='G')x=arg(0,1)-1;else if(final=='d')y=arg(0,1)-1;
  else if(final=='K'){int from=p[0]==0?x:0,to=p[0]==1?x+1:width;std::fill(screen[y].begin()+from,screen[y].begin()+to," ");}
  else if(final=='J'){if(p[0]==2||p[0]==3)for(auto& r:screen)r.assign(width," ");else if(p[0]==0){std::fill(screen[y].begin()+x,screen[y].end()," ");for(int i=y+1;i<height;++i)screen[i].assign(width," ");}}
  x=std::clamp(x,0,width-1);y=std::clamp(y,0,height-1);
 }
 void flush(int i,const std::function<void(const std::string&)>& emit){
  std::string line;for(const auto& cell:screen[i])line+=cell;
  auto end=line.find_last_not_of(' ');line=end==std::string::npos?std::string():line.substr(0,end+1);
  if(line==last[i]){touched[i]=-1;return;}
  // A changed pass prefix can precede the rewritten bar in another pipe chunk.
  // Wait until the rewrite reaches the bar end/footer instead of combining it with old stars.
  auto previous=reading(last[i]),next=reading(line);
  if(previous.percent>=0&&next.percent>=0&&(next.pass!=previous.pass||next.total!=previous.total)){
   auto closing=line.find(']',line.find('['));int closingCell=-1;
   if(closing!=std::string::npos)for(size_t at=0;at<=closing;++at)if((static_cast<unsigned char>(line[at])&0xc0)!=0x80)++closingCell;
   if(closingCell>=0&&touched[i]<closingCell)return;
  }
  if(line!=last[i]){last[i]=line;touched[i]=-1;if(!line.empty())emit(line);}
 }
 void put(const std::string& cell){if(x>=width){x=0;down();}screen[y][x]=cell;touched[y]=std::max(touched[y],x++);}
public:
 void feed(const char* data,size_t size,const std::function<void(const std::string&)>& emit){
  for(size_t i=0;i<size;++i){unsigned char c=static_cast<unsigned char>(data[i]);
   if(state==1){if(c=='['){state=2;sequence.clear();}else if(c==']')state=3;else state=0;continue;}
   if(state==2){if(c>=0x40&&c<=0x7e){command(c);state=0;}else if(sequence.size()<100)sequence+=static_cast<char>(c);else state=0;continue;}
   if(state==3){if(c==7)state=0;else if(c==27)state=4;continue;}
   if(state==4){state=c=='\\'?0:3;continue;}
   if(c==27){state=1;continue;}if(c=='\r'){x=0;continue;}
   if(c=='\n'){flush(y,emit);down();continue;}if(c=='\b'){x=std::max(0,x-1);continue;}
   if(c=='\t'){x=std::min(width-1,(x/8+1)*8);continue;}
   if(c>=32){
    if(continuation){if((c&0xc0)==0x80){utf8+=static_cast<char>(c);if(!--continuation){put(utf8);utf8.clear();}continue;}put("?");utf8.clear();continuation=0;}
    if(c>=0xc2&&c<=0xf4){utf8=static_cast<char>(c);continuation=c<0xe0?1:c<0xf0?2:3;}
    else put(std::string(1,static_cast<char>(c)));
   }
  }
  for(int i=0;i<height;++i)flush(i,emit);
 }
};
struct Weight{double bytes=1;std::wstring format;};
struct Snapshot{double overall=0,current=-1;int stage=-1,row=-1,completed=0,total=0;bool running=false,interrupted=false;};
// Decompression only. The first file uses a provisional rate; successful files calibrate the batch.
class UnpackEstimate {
 double bytesDone=0,secondsDone=0;
public:
 double duration(uint64_t bytes)const{
  double rate=secondsDone>0?bytesDone/secondsDone:16.0*1024*1024;
  return .2+static_cast<double>(bytes)/std::max(1.0,rate);
 }
 static double fraction(double elapsed,double duration){return std::clamp(elapsed/std::max(.001,duration),0.0,.99);}
 void record(uint64_t bytes,double seconds,bool success){
  if(success&&bytes&&std::isfinite(seconds)&&seconds>0){bytesDone+=bytes;secondsDone+=std::max(.01,seconds-.2);}
 }
};
class Meter {
 std::vector<Weight> jobs;int active=-1,row=-1,stage=-1;double observed=-1;bool running=false,interrupted=false;int lastPass=0,skippedPasses=0;
public:
 void reset(std::vector<Weight> weights){jobs=std::move(weights);for(auto& w:jobs)w.bytes=std::max(0.0,w.bytes);active=row=stage=-1;observed=-1;running=false;interrupted=false;lastPass=skippedPasses=0;}
 void start(int position,int modelRow){active=position;row=modelRow;stage=-1;observed=-1;running=true;interrupted=false;lastPass=skippedPasses=0;}
 void observe(int p,int pass=0,int total=0){stage=std::clamp(p,0,100);
  double next=stage/100.0;
  if(total>0&&pass>=1&&pass<=total){
   // UPX numbers unsuccessful/useless filters as passes without emitting a bar.
   // Credit only observed passes; e.g. the first 2/2 at 0% must start at zero.
   if(!lastPass||pass<lastPass)skippedPasses=pass-1;
   else if(pass>lastPass)skippedPasses+=pass-lastPass-1;
   lastPass=pass;
   next=(pass-skippedPasses-1+stage/100.0)/std::max(1,total-skippedPasses);
  }
  observed=std::max(observed,std::clamp(next,0.0,.99));
 }
 // File extent / original metadata size: no elapsed-time extrapolation; completion is authoritative.
 void observeBytes(uint64_t bytes,uint64_t expected){
  double fraction=expected?static_cast<double>(bytes)/expected:0;
  observed=std::max(observed,std::clamp(fraction,0.0,.99));stage=-1;
 }
 void estimate(double fraction){observed=std::max(observed,std::clamp(fraction,0.0,.99));stage=-1;}
 void finish(){running=false;interrupted=false;}
 void abort(){running=false;interrupted=true;}
 Snapshot snapshot()const{
  Snapshot s;s.total=static_cast<int>(jobs.size());s.completed=active<0?0:active+(running||interrupted?0:1);s.row=row;s.stage=stage;s.running=running;s.interrupted=interrupted;
  s.current=active<0?0:(running||interrupted)?observed:1;
  double all=0,done=0;for(auto& w:jobs)all+=w.bytes;
  bool countOnly=all==0;if(countOnly)all=static_cast<double>(jobs.size());
  for(size_t i=0;i<jobs.size();++i){double weight=countOnly?1:jobs[i].bytes;
   if(static_cast<int>(i)<s.completed)done+=weight;
   else if((running||interrupted)&&static_cast<int>(i)==active)done+=weight*std::max(0.0,s.current);
  }
  s.overall=all>0?done/all:0;return s;
 }
};
}
