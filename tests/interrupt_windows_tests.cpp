// Windows integration test: compile with the same libraries as main.cpp,
// -municode and console subsystem (or /SUBSYSTEM:CONSOLE with MSVC).
// This exercises both ConPTY and pipe cancellation against a real child process.
#include "../src/main.cpp"
#include <cassert>
int wmain(int argc,wchar_t** argv){
    if(argc==4&&std::wstring(argv[1])==L"--child"){
        {std::ofstream out(fs::path(argv[2]),std::ios::binary|std::ios::trunc);out<<"partial output";}
        HANDLE ready=OpenEventW(EVENT_MODIFY_STATE,FALSE,argv[3]);
        if(ready){SetEvent(ready);CloseHandle(ready);}Sleep(20000);return 0;
    }
    instance=GetModuleHandleW(nullptr);wchar_t self[32768],temp[MAX_PATH],file[MAX_PATH];
    GetModuleFileNameW(nullptr,self,32768);GetTempPathW(MAX_PATH,temp);
    for(bool terminal:{false,true}){
        GetTempFileNameW(temp,L"upx",0,file);fs::path original=file;
        {std::ofstream out(original,std::ios::binary);out<<"complete original data";}
        auto snapshot=backups::prepare(original);abortRequested=false;
        auto name=L"Local\\UPXGUI_CANCEL_"+std::to_wstring(GetCurrentProcessId())+L"_"+std::to_wstring(terminal);
        HANDLE ready=CreateEventW(nullptr,TRUE,FALSE,name.c_str());assert(ready);bool observed=false;
        std::thread cancel([&]{observed=WaitForSingleObject(ready,5000)==WAIT_OBJECT_0;abortRequested=true;});
        auto started=std::chrono::steady_clock::now();
        auto result=run(self,{L"--child",original.wstring(),name},{},terminal,{},true);
        cancel.join();CloseHandle(ready);
        assert(observed&&result.started&&result.cancelled&&result.code==ERROR_CANCELLED);
        assert(std::chrono::steady_clock::now()-started<std::chrono::seconds(10));
        backups::restore(original,snapshot);backups::discard(snapshot);
        std::ifstream in(original,std::ios::binary);std::string restored{std::istreambuf_iterator<char>(in),{}};in.close();
        assert(restored=="complete original data"&&backups::find(original).empty());fs::remove(original);
    }
    return 0;
}
