#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>
#include <commdlg.h>
#include <shlobj.h>
#include <shellapi.h>

#include <algorithm>

namespace Gdiplus {
    using std::min;
    using std::max;
}

#include <gdiplus.h>
#include <filesystem>
#include <thread>
#include <chrono>
#include <atomic>
#include <memory>
#include <set>
#include <map>
#include <functional>
#include <fstream>
#include <iomanip>
#include <mutex>
#include <optional>
#include <numeric>
#include "profile.hpp"
#include "theme.hpp"
#include "core.hpp"
#include "i18n.hpp"
#include "csv.hpp"
#include "backups.hpp"
#include "output.hpp"
#include "shell_context.hpp"
using i18n::tr;

namespace fs=std::filesystem;
constexpr UINT EVENT=WM_APP+1;
enum {UPX=100,UPXBROWSE,FILES,FOLDER,REMOVE,CLEAR,SOURCES,RECURSE,EXTENSIONS,SCAN,
      LEVEL,ALGORITHM,FILTER,ADVANCED,BACKUP,ACTION,START,STOP,MARK,REMOVEGRID,
      GRID,LOG,OVERALL,CURRENT,STATUS,COMMAND,EXPORT,HELP,ABOUT,LANGUAGE,SAVEPROFILE,LOADPROFILE,FILEPROGRESS,SPLITTER,KEEPSETTINGS,RESETSETTINGS,THEME,IMPORTCSV,BACKUPMENU,CLEARLOG,ABORTNOW,STOPAFTER,CONTEXTMENU};
// One binding table drives dispatch and translated hover hints.
struct Shortcut {wchar_t key;bool control;int target;int action;const wchar_t* caption;bool unmodified=false;bool shift=false;};
constexpr Shortcut shortcuts[]={
    {L'C',false,CLEAR,-1,L"Limpar lista"},{L'L',false,SCAN,-1,L"Listar arquivos"},
    {L'S',false,START,-1,L"Iniciar"},{L'P',false,STOP,-1,L"Parar execução"},
    {L'E',false,EXPORT,-1,L"Exportar…"},{L'I',false,IMPORTCSV,-1,L"Importar…"},
    {L'R',false,REMOVEGRID,-1,L"Remover"},{L'M',false,MARK,-1,L"Marcar"},
    {L'B',false,BACKUPMENU,-1,L"Backups…"},{L'X',false,CONTEXTMENU,-1,L"Menu contexto"},{L'G',false,CLEARLOG,-1,L"Limpar log"},
    {L'O',false,ADVANCED,-1,L"Opções avançadas…"},{L'T',true,THEME,-1,L"Tema escuro"},
    {L'F',false,SAVEPROFILE,-1,L"Perfis…"},{L'A',false,FILES,-1,L"Adicionar arquivos…"},
    {L'D',false,FOLDER,-1,L"Adicionar diretório…"},{VK_F1,false,ABOUT,-1,L"Sobre",true},
    {L'B',true,BACKUP,-1,L"Realizar backup"},
    {L'C',true,ACTION,0,L"Comprimir"},{L'D',true,ACTION,1,L"Descomprimir"},
    {L'T',true,ACTION,2,L"Testar integridade",false,true},{L'L',true,ACTION,3,L"Consultar (UPX -l)"}
};
HWND win=nullptr,advanced=nullptr,loading=nullptr; HINSTANCE instance; HFONT font,logFont; int dpi=96;
std::map<int,HWND> controls; std::vector<fs::path> sources; fs::path selfPath,iniPath;
core::Options options; std::thread worker; std::atomic<bool> stopRequested{false},abortRequested{false};
std::map<HWND,std::wstring> captions;
std::map<HWND,std::vector<std::wstring>> comboCaptions;
int currentRow=-1;
HWND languageTip=nullptr,shortcutTip=nullptr;
std::map<int,std::wstring> shortcutHints;
int sourceHeight=88;bool sizingSources=false;int splitterStart=0,splitterHeight=88;
std::map<HWND,RECT> originalLayout;
bool singleFileProgress=false,layoutReady=false;
ULONG_PTR graphicsToken=0;IStream* globeStream=nullptr;Gdiplus::Bitmap* globeImage=nullptr;
bool busy=false,dirty=true,closing=false; std::wstring logText;

constexpr UINT_PTR TIMER_PROGRESS=1;
constexpr UINT_PTR TIMER_CONTEXT_BATCH=2;
constexpr ULONG_PTR COPYDATA_CONTEXT_FILES=0x55505843; // 'UPXC'
shellctx::Mode pendingContextMode=shellctx::Mode::None;
std::vector<fs::path> pendingContextFiles;

struct Row {
    fs::path path; std::wstring status=tr(L"Na fila"),progress=L"—",format=L"—",detailMessage,detailStatus;
    std::optional<DWORD> exitCode;
    uint64_t before=0,after=0,original=0,packed=0; bool finalSize=false,hasStats=false,failed=false;double progressValue=-1;
};
std::vector<Row> rows;
std::mutex meterMutex;tracking::Meter meter;bool processingBatch=false,rebuildingGrid=false;
int sortColumn=-1;bool sortAscending=true;
int gridIndex(int model){LVFINDINFOW find{};find.flags=LVFI_PARAM;find.lParam=model;return ListView_FindItem(controls[GRID],-1,&find);}
int modelIndex(int gridRow){LVITEMW it{};it.mask=LVIF_PARAM;it.iItem=gridRow;if(!ListView_GetItem(controls[GRID],&it))return -1;return static_cast<int>(it.lParam);}
void sortGrid(int column,bool toggle=true);
void updateBackupActions();
void layout(int width,int height);
void progressLayout(bool single);
void syncProgressLayout();
std::wstring detectFormat(const fs::path& path) {
    std::ifstream in(path,std::ios::binary);unsigned char h[64]{};if(!in.read(reinterpret_cast<char*>(h),64))return L"—";
    if(h[0]=='M'&&h[1]=='Z'){
        uint32_t off=static_cast<uint32_t>(h[60])|(static_cast<uint32_t>(h[61])<<8)|(static_cast<uint32_t>(h[62])<<16)|(static_cast<uint32_t>(h[63])<<24);
        if(off<=16*1024*1024){in.seekg(off);unsigned char pe[6]{};if(in.read(reinterpret_cast<char*>(pe),6)&&pe[0]=='P'&&pe[1]=='E'&&pe[2]==0&&pe[3]==0){
            auto machine=pe[4]|(pe[5]<<8);if(machine==0x8664)return L"win64/pe";if(machine==0x14c)return L"win32/pe";if(machine==0xaa64)return L"PE/ARM64";return L"PE";}}
        return L"MZ";
    }
    if(h[0]==127&&h[1]=='E'&&h[2]=='L'&&h[3]=='F')return h[4]==2?L"ELF64":L"ELF32";
    return L"—";
}
struct Event {
    int kind=0,index=-1,completed=0,total=0; // 0 log, 1 scan result, 2 row, 3 finished, 4 progress
    Row row; std::vector<Row> scanned; std::wstring text,totals; int percent=-1;bool notify=false,interrupted=false;
};
void post(Event e) { auto p=new Event(std::move(e)); if(!PostMessageW(win,EVENT,0,reinterpret_cast<LPARAM>(p))) delete p; }
int scale(int n){return MulDiv(n,dpi,96);}
std::wstring txt(HWND h) { int n=GetWindowTextLengthW(h); std::wstring s(n+1,L'\0'); GetWindowTextW(h,s.data(),n+1); s.resize(n); return s; }
std::wstring txt(int id){return txt(controls[id]);}
void set(int id,const std::wstring& s){
    if(id==STATUS||id==CURRENT){
        std::wstring line;bool separator=false;
        for(wchar_t c:s){if(c==L'\r'||c==L'\n'){separator=true;continue;}
            if(separator){if(!line.empty())line+=L" | ";separator=false;}line+=c;}
        SetWindowTextW(controls[id],line.c_str());
    }else SetWindowTextW(controls[id],s.c_str());
    if(id==FILEPROGRESS&&singleFileProgress)ShowWindow(controls[id],SW_HIDE);
}
bool checked(HWND h){return SendMessageW(h,BM_GETCHECK,0,0)==BST_CHECKED;}
bool checked(int id){return checked(controls[id]);}
void check(HWND h,bool b){SendMessageW(h,BM_SETCHECK,b?BST_CHECKED:BST_UNCHECKED,0);}
int choice(HWND h){return static_cast<int>(SendMessageW(h,CB_GETCURSEL,0,0));}
int choice(int id){return choice(controls[id]);}
void select(HWND h,int n){SendMessageW(h,CB_SETCURSEL,n,0);}
std::wstring wide(const std::string& s) {
    if(s.empty()) return {};
    UINT cp=CP_UTF8; DWORD flags=MB_ERR_INVALID_CHARS;
    int n=MultiByteToWideChar(cp,flags,s.data(),static_cast<int>(s.size()),nullptr,0);
    if(!n){cp=CP_OEMCP; flags=0; n=MultiByteToWideChar(cp,flags,s.data(),static_cast<int>(s.size()),nullptr,0);}
    std::wstring w(n,L'\0'); MultiByteToWideChar(cp,flags,s.data(),static_cast<int>(s.size()),w.data(),n); return w;
}
std::string utf8(const std::wstring& s) {
    int n=WideCharToMultiByte(CP_UTF8,0,s.data(),static_cast<int>(s.size()),nullptr,0,nullptr,nullptr);
    std::string b(n,'\0'); WideCharToMultiByte(CP_UTF8,0,s.data(),static_cast<int>(s.size()),b.data(),n,nullptr,nullptr); return b;
}
std::wstring errorText(DWORD code=GetLastError()) {
    wchar_t* p=nullptr; FormatMessageW(FORMAT_MESSAGE_ALLOCATE_BUFFER|FORMAT_MESSAGE_FROM_SYSTEM|FORMAT_MESSAGE_IGNORE_INSERTS,
        nullptr,code,i18n::localeIds[i18n::active()],reinterpret_cast<wchar_t*>(&p),0,nullptr);
    if(!p)FormatMessageW(FORMAT_MESSAGE_ALLOCATE_BUFFER|FORMAT_MESSAGE_FROM_SYSTEM|FORMAT_MESSAGE_IGNORE_INSERTS,nullptr,code,0,reinterpret_cast<wchar_t*>(&p),0,nullptr);
    std::wstring s=p?p:tr(L"Erro do Windows"); if(p) LocalFree(p); return s+L" ("+std::to_wstring(code)+L")";
}
struct NoteContent {std::wstring text;bool about=false;};
INT_PTR CALLBACK noteProc(HWND h,UINT m,WPARAM w,LPARAM l){
    if(auto result=theme::message(h,m,w,l))return *result;
    if(m==WM_INITDIALOG){
        auto content=reinterpret_cast<const NoteContent*>(l);auto message=&content->text;RECT work;SystemParametersInfoW(SPI_GETWORKAREA,0,&work,0);
        int width=std::min(scale(650),static_cast<int>(work.right-work.left)-scale(40));
        int left=scale(content->about?88:20);
        HDC dc=GetDC(h);auto old=SelectObject(dc,font);RECT textRect{0,0,width-left-scale(20),0};
        DrawTextW(dc,message->c_str(),-1,&textRect,DT_CALCRECT|DT_WORDBREAK|DT_NOPREFIX);SelectObject(dc,old);ReleaseDC(h,dc);
        int textHeight=std::max(scale(40),static_cast<int>(textRect.bottom));int height=std::min(textHeight+scale(110),static_cast<int>(work.bottom-work.top)-scale(40));
        RECT owner;GetWindowRect(win,&owner);int x=std::clamp(static_cast<int>(owner.left+(owner.right-owner.left-width)/2),static_cast<int>(work.left),static_cast<int>(work.right)-width);
        int y=std::clamp(static_cast<int>(owner.top+(owner.bottom-owner.top-height)/2),static_cast<int>(work.top),static_cast<int>(work.bottom)-height);
        SetWindowPos(h,nullptr,x,y,width,height,SWP_NOZORDER);
        RECT client;GetClientRect(h,&client);
        HWND label=CreateWindowExW(0,L"STATIC",message->c_str(),WS_CHILD|WS_VISIBLE|SS_LEFT|SS_NOPREFIX,left,scale(16),client.right-left-scale(20),client.bottom-scale(70),h,nullptr,instance,nullptr);
        if(content->about){
            auto icon=LoadImageW(instance,MAKEINTRESOURCEW(101),IMAGE_ICON,scale(48),scale(48),LR_SHARED);
            HWND picture=CreateWindowExW(0,L"STATIC",nullptr,WS_CHILD|WS_VISIBLE|SS_ICON|SS_REALSIZECONTROL,scale(20),scale(16),scale(48),scale(48),h,nullptr,instance,nullptr);
            SendMessageW(picture,STM_SETICON,reinterpret_cast<WPARAM>(icon),0);
            SendMessageW(h,WM_SETICON,ICON_SMALL,reinterpret_cast<LPARAM>(LoadIconW(instance,MAKEINTRESOURCEW(101))));
            SendMessageW(h,WM_SETICON,ICON_BIG,reinterpret_cast<LPARAM>(icon));
        }
        HWND button=CreateWindowExW(0,L"BUTTON",L"OK",WS_CHILD|WS_VISIBLE|WS_TABSTOP|BS_DEFPUSHBUTTON,(client.right-scale(90))/2,client.bottom-scale(44),scale(90),scale(28),h,reinterpret_cast<HMENU>(IDOK),instance,nullptr);
        SendMessageW(label,WM_SETFONT,reinterpret_cast<WPARAM>(font),TRUE);SendMessageW(button,WM_SETFONT,reinterpret_cast<WPARAM>(font),TRUE);theme::apply(h);SetFocus(button);return FALSE;
    }
    if(m==WM_COMMAND&&(LOWORD(w)==IDOK||LOWORD(w)==IDCANCEL)){EndDialog(h,IDOK);return TRUE;}
    if(m==WM_CLOSE){EndDialog(h,IDOK);return TRUE;}return FALSE;
}
void note(const std::wstring& s,bool about=false) {
    NoteContent content{s,about};
    struct Template {DLGTEMPLATE dialog;WORD menu=0,windowClass=0;wchar_t title[8]=L"UPX GUI";} t{};
    t.dialog.style=WS_POPUP|WS_CAPTION|WS_SYSMENU|DS_MODALFRAME;t.dialog.cx=420;t.dialog.cy=120;
    if(DialogBoxIndirectParamW(instance,&t.dialog,win,noteProc,reinterpret_cast<LPARAM>(&content))==-1)MessageBoxW(win,s.c_str(),L"UPX GUI",MB_OK|MB_ICONINFORMATION);
}
std::wstring number(uint64_t n){return std::to_wstring(n);}
std::wstring percent(double n){std::wostringstream s; s<<std::fixed<<std::setprecision(2)<<n<<L"%"; return s.str();}
HWND make(HWND parent,const wchar_t* cls,const wchar_t* title,DWORD style,int id,int x,int y,int w,int h,DWORD ex=0) {
    if(wcscmp(cls,L"COMBOBOX")==0)style|=CBS_OWNERDRAWFIXED|CBS_HASSTRINGS;
    HWND c=CreateWindowExW(ex,cls,title,WS_CHILD|WS_VISIBLE|style,scale(x),scale(y),scale(w),scale(h),parent,
        reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),instance,nullptr);
    SendMessageW(c,WM_SETFONT,reinterpret_cast<WPARAM>(font),TRUE);
    if(parent==win&&(wcscmp(cls,L"STATIC")==0||wcscmp(cls,L"BUTTON")==0))captions[c]=title;
    return c;
}
HWND add(const wchar_t* cls,const wchar_t* title,DWORD style,int id,int x,int y,int w,int h,DWORD ex=0) {
    HWND c=make(win,cls,title,style,id,x,y,w,h,ex); if(id)controls[id]=c; return c;
}
void items(HWND h,std::initializer_list<const wchar_t*> list) {
    if(GetParent(h)==win)comboCaptions[h]=std::vector<std::wstring>(list.begin(),list.end());
    for(auto s:list)SendMessageW(h,CB_ADDSTRING,0,reinterpret_cast<LPARAM>(s));select(h,0);
    // Keep long items readable in the dropdown even when the closed combo is
    // narrow (main window): same 310 width applyLanguage() already uses.
    RECT r;if(GetWindowRect(h,&r)&&(r.right-r.left)<scale(310))SendMessageW(h,CB_SETDROPPEDWIDTH,scale(310),0);
}
void appendLog(const std::wstring& s) {
    logText+=s;
    // Do not disturb the native edit control while the user drags a selection.
    if(GetCapture()==controls[LOG])return;
    DWORD first=0,last=0;SendMessageW(controls[LOG],EM_GETSEL,reinterpret_cast<WPARAM>(&first),reinterpret_cast<LPARAM>(&last));
    bool preserve=GetFocus()==controls[LOG]||first!=last;
    int top=static_cast<int>(SendMessageW(controls[LOG],EM_GETFIRSTVISIBLELINE,0,0));
    if(!preserve&&logText.size()>1500000){logText.erase(0,logText.size()-1200000);}
    set(LOG,logText);
    if(preserve){
        SendMessageW(controls[LOG],EM_SETSEL,first,last);
        int current=static_cast<int>(SendMessageW(controls[LOG],EM_GETFIRSTVISIBLELINE,0,0));
        SendMessageW(controls[LOG],EM_LINESCROLL,0,top-current);
    }else{
        SendMessageW(controls[LOG],EM_SETSEL,logText.size(),logText.size());
        SendMessageW(controls[LOG],EM_SCROLLCARET,0,0);
    }
}
LRESULT CALLBACK logProc(HWND h,UINT m,WPARAM w,LPARAM l,UINT_PTR,DWORD_PTR){
    auto result=DefSubclassProc(h,m,w,l);
    if(m==WM_LBUTTONUP||m==WM_CAPTURECHANGED)appendLog(L"");
    return result;
}

void cell(int i,int col,const std::wstring& s){int v=gridIndex(i);if(v>=0)ListView_SetItemText(controls[GRID],v,col,const_cast<wchar_t*>(s.c_str()));}
std::wstring outputDetail(const Row& r){
    auto text=r.detailMessage;
    if(r.exitCode){if(!text.empty())text+=L" - ";text+=tr(L"Código de saída: ")+std::to_wstring(*r.exitCode)+L" | "+tr(r.detailStatus);}
    return text;
}
void paintRow(int i) {
    const Row& r=rows[i]; cell(i,0,r.path.filename().wstring());cell(i,1,tr(r.status));cell(i,2,i18n::status(r.progress));
    cell(i,3,number(r.before));cell(i,4,r.finalSize?number(r.after):L"—");
    cell(i,5,r.finalSize?std::to_wstring(core::difference(r.before,r.after)):L"—");
    cell(i,6,r.finalSize&&r.before?percent(100.0*r.after/r.before):L"—");
    cell(i,7,r.finalSize&&r.before?percent(core::differencePercent(r.before,r.after)):L"—");
    cell(i,8,r.format);cell(i,9,core::extensionLabel(r.path.extension().wstring()));cell(i,10,r.path.wstring());cell(i,11,outputDetail(r));
}
void fillGrid() {
    rebuildingGrid=true;ListView_DeleteAllItems(controls[GRID]);
    for(size_t i=0;i<rows.size();++i) {
        LVITEMW it{};it.mask=LVIF_TEXT|LVIF_PARAM;it.lParam=static_cast<LPARAM>(i);it.iItem=static_cast<int>(i);it.pszText=const_cast<wchar_t*>(L"");
        ListView_InsertItem(controls[GRID],&it); ListView_SetCheckState(controls[GRID],static_cast<int>(i),TRUE); paintRow(static_cast<int>(i));
    }
    rebuildingGrid=false;if(sortColumn>=0)sortGrid(sortColumn,false);updateBackupActions();syncProgressLayout();
}
int CALLBACK compareRows(LPARAM left,LPARAM right,LPARAM) {
    const Row& a=rows.at(static_cast<size_t>(left));const Row& b=rows.at(static_cast<size_t>(right));
    auto cmp=[](auto x,auto y){return x<y?-1:x>y?1:0;};int result=0;
    if(sortColumn>=2&&sortColumn<=7){
        auto value=[](const Row& r,int col)->std::optional<double>{
            if(col==2)return r.progressValue>=0?std::optional<double>(r.progressValue):std::nullopt;
            if(col==3)return static_cast<double>(r.before);
            if(!r.finalSize)return std::nullopt;if(col==4)return static_cast<double>(r.after);
            if(col==5)return static_cast<double>(core::difference(r.before,r.after));
            if(!r.before)return std::nullopt;double ratio=100.0*r.after/r.before;return col==6?ratio:core::differencePercent(r.before,r.after);
        };
        auto x=value(a,sortColumn),y=value(b,sortColumn);
        if(!x||!y){if(!x&&!y)return cmp(left,right);return x?-1:1;} // Missing values last in either direction.
        result=cmp(*x,*y);
    }else{
        auto value=[](const Row& r,int col){switch(col){case 0:return r.path.filename().wstring();case 1:return tr(r.status);case 8:return r.format;case 9:return r.path.extension().wstring();case 11:return outputDetail(r);default:return r.path.wstring();}};
        result=cmp(core::lower(value(a,sortColumn)),core::lower(value(b,sortColumn)));
    }
    return result?(sortAscending?result:-result):cmp(left,right);
}
void sortGrid(int column,bool toggle) {
    if(column<0||column>=12)return;
    if(toggle)sortAscending=column==sortColumn?!sortAscending:true;
    sortColumn=column;ListView_SortItems(controls[GRID],compareRows,0);
    HWND header=ListView_GetHeader(controls[GRID]);
    for(int i=0;i<12;++i){HDITEMW item{};item.mask=HDI_FORMAT;Header_GetItem(header,i,&item);
        item.fmt&=~(HDF_SORTUP|HDF_SORTDOWN);if(i==column)item.fmt|=sortAscending?HDF_SORTUP:HDF_SORTDOWN;Header_SetItem(header,i,&item);}
}
void setProgress(int id,double fraction) {
    int value=static_cast<int>(std::clamp(fraction,0.0,1.0)*10000+.5);
    SetWindowLongPtrW(controls[id],GWLP_USERDATA,value);
    set(id,percent(value/100.0));InvalidateRect(controls[id],nullptr,FALSE);
}
void drawProgress(const DRAWITEMSTRUCT& item) {
    RECT r=item.rcItem;int value=static_cast<int>(GetWindowLongPtrW(item.hwndItem,GWLP_USERDATA));
    HDC dc=item.hDC;int saved=SaveDC(dc);SetBkMode(dc,TRANSPARENT);SelectObject(dc,font);
    HBRUSH background=CreateSolidBrush(theme::dark?RGB(48,57,69):RGB(225,236,248));FillRect(dc,&r,background);DeleteObject(background);
    RECT filled=r;
    filled.right=r.left+MulDiv(r.right-r.left,value,10000);
    HBRUSH blue=CreateSolidBrush(RGB(0,105,200));FillRect(dc,&filled,blue);DeleteObject(blue);
    auto label=txt(item.hwndItem);SetTextColor(dc,theme::dark?theme::text():RGB(20,45,75));DrawTextW(dc,label.c_str(),-1,&r,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    IntersectClipRect(dc,filled.left,filled.top,filled.right,filled.bottom);SetTextColor(dc,RGB(255,255,255));
    DrawTextW(dc,label.c_str(),-1,&r,DT_CENTER|DT_VCENTER|DT_SINGLELINE);RestoreDC(dc,saved);
}
void updateProgress() {
    if(!processingBatch)return;tracking::Snapshot s;
    {std::lock_guard<std::mutex> lock(meterMutex);s=meter.snapshot();}
    setProgress(OVERALL,s.overall);setProgress(FILEPROGRESS,std::max(0.0,s.current));
    if(choice(ACTION)==1&&s.running){
        set(FILEPROGRESS,percent(std::max(0.0,s.current)*100)+tr(L" (estimado)"));
        set(OVERALL,percent(s.overall*100)+tr(L" (estimado)"));
    }
    int currentFile=s.running?std::min(s.total,s.completed+1):s.completed;
    if(!stopRequested)set(STATUS,tr(L"Lote: ")+std::to_wstring(currentFile)+L"/"+std::to_wstring(s.total)+tr(L" arquivos | ")+percent(s.overall*100));
    if(!s.running||s.row<0||s.row>=static_cast<int>(rows.size()))return;
    auto& row=rows[s.row];
    if(s.current>=0){row.progressValue=s.current*100;row.progress=percent(row.progressValue)+tr(choice(ACTION)==1?L" (estimado)":L" (UPX)");}
    else {row.progressValue=-1;row.progress=tr(choice(ACTION)==1?L"Descomprimindo…":L"Aguardando progresso do UPX…");}
    cell(s.row,2,row.progress);
    std::wstring detail=row.path.filename().wstring()+L" — "+row.progress;
    if(s.stage>=0)detail+=tr(L" | Etapa UPX (Geral): ")+std::to_wstring(s.stage)+L"%";
    set(CURRENT,detail);
}

void updateCommand() {
    options.level=choice(LEVEL); options.algorithm=choice(ALGORITHM); options.filter=choice(FILTER);
    std::wstring s=L"upx"; for(auto& a:core::arguments(options,choice(ACTION)))s+=L" "+a;
    s+=tr(L" \"arquivo\""); set(COMMAND,s);
    bool c=choice(ACTION)==0 && !busy;
    for(int id:{LEVEL,ALGORITHM,FILTER}) EnableWindow(controls[id],c);
    EnableWindow(controls[ADVANCED],!busy&&choice(ACTION)<2);
    if(controls.count(GRID)){LVCOLUMNW column{};column.mask=LVCF_TEXT;column.pszText=const_cast<wchar_t*>(tr(L"Diferença (%)"));ListView_SetColumn(controls[GRID],7,&column);
        HDC dc=GetDC(controls[GRID]);auto old=SelectObject(dc,font);SIZE size{};
        const wchar_t* longest=tr(L"Diferença (%)");GetTextExtentPoint32W(dc,longest,static_cast<int>(wcslen(longest)),&size);
        SelectObject(dc,old);ReleaseDC(controls[GRID],dc);
        if(ListView_GetColumnWidth(controls[GRID],7)<size.cx+scale(32))ListView_SetColumnWidth(controls[GRID],7,size.cx+scale(32));}
    EnableWindow(controls[BACKUP],!busy&&choice(ACTION)<2);
}
void dirtyQueue(){dirty=true;EnableWindow(controls[START],FALSE);set(STATUS,tr(L"Clique em Listar arquivos para aplicar as origens e extensões."));}
void refreshSources() {
    SendMessageW(controls[SOURCES],LB_RESETCONTENT,0,0);
    for(auto& p:sources)SendMessageW(controls[SOURCES],LB_ADDSTRING,0,reinterpret_cast<LPARAM>(p.c_str()));
    dirtyQueue();
}
void addSource(const fs::path& p) {
    std::error_code ec;auto a=fs::absolute(p,ec).lexically_normal();if(ec)return;
    for(auto& old:sources)if(core::lower(old.wstring())==core::lower(a.wstring()))return;
    sources.push_back(a);
}
void ingestDrop(HDROP drop) {
    if(busy||!IsWindowEnabled(win))return;
    UINT count=DragQueryFileW(drop,0xFFFFFFFF,nullptr,0);
    for(UINT i=0;i<count;++i){UINT n=DragQueryFileW(drop,i,nullptr,0);if(!n)continue;
        std::wstring path(n+1,L'\0');if(DragQueryFileW(drop,i,path.data(),n+1)){path.resize(n);addSource(fs::path(path));}}
    if(count)refreshSources();
}
class FileDropTarget final:public IDropTarget {
    LONG references=1;bool acceptable=false;
    static FORMATETC format(){return FORMATETC{CF_HDROP,nullptr,DVASPECT_CONTENT,-1,TYMED_HGLOBAL};}
public:
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id,void** out) override {
        if(!out)return E_POINTER;*out=nullptr;
        if(IsEqualIID(id,IID_IUnknown)||IsEqualIID(id,IID_IDropTarget)){*out=static_cast<IDropTarget*>(this);AddRef();return S_OK;}return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override{return InterlockedIncrement(&references);}
    ULONG STDMETHODCALLTYPE Release() override{ULONG n=InterlockedDecrement(&references);if(!n)delete this;return n;}
    HRESULT STDMETHODCALLTYPE DragEnter(IDataObject* data,DWORD,POINTL,DWORD* effect) override {
        auto f=format();acceptable=data&&SUCCEEDED(data->QueryGetData(&f));return DragOver(0,{},effect);
    }
    HRESULT STDMETHODCALLTYPE DragOver(DWORD,POINTL,DWORD* effect) override {
        *effect=acceptable&&!busy&&IsWindowEnabled(win)&&(*effect&DROPEFFECT_COPY)?DROPEFFECT_COPY:DROPEFFECT_NONE;return S_OK;
    }
    HRESULT STDMETHODCALLTYPE DragLeave() override {acceptable=false;return S_OK;}
    HRESULT STDMETHODCALLTYPE Drop(IDataObject* data,DWORD,POINTL,DWORD* effect) override {
        DWORD allowed=*effect;*effect=DROPEFFECT_NONE;
        if(!busy&&IsWindowEnabled(win)&&(allowed&DROPEFFECT_COPY)&&data){auto f=format();STGMEDIUM medium{};
            if(SUCCEEDED(data->GetData(&f,&medium))){if(medium.tymed==TYMED_HGLOBAL&&medium.hGlobal){ingestDrop(static_cast<HDROP>(medium.hGlobal));*effect=DROPEFFECT_COPY;}ReleaseStgMedium(&medium);}}
        acceptable=false;return S_OK;
    }
};
std::vector<HWND> dropWindows;
LRESULT CALLBACK dropProc(HWND h,UINT m,WPARAM w,LPARAM l,UINT_PTR,DWORD_PTR){
    if(m==WM_DROPFILES){ingestDrop(reinterpret_cast<HDROP>(w));DragFinish(reinterpret_cast<HDROP>(w));return 0;}
    return DefSubclassProc(h,m,w,l);
}
bool processElevated(){
    HANDLE token=nullptr;if(!OpenProcessToken(GetCurrentProcess(),TOKEN_QUERY,&token))return false;
    TOKEN_ELEVATION elevation{};DWORD length=0;bool elevated=GetTokenInformation(token,TokenElevation,&elevation,sizeof(elevation),&length)&&elevation.TokenIsElevated;
    CloseHandle(token);return elevated;
}
void installDropTargets(){
    bool elevated=processElevated();bool filterOK=true;
    auto install=[&](HWND h){
        if(!elevated){auto target=new FileDropTarget;HRESULT result=RegisterDragDrop(h,target);target->Release();if(SUCCEEDED(result))dropWindows.push_back(h);}
        else {
            // WM_COPYGLOBALDATA (0x0049) is the shell's HDROP memory-transfer companion.
            // Keep OLE unregistered here so Explorer uses the legacy shell-drop path.
            for(UINT message:{static_cast<UINT>(WM_DROPFILES),0x0049u})
                if(!ChangeWindowMessageFilterEx(h,message,MSGFLT_ALLOW,nullptr))filterOK=false;
        }
        DragAcceptFiles(h,TRUE);if(h!=win)SetWindowSubclass(h,dropProc,2,0);
    };
    install(win);for(HWND h=GetWindow(win,GW_CHILD);h;h=GetWindow(h,GW_HWNDNEXT))install(h);
    if(!filterOK)appendLog(tr(L"Não foi possível habilitar o arraste elevado. Use Adicionar arquivos/diretório.")+std::wstring(L"\r\n"));
}
void removeDropTargets(){for(HWND h:dropWindows)RevokeDragDrop(h);dropWindows.clear();}
std::vector<fs::path> chooseFiles(bool upxOnly=false) {
    std::vector<wchar_t> b(65536);OPENFILENAMEW o{};o.lStructSize=sizeof(o);o.hwndOwner=win;
    std::wstring filter;
    auto pair=[&](const wchar_t* label,const wchar_t* pattern){filter+=label;filter+=L'\0';filter+=pattern;filter+=L'\0';};
    if(upxOnly){pair(L"UPX (upx.exe)",L"upx.exe");pair(tr(L"Executáveis"),L"*.exe");}
    else{pair(tr(L"Executáveis e bibliotecas"),L"*.exe;*.dll;*.sys;*.ocx;*.cpl;*.scr;*.com;*.acm;*.ax");pair(tr(L"Todos os arquivos"),L"*.*");}
    filter+=L'\0';o.lpstrFilter=filter.c_str();
    o.lpstrTitle=tr(L"Selecionar arquivos");
    o.lpstrFile=b.data();o.nMaxFile=static_cast<DWORD>(b.size());o.Flags=OFN_EXPLORER|OFN_FILEMUSTEXIST|OFN_PATHMUSTEXIST|OFN_NOCHANGEDIR|(upxOnly?0:OFN_ALLOWMULTISELECT);
    if(!GetOpenFileNameW(&o))return {};
    fs::path first=b.data(); const wchar_t* p=b.data()+wcslen(b.data())+1;
    if(!*p)return {first};std::vector<fs::path> out;
    while(*p){out.push_back(first/p);p+=wcslen(p)+1;}return out;
}
fs::path chooseFolder() {
    IFileOpenDialog* dialog=nullptr;fs::path result;
    if(SUCCEEDED(CoCreateInstance(CLSID_FileOpenDialog,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&dialog)))) {
        DWORD f=0;dialog->GetOptions(&f);dialog->SetOptions(f|FOS_PICKFOLDERS|FOS_FORCEFILESYSTEM);
        dialog->SetTitle(tr(L"Adicionar diretório"));dialog->SetOkButtonLabel(tr(L"Selecionar pasta"));
        if(SUCCEEDED(dialog->Show(win))) {
            IShellItem* item=nullptr;if(SUCCEEDED(dialog->GetResult(&item))) {
                PWSTR path=nullptr;if(SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH,&path))) {result=path;CoTaskMemFree(path);}item->Release();
            }
        }dialog->Release();
    }return result;
}
struct Handle {
    HANDLE h=INVALID_HANDLE_VALUE; Handle()=default;explicit Handle(HANDLE v):h(v){};
    ~Handle(){if(h&&h!=INVALID_HANDLE_VALUE)CloseHandle(h);}Handle(const Handle&)=delete;Handle& operator=(const Handle&)=delete;
};
struct RunResult{DWORD code=1;std::string output;std::wstring error;bool cancelled=false,started=false;};
void waitForUpx(HANDLE process,RunResult& result,bool cancellable,const std::function<void()>& sample={}){
    while(WaitForSingleObject(process,50)==WAIT_TIMEOUT){
        if(cancellable&&abortRequested&&!result.cancelled&&TerminateProcess(process,ERROR_CANCELLED))result.cancelled=true;
        if(sample)sample();
    }
    if(sample)sample();GetExitCodeProcess(process,&result.code);
}
// ConPTY enables UPX's text progress bar without displaying a console window.
std::optional<RunResult> runPty(const fs::path& executable,const std::vector<std::wstring>& args,const std::function<void(const std::string&)>& onLine,const std::function<void()>& sample) {
    using CreatePC=HRESULT(WINAPI*)(COORD,HANDLE,HANDLE,DWORD,HANDLE*);using ClosePC=void(WINAPI*)(HANDLE);
    auto kernel=GetModuleHandleW(L"kernel32.dll");
    auto create=reinterpret_cast<CreatePC>(GetProcAddress(kernel,"CreatePseudoConsole"));
    auto close=reinterpret_cast<ClosePC>(GetProcAddress(kernel,"ClosePseudoConsole"));
    if(!create||!close)return std::nullopt;
    HANDLE ir=nullptr,iw=nullptr,orr=nullptr,ow=nullptr;
    if(!CreatePipe(&ir,&iw,nullptr,0))return std::nullopt;Handle inputRead(ir),inputWrite(iw);
    if(!CreatePipe(&orr,&ow,nullptr,0))return std::nullopt;Handle outputRead(orr),outputWrite(ow);HANDLE pc=nullptr;
    if(FAILED(create(COORD{240,40},ir,ow,0,&pc)))return std::nullopt;
    RunResult result;std::atomic<bool> readError{false};
    // Drain the output on a separate thread, including while ClosePseudoConsole runs.
    std::thread reader([&]{try{tracking::Terminal terminal;char buffer[4096];DWORD n=0;
        while(ReadFile(orr,buffer,sizeof(buffer),&n,nullptr)&&n)terminal.feed(buffer,n,[&](const std::string& line){
            result.output+=line+"\n";if(result.output.size()>2000000)result.output.erase(0,result.output.size()-1500000);if(onLine)onLine(line);
        });
    }catch(...){readError=true;char buffer[4096];DWORD n;while(ReadFile(orr,buffer,sizeof(buffer),&n,nullptr)&&n){}}});
    SIZE_T size=0;InitializeProcThreadAttributeList(nullptr,1,0,&size);
    auto attributes=static_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(HeapAlloc(GetProcessHeap(),0,size));
    bool initialized=attributes&&InitializeProcThreadAttributeList(attributes,1,0,&size);
    bool ready=initialized&&UpdateProcThreadAttribute(attributes,0,static_cast<DWORD_PTR>(0x00020016),pc,sizeof(pc),nullptr,nullptr);
    STARTUPINFOEXW si{};si.StartupInfo.cb=sizeof(si);si.StartupInfo.dwFlags=STARTF_USESHOWWINDOW;si.StartupInfo.wShowWindow=SW_HIDE;si.lpAttributeList=attributes;
    std::wstring command=core::quote(executable.wstring());for(auto& a:args)command+=L" "+core::quote(a);
    PROCESS_INFORMATION process{};
    bool launched=ready&&CreateProcessW(executable.c_str(),command.data(),nullptr,nullptr,FALSE,EXTENDED_STARTUPINFO_PRESENT,nullptr,nullptr,&si.StartupInfo,&process);
    if(initialized)DeleteProcThreadAttributeList(attributes);if(attributes)HeapFree(GetProcessHeap(),0,attributes);
    CloseHandle(inputRead.h);inputRead.h=INVALID_HANDLE_VALUE;CloseHandle(outputWrite.h);outputWrite.h=INVALID_HANDLE_VALUE;
    if(launched){result.started=true;Handle p(process.hProcess),t(process.hThread);waitForUpx(p.h,result,true,sample);}

    close(pc);reader.join();if(!launched)return std::nullopt;
    if(readError)result.error=tr(L"Falha na leitura do progresso; consulte o resultado do arquivo.");
    return result;
}

RunResult run(const fs::path& executable,const std::vector<std::wstring>& args,const std::function<void(const std::string&)>& onLine={},bool terminal=false,const std::function<void()>& sample={},bool cancellable=false) {
    cancellable=cancellable||terminal;
    if(cancellable&&abortRequested){RunResult cancelled;cancelled.code=ERROR_CANCELLED;cancelled.cancelled=true;return cancelled;}
    if(terminal){auto result=runPty(executable,args,onLine,sample);if(result)return *result;}
    RunResult result; HANDLE rr=nullptr,ww=nullptr;SECURITY_ATTRIBUTES sa{sizeof(sa),nullptr,TRUE};
    if(!CreatePipe(&rr,&ww,&sa,0)){result.error=errorText();return result;}
    Handle read(rr),write(ww);if(!SetHandleInformation(rr,HANDLE_FLAG_INHERIT,0)){result.error=errorText();return result;}
    Handle nul(CreateFileW(L"NUL",GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE,&sa,OPEN_EXISTING,0,nullptr));
    if(nul.h==INVALID_HANDLE_VALUE){result.error=errorText();return result;}
    std::wstring cmd=core::quote(executable.wstring());for(auto& a:args)cmd+=L" "+core::quote(a);
    STARTUPINFOW si{};si.cb=sizeof(si);si.dwFlags=STARTF_USESTDHANDLES|STARTF_USESHOWWINDOW;
    si.wShowWindow=SW_HIDE;si.hStdOutput=ww;si.hStdError=ww;si.hStdInput=nul.h;PROCESS_INFORMATION pi{};
    if(!CreateProcessW(executable.c_str(),cmd.data(),nullptr,nullptr,TRUE,CREATE_NO_WINDOW,nullptr,nullptr,&si,&pi)) {
        result.error=errorText();return result;
    }
    result.started=true;Handle process(pi.hProcess),thread(pi.hThread);CloseHandle(write.h);write.h=INVALID_HANDLE_VALUE;
    char buf[4096];DWORD n=0;std::string pending;
    for(;;) {
        if(cancellable&&abortRequested&&!result.cancelled&&WaitForSingleObject(process.h,0)==WAIT_TIMEOUT&&TerminateProcess(process.h,ERROR_CANCELLED))result.cancelled=true;
        if(sample)sample();DWORD available=0;
        if(!PeekNamedPipe(read.h,nullptr,0,nullptr,&available,nullptr))break;
        if(!available){if(WaitForSingleObject(process.h,50)==WAIT_OBJECT_0)break;continue;}
        if(!ReadFile(read.h,buf,std::min<DWORD>(available,sizeof(buf)),&n,nullptr)||!n)break;
        result.output.append(buf,n); if(result.output.size()>2000000)result.output.erase(0,result.output.size()-1500000);
        for(DWORD i=0;i<n;++i) {
            char c=buf[i];if(c=='\r'||c=='\n') {if(!pending.empty()&&onLine)onLine(pending);pending.clear();}
            else if(c=='\b'){if(!pending.empty())pending.pop_back();}
            else if(c!='\0'){pending+=c;if(pending.size()>16384){if(onLine)onLine(pending);pending.clear();}}
        }
    }
    if(!pending.empty()&&onLine)onLine(pending);
    waitForUpx(process.h,result,cancellable,sample);return result;
}
void updateBackupActions(){
    bool marked=false;
    if(controls.count(GRID))for(int v=0;v<ListView_GetItemCount(controls[GRID]);++v)
        if(ListView_GetCheckState(controls[GRID],v)){marked=true;break;}
    if(controls.count(BACKUPMENU))EnableWindow(controls[BACKUPMENU],!busy&&marked);
}
void setBusy(bool b) {
    busy=b;
    for(int id:{UPX,UPXBROWSE,FILES,FOLDER,REMOVE,CLEAR,SOURCES,RECURSE,EXTENSIONS,SCAN,BACKUP,ACTION,MARK,REMOVEGRID,IMPORTCSV,HELP,LANGUAGE,SAVEPROFILE,KEEPSETTINGS,RESETSETTINGS,CONTEXTMENU})
        EnableWindow(controls[id],!b);
    EnableWindow(controls[START],!b&&!dirty&&!rows.empty()); EnableWindow(controls[STOP],b);updateCommand();updateBackupActions();if(!b)syncProgressLayout();
}
std::wstring fileIdentity(const fs::path& p) {
    Handle h(CreateFileW(p.c_str(),0,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,nullptr,OPEN_EXISTING,0,nullptr));
    BY_HANDLE_FILE_INFORMATION info{};
    if(h.h!=INVALID_HANDLE_VALUE&&GetFileInformationByHandle(h.h,&info))
        return std::to_wstring(info.dwVolumeSerialNumber)+L":"+std::to_wstring(info.nFileIndexHigh)+L":"+std::to_wstring(info.nFileIndexLow);
    return core::lower(p.wstring());
}
LRESULT CALLBACK loadingProc(HWND h,UINT m,WPARAM w,LPARAM l){
    if(auto result=theme::message(h,m,w,l))return *result;
    if(m==WM_CREATE){
        make(h,L"STATIC",tr(L"Listando arquivos. Aguarde…"),SS_CENTER,0,20,20,360,28);
        HWND bar=make(h,PROGRESS_CLASSW,L"",PBS_MARQUEE,0,24,60,352,18);
        SendMessageW(bar,PBM_SETMARQUEE,TRUE,30);return 0;
    }
    if(m==WM_CLOSE)return 0;
    return DefWindowProcW(h,m,w,l);
}
bool showLoading(){
    RECT owner;GetWindowRect(win,&owner);RECT area{0,0,scale(400),scale(102)};
    AdjustWindowRectEx(&area,WS_POPUP|WS_CAPTION,FALSE,WS_EX_DLGMODALFRAME);
    int width=area.right-area.left,height=area.bottom-area.top;
    MONITORINFO monitor{sizeof(monitor)};GetMonitorInfoW(MonitorFromWindow(win,MONITOR_DEFAULTTONEAREST),&monitor);
    int x=std::clamp(static_cast<int>(owner.left+(owner.right-owner.left-width)/2),static_cast<int>(monitor.rcWork.left),std::max(static_cast<int>(monitor.rcWork.left),static_cast<int>(monitor.rcWork.right)-width));
    int y=std::clamp(static_cast<int>(owner.top+(owner.bottom-owner.top-height)/2),static_cast<int>(monitor.rcWork.top),std::max(static_cast<int>(monitor.rcWork.top),static_cast<int>(monitor.rcWork.bottom)-height));
    loading=CreateWindowExW(WS_EX_DLGMODALFRAME,L"UPXGUI_LOADING",tr(L"Listar arquivos"),WS_POPUP|WS_CAPTION,x,y,width,height,win,nullptr,instance,nullptr);
    if(!loading)return false;
    EnableWindow(win,FALSE);theme::apply(loading);ShowWindow(loading,SW_SHOW);UpdateWindow(loading);return true;
}
void hideLoading(){
    if(!loading)return;
    EnableWindow(win,TRUE);DestroyWindow(loading);loading=nullptr;SetForegroundWindow(win);SetFocus(controls[SCAN]);
}
void startScan() {
    if(sources.empty()){note(tr(L"Adicione arquivos ou diretórios."));return;}
    auto exts=core::extensions(txt(EXTENSIONS));if(exts.empty()){note(tr(L"Informe as extensões, separadas por ponto e vírgula, ou * para todos."));return;}
    auto roots=sources;bool recursive=checked(RECURSE);fs::path upx=txt(UPX);
    if(!showLoading()){note(errorText());return;}
    progressLayout(false);
    setBusy(true);stopRequested=false;set(STATUS,tr(L"Procurando arquivos…"));setProgress(OVERALL,0);setProgress(FILEPROGRESS,0);
    try{worker=std::thread([roots,exts,recursive,upx] {
        Event result;result.kind=1;
        try{
        std::set<std::wstring> seen;
        seen.insert(fileIdentity(selfPath));seen.insert(fileIdentity(upx));
        auto report=[](const std::wstring& s){Event e;e.text=s+L"\r\n";post(std::move(e));};
        auto consider=[&](const fs::path& p){
            if(!core::matches(p.filename().wstring(),exts))return;
            DWORD attrs=GetFileAttributesW(p.c_str());
            if(attrs==INVALID_FILE_ATTRIBUTES){report(tr(L"Não foi possível ler: ")+p.wstring());return;}
            if(attrs&FILE_ATTRIBUTE_REPARSE_POINT){report(tr(L"Link ignorado: ")+p.wstring());return;}
            if(!seen.insert(fileIdentity(p)).second)return;
            std::error_code ec;auto size=fs::file_size(p,ec);
            if(ec){report(tr(L"Erro ao obter tamanho: ")+p.wstring());return;}
            Row r;r.path=p;r.before=size;r.format=detectFormat(p);result.scanned.push_back(std::move(r));
        };
        for(auto& root:roots) {
            if(stopRequested)break;std::error_code ec;
            DWORD attrs=GetFileAttributesW(root.c_str());
            if(attrs==INVALID_FILE_ATTRIBUTES){report(tr(L"Origem indisponível: ")+root.wstring());continue;}
            if(attrs&FILE_ATTRIBUTE_REPARSE_POINT){report(tr(L"Link ignorado: ")+root.wstring());continue;}
            if(!(attrs&FILE_ATTRIBUTE_DIRECTORY)){consider(root);continue;}
            std::vector<fs::path> dirs={root};
            while(!dirs.empty()&&!stopRequested) {
                auto dir=dirs.back();dirs.pop_back();fs::directory_iterator it(dir,ec),end;
                if(ec){report(tr(L"Não foi possível listar: ")+dir.wstring()+L" — "+wide(ec.message()));continue;}
                while(it!=end&&!stopRequested) {
                    auto p=it->path();auto a=GetFileAttributesW(p.c_str());
                    if(a!=INVALID_FILE_ATTRIBUTES&&!(a&FILE_ATTRIBUTE_REPARSE_POINT)) {
                        if(a&FILE_ATTRIBUTE_DIRECTORY){if(recursive)dirs.push_back(p);}else consider(p);
                    }
                    it.increment(ec);if(ec){report(tr(L"Falha na leitura do diretório: ")+dir.wstring());break;}
                }
            }
        }
        std::sort(result.scanned.begin(),result.scanned.end(),[](const Row& a,const Row& b){return core::lower(a.path.wstring())<core::lower(b.path.wstring());});
        result.text=stopRequested?tr(L"Busca interrompida. A lista contém apenas os arquivos encontrados até agora."):tr(L"Busca concluída.");
        }catch(const std::exception& error){result.text=std::wstring(tr(L"Falha ao listar arquivos: "))+wide(error.what());}
        post(std::move(result));
    });}catch(const std::exception& error){hideLoading();setBusy(false);note(wide(error.what()));}
}
void backupWork(int mode){
    const bool restore=mode==1;
    if(busy)return;
    std::vector<std::pair<int,Row>> jobs;
    for(int v=0;v<ListView_GetItemCount(controls[GRID]);++v){int i=modelIndex(v);
        if(i>=0&&ListView_GetCheckState(controls[GRID],v))jobs.emplace_back(i,rows[i]);}
    if(jobs.empty())return;
    const auto action=std::wstring(tr(restore?L"Restaurar backups":mode==2?L"Apagar backups (mais recentes)":L"Apagar backups (TODOS)"));
    auto prompt=std::wstring(tr(restore?L"Excluir os arquivos atuais e restaurar os backups dos itens marcados?":mode==2?L"Apagar os backups mais recentes dos itens marcados?":L"Apagar todos os backups dos itens marcados?"));
    prompt+=L"\r\n\r\n"+std::to_wstring(jobs.size())+tr(L" arquivo(s).");
    backups::Inventory inventory;
    if(mode==3){
        try{
            std::vector<fs::path> paths;for(const auto& job:jobs)paths.push_back(job.second.path);
            inventory=backups::inspect(paths);
            prompt+=L"\r\n"+std::wstring(tr(L"Arquivos com backups: "))+std::to_wstring(inventory.filesWithBackups);
            prompt+=L"\r\n"+std::wstring(tr(L"Backups existentes: "))+std::to_wstring(inventory.count);
        }catch(const std::exception& error){note(std::wstring(tr(L"Falha ao contar backups: "))+wide(error.what()));return;}
    }
    if(MessageBoxW(win,prompt.c_str(),action.c_str(),MB_YESNO|MB_ICONQUESTION|MB_DEFBUTTON2)!=IDYES)return;
    const fs::path upx=txt(UPX);
    setBusy(true);stopRequested=false;processingBatch=false;progressLayout(jobs.size()==1);
    setProgress(OVERALL,0);setProgress(FILEPROGRESS,0);set(STATUS,action);
    appendLog(L"\r\n"+action+L"\r\n");
    try{worker=std::thread([jobs,restore,mode,action,upx,inventory]{
        int done=0,success=0,fail=0,deleted=0;
        auto log=[](const std::wstring& message){Event e;e.text=message+L"\r\n";post(std::move(e));};
        for(auto job:jobs){
            if(stopRequested)break;
            Row row=job.second;bool ok=false;row.detailMessage.clear();row.detailStatus.clear();row.exitCode.reset();
            row.finalSize=false;row.hasStats=false;row.progress=L"0%";row.progressValue=0;
            log(tr(L"\r\nArquivo: ")+row.path.wstring());
            try{
                if(fileIdentity(row.path)==fileIdentity(selfPath)||fileIdentity(row.path)==fileIdentity(upx))
                    throw std::runtime_error(utf8(tr(L"A aplicação e o UPX em uso não podem ser processados.")));
                auto candidates=mode==3?inventory.files.at(static_cast<size_t>(done)):backups::find(row.path);
                if(candidates.empty())throw std::runtime_error(utf8(tr(L"Backup não encontrado.")));
                if(restore){
                    std::error_code error;auto bytes=fs::file_size(row.path,error);row.before=error?0:bytes;
                    auto backup=candidates.front().path;
                    log(tr(L"Restaurando: ")+backup.wstring());
                    backups::restore(row.path,backup);
                    row.after=fs::file_size(row.path);row.finalSize=true;row.format=detectFormat(row.path);
                    row.status=tr(L"Backup restaurado");ok=true;
                }else{
                    ok=true;
                    if(mode==2)candidates.resize(1);
                    for(const auto& candidate:candidates){
                        try{backups::erase(candidate.path);++deleted;log(tr(L"Backup apagado: ")+candidate.path.wstring());}
                        catch(const std::exception& error){ok=false;row.detailMessage+=candidate.path.wstring()+L" — "+wide(error.what())+L"; ";log(candidate.path.wstring()+L" — "+wide(error.what()));}
                    }
                    row.status=tr(ok?L"Backups apagados":L"Falha nos backups");
                }
            }catch(const std::exception& error){row.status=tr(L"Falha nos backups");row.detailMessage=wide(error.what());log(row.detailMessage);}
            row.failed=!ok;row.progress=ok?L"100%":tr(L"Falhou");row.progressValue=ok?100:0;
            if(ok)++success;else ++fail;++done;
            Event result;result.kind=2;result.index=job.first;result.row=row;result.completed=done;result.total=static_cast<int>(jobs.size());post(std::move(result));
        }
        Event end;end.kind=3;end.notify=true;end.completed=done;end.total=static_cast<int>(jobs.size());
        end.text=action+L" — "+tr(L"Concluídos: ")+std::to_wstring(done)+L"/"+std::to_wstring(jobs.size())+
            tr(L" | Sucessos: ")+std::to_wstring(success)+tr(L" | Erros: ")+std::to_wstring(fail);
        if(!restore)end.text+=L"\r\n"+std::wstring(tr(L"Backups apagados: "))+std::to_wstring(deleted);
        if(stopRequested)end.text+=tr(L" | Lote interrompido.");
        post(std::move(end));
    });}catch(const std::exception& error){setBusy(false);note(wide(error.what()));}
}
bool validateOptions() {
    if(choice(ACTION)!=0)return true;
    if(options.filter==3) {
        wchar_t* end=nullptr;unsigned long n=wcstoul(options.filterId.c_str(),&end,0);
        if(options.filterId.empty()||!end||*end||n>255){note(tr(L"Em Opções avançadas, informe um ID de filtro válido (0 a 255 ou hexadecimal)."));return false;}
    }
    if((options.level>=11||options.allMethods)&&(options.algorithm==1||options.algorithm>=3)) {
        note(tr(L"Para Brute, Ultra Brute ou Todos os métodos, escolha algoritmo Automático ou Sem LZMA. Para fixar um algoritmo, use Padrão, níveis 1–9 ou Best."));return false;
    }
    if(options.level>=11&&options.filter>=2){note(tr(L"Brute e Ultra Brute pesquisam filtros. Selecione filtro Automático ou Todos os filtros."));return false;}
    return true;
}
void startWork();

void runPendingContextBatch() {
    if(pendingContextMode==shellctx::Mode::None||pendingContextFiles.empty())return;
    auto mode=pendingContextMode;
    auto files=std::move(pendingContextFiles);
    pendingContextMode=shellctx::Mode::None;
    pendingContextFiles.clear();

    if(busy)return;

    sources.clear();
    rows.clear();
    std::set<std::wstring> seen;
    seen.insert(fileIdentity(selfPath));
    seen.insert(fileIdentity(fs::path(txt(UPX))));

    for(const auto& f:files){
        addSource(f);
        DWORD attrs=GetFileAttributesW(f.c_str());
        if(attrs==INVALID_FILE_ATTRIBUTES||(attrs&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT)))continue;
        if(!seen.insert(fileIdentity(f)).second)continue;
        std::error_code ec;
        auto sz=fs::file_size(f,ec);
        if(ec)continue;
        Row r;
        r.path=fs::absolute(f);
        r.before=sz;
        r.format=detectFormat(f);
        rows.push_back(std::move(r));
    }

    refreshSources();
    currentRow=-1;
    dirty=false;
    fillGrid();
    setBusy(false);
    set(STATUS,std::wstring(tr(L"Busca concluída."))+L" "+std::to_wstring(rows.size())+tr(L" arquivo(s). Marque os desejados e clique em Iniciar."));

    if(rows.empty()||mode==shellctx::Mode::Add)return;

    int targetAction=(mode==shellctx::Mode::Compress)?0:1;
    select(controls[ACTION],targetAction);
    updateCommand();

    const wchar_t* title=(targetAction==0)?tr(L"Comprimir"):tr(L"Descomprimir");
    std::wstring prompt=std::wstring(tr(L"Deseja criar backup antes de alterar os arquivos selecionados?"))+
                        L"\r\n\r\n"+std::to_wstring(rows.size())+tr(L" arquivo(s).");
    int answer=MessageBoxW(win,prompt.c_str(),title,MB_YESNOCANCEL|MB_ICONQUESTION);
    if(answer==IDCANCEL)return;

    check(controls[BACKUP],answer==IDYES);
    startWork();
}

void startWork() {
    if(dirty||rows.empty())return;updateCommand();if(!validateOptions())return;
    fs::path upx=txt(UPX);std::error_code ec;
    if(!upx.is_absolute()||!fs::is_regular_file(upx,ec)){note(tr(L"Selecione o arquivo upx.exe no campo UPX."));return;}
    std::vector<std::pair<int,Row>> jobs;
    for(int v=0;v<ListView_GetItemCount(controls[GRID]);++v){int i=modelIndex(v);if(i>=0&&ListView_GetCheckState(controls[GRID],v))jobs.emplace_back(i,rows[i]);}
    if(jobs.empty()){note(tr(L"Marque pelo menos um arquivo na lista."));return;}
    if(choice(ACTION)==0&&options.exact){
        if(options.overlay==3){note(tr(L"--exact não pode ser combinado com remover overlay."));return;}
        for(const auto& job:jobs)if(core::isPE(detectFormat(job.second.path))){note(tr(L"O UPX 5.2.1 não suporta --exact para arquivos Windows PE. Desmarque Exatidão nas Opções Avançadas para processar este lote."));return;}
    }
    for(auto& job:jobs) {
        auto& r=rows[job.first];std::error_code sizeError;auto size=fs::file_size(r.path,sizeError);if(!sizeError)r.before=size;
        r.detailMessage.clear();r.detailStatus.clear();r.exitCode.reset();r.failed=false;r.status=tr(L"Aguardando lote");r.progress=L"—";r.hasStats=false;r.finalSize=false;r.progressValue=-1;
        job.second=r;paintRow(job.first);
    }
    int action=choice(ACTION);auto args=core::arguments(options,action);bool backup=checked(BACKUP)&&action<2;
    std::vector<tracking::Weight> weights;for(auto& job:jobs)weights.push_back({static_cast<double>(job.second.before),job.second.format});
    {std::lock_guard<std::mutex> lock(meterMutex);meter.reset(weights);}
    progressLayout(jobs.size()==1);
    processingBatch=true;SetTimer(win,TIMER_PROGRESS,200,nullptr);
    abortRequested=false;setBusy(true);stopRequested=false;set(STATUS,tr(L"Processando…"));setProgress(OVERALL,0);setProgress(FILEPROGRESS,0);
    appendLog(tr(L"\r\n===== Novo lote =====\r\n"));
    worker=std::thread([jobs,upx,args,action,backup] {
        int done=0,success=0,fail=0;tracking::UnpackEstimate unpackEstimate;
        std::vector<uint64_t> sizes;for(auto& job:jobs)sizes.push_back(job.second.before);core::BatchTotals totals(sizes);
        for(auto job:jobs) {
            if(stopRequested)break;
            int index=job.first;Row row=job.second;row.status=tr(L"Processando");row.progress=tr(L"Em andamento");row.hasStats=false;row.finalSize=false;row.progressValue=-1;
            auto emit=[&]{Event e;e.kind=2;e.index=index;e.row=row;e.completed=done;e.total=static_cast<int>(jobs.size());post(std::move(e));};
            auto log=[](const std::wstring& t){Event e;e.text=t+L"\r\n";post(std::move(e));};
            {std::lock_guard<std::mutex> lock(meterMutex);meter.start(done,index);if(action==1)meter.observeBytes(0,0);}
            bool ok=false,upxSucceeded=false,cancelled=false,launched=false,recoveryFailed=false;fs::path backupPath;
            try {
                DWORD attrs=GetFileAttributesW(row.path.c_str());
                if(attrs==INVALID_FILE_ATTRIBUTES||attrs&FILE_ATTRIBUTE_REPARSE_POINT||attrs&FILE_ATTRIBUTE_DIRECTORY)
                    throw std::runtime_error(utf8(tr(L"Arquivo indisponível ou transformado em link/diretório. Liste novamente.")));
                if(fileIdentity(row.path)==fileIdentity(upx)||fileIdentity(row.path)==fileIdentity(selfPath))
                    throw std::runtime_error(utf8(tr(L"A aplicação e o UPX em uso não podem ser processados.")));
                row.before=fs::file_size(row.path);
                emit();
                log(tr(L"\r\nArquivo: ")+row.path.wstring());
                if(action<2)backupPath=backups::prepare(row.path); // recovery snapshot, even when permanent backup is off
                auto command=args;command.push_back(row.path.wstring());
                std::wstring commandText=core::quote(upx.wstring());for(auto& a:command)commandText+=L" "+core::quote(a);log(commandText);
                // Only decompression uses an elapsed-time estimate based on input size.
                const double predicted=action==1?unpackEstimate.duration(row.before):0;
                if(action==1)log(tr(L"Tempo estimado de descompressão (s): ")+std::to_wstring(predicted));
                std::optional<std::chrono::steady_clock::time_point> unpackStart;
                auto sample=[&]{if(action!=1)return;
                    auto now=std::chrono::steady_clock::now();if(!unpackStart)unpackStart=now;
                    double elapsed=std::chrono::duration<double>(now-*unpackStart).count();
                    std::lock_guard<std::mutex> lock(meterMutex);
                    meter.estimate(tracking::UnpackEstimate::fraction(elapsed,predicted));
                };
                core::Stats stat;bool gotStat=false;output::Capture captured(row.path.wstring());
                auto result=run(upx,command,[&](const std::string& line){
                    captured.line(wide(line));
                    core::Stats s;bool statistic=core::stats(line,s);if(statistic){stat=s;gotStat=true;}
                    auto reading=statistic?tracking::Reading{}:tracking::reading(line);
                    if(action!=1&&reading.percent>=0){std::lock_guard<std::mutex> lock(meterMutex);meter.observe(reading.percent,reading.pass,reading.total);}
                    else log(wide(line));
                },true,sample);
                cancelled=result.cancelled;launched=result.started;
                upxSucceeded=!cancelled&&result.code==0;row.exitCode=result.code;
                row.detailStatus=cancelled?L"Interrompido":result.code==0?(action==0?L"Comprimido":action==1?L"Descomprimido":action==2?L"Teste OK":L"Consultado"):L"Erro / não processado";
                row.detailMessage=cancelled?L"":captured.message(result.code==0);
                if(!result.error.empty()){if(!row.detailMessage.empty())row.detailMessage+=L"; ";row.detailMessage+=result.error;}
                if(action==1)unpackEstimate.record(row.before,unpackStart?std::chrono::duration<double>(std::chrono::steady_clock::now()-*unpackStart).count():0,result.code==0);
                if(!result.error.empty())log(result.error);
                row.after=fs::file_size(row.path);row.finalSize=true;
                if(gotStat){row.hasStats=true;row.original=stat.original;row.packed=stat.packed;row.format=wide(stat.format);}
                ok=!cancelled&&result.code==0;
                // -t does not print size columns. Query the packed metadata separately.
                if(ok&&!gotStat&&action==2) {
                    auto metadata=run(upx,{L"--no-env",L"--no-color",L"-l",row.path.wstring()},[&](const std::string& l){
                        core::Stats s;if(core::stats(l,s)){row.hasStats=true;row.original=s.original;row.packed=s.packed;row.format=wide(s.format);}
                    },false,{},true);
                    if(metadata.cancelled){cancelled=true;ok=false;row.exitCode=metadata.code;row.detailStatus=L"Interrompido";}
                }
                row.status=cancelled?tr(L"Interrompido"):ok?(action==0?tr(L"Comprimido"):action==1?tr(L"Descomprimido"):action==2?tr(L"Teste OK"):tr(L"Consultado")):tr(L"Erro / não processado");
                row.progress=ok?L"100%":tr(L"Falhou");row.progressValue=ok?100:-1;
                log(tr(L"Código de saída: ")+std::to_wstring(row.exitCode.value_or(result.code))+L" | "+row.status);
            }catch(const std::exception& ex){row.status=tr(L"Erro");row.progress=tr(L"Falhou");if(!row.detailMessage.empty())row.detailMessage+=L"; ";row.detailMessage+=wide(ex.what());log(wide(ex.what()));}
            if(!backupPath.empty()){
                try{
                    if(cancelled){
                        if(launched)backups::restore(row.path,backupPath);
                        row.after=fs::file_size(row.path);row.finalSize=true;backups::discard(backupPath);
                        row.detailMessage=tr(L"Interrupção: arquivo original restaurado.");log(row.detailMessage);
                    }else if(upxSucceeded&&backup){auto saved=backups::publish(row.path,backupPath);log(L"Backup: "+saved.wstring());}
                    else backups::discard(backupPath);
                }catch(const std::exception& ex){
                    ok=false;row.status=tr(L"Erro");row.progress=tr(L"Falhou");row.progressValue=-1;
                    row.detailMessage+=L"; "+wide(ex.what());log(backupPath.wstring()+L" — "+wide(ex.what()));
                    if(cancelled){recoveryFailed=true;row.detailMessage+=L"; "+std::wstring(tr(L"Cópia original preservada para recuperação: "))+backupPath.wstring();log(tr(L"Cópia original preservada para recuperação: ")+backupPath.wstring());}
                }
            }
            if(cancelled){
                stopRequested=true;row.status=tr(recoveryFailed?L"Erro":L"Interrompido");row.progress=tr(L"Interrompido");row.detailStatus=L"Interrompido";
                std::lock_guard<std::mutex> lock(meterMutex);meter.abort();row.progressValue=std::max(0.0,meter.snapshot().current)*100;
            }else{std::lock_guard<std::mutex> lock(meterMutex);meter.finish();}
            row.failed=!ok;totals.record(static_cast<size_t>(done),row.before,row.after,ok,row.finalSize);
            if(ok)++success;else ++fail;++done;emit();
        }
        Event e;e.kind=3;e.completed=done;e.total=static_cast<int>(jobs.size());
        {std::lock_guard<std::mutex> lock(meterMutex);e.interrupted=meter.snapshot().interrupted;}
        e.text=tr(L"Concluídos: ")+std::to_wstring(done)+L"/"+std::to_wstring(jobs.size())+tr(L" | Sucessos: ")+std::to_wstring(success)+tr(L" | Erros: ")+std::to_wstring(fail);
        if(stopRequested)e.text+=tr(L" | Lote interrompido.");
        auto sum=totals.sum();e.totals=std::wstring(148,L'-')+L"\r\n";
        const std::pair<std::wstring,std::wstring> lines[]={
            {tr(L"Arquivos processados (total)"),std::to_wstring(sum.attempted)},
            {tr(L"Arquivos processados (sucesso)"),std::to_wstring(sum.succeeded)},
            {tr(L"Arquivos processados (falha)"),std::to_wstring(sum.failed)},
            {tr(L"Razão de sucesso (%)"),percent(sum.successPercent())},
            {tr(L"Bytes processados (total)"),std::to_wstring(sum.total)},
            {tr(L"Bytes processados (sucesso)"),std::to_wstring(sum.processed)},
            {tr(L"Bytes processados (falha)"),std::to_wstring(sum.unprocessed)},
            {tr(L"Bytes resultantes"),std::to_wstring(sum.resulting)},
            {tr(L"Bytes reduzidos"),std::to_wstring(sum.reduced)},
            {tr(L"Bytes processados - sucesso (%)"),percent(sum.processedPercent())},
            {tr(L"Bytes processados - falha (%)"),percent(sum.failedPercent())},
            {tr(L"Bytes resultantes (%)"),percent(sum.resultingPercent())},
            {tr(L"Bytes reduzidos (%)"),percent(sum.reductionPercent())}};
        size_t width=0;for(auto& line:lines)width=std::max(width,line.first.size());
        for(auto& line:lines)e.totals+=line.first+std::wstring(width-line.first.size(),L'.')+L": "+line.second+L"\r\n";
        post(std::move(e));
    });
}

std::map<int,HWND> advControls;
LRESULT CALLBACK advancedProc(HWND h,UINT m,WPARAM w,LPARAM l) {
    if(auto result=theme::message(h,m,w,l))return *result;
    // The caption colour must be set before the window is first shown; the
    // post-creation theme::apply() alone left it white in the dark theme.
    if(m==WM_CREATE)theme::titleBar(h);
    if((m==WM_NCACTIVATE||m==WM_SHOWWINDOW)&&w)theme::titleBar(h);
    if(m==WM_CREATE) {
        auto label=[&](const wchar_t* s,int x,int y,int width){make(h,L"STATIC",s,0,0,x,y,width,22);};
        auto combo=[&](int id,const wchar_t* title,int y,std::initializer_list<const wchar_t*> values,int value){
            label(title,20,y+3,200);HWND c=make(h,L"COMBOBOX",L"",CBS_DROPDOWNLIST|WS_TABSTOP|WS_VSCROLL,id,228,y,460,220);
            advControls[id]=c;items(c,values);select(c,value);
        };
        auto flag=[&](int id,const wchar_t* s,int x,int y,bool value){
            auto c=make(h,L"BUTTON",s,BS_AUTOCHECKBOX|WS_TABSTOP,id,x,y,330,25);advControls[id]=c;check(c,value);
        };
        label(tr(L"Windows PE — Padrão não envia opção e usa a decisão do UPX."),20,14,680);
        combo(1,tr(L"Ícones"),44,{tr(L"Padrão do UPX"),tr(L"Não comprimir ícones (0)"),tr(L"Preservar o primeiro ícone (1)"),tr(L"Preservar o primeiro diretório (2)"),tr(L"Comprimir todos os ícones (3)")},options.icons);
        combo(2,tr(L"Exportações"),78,{tr(L"Padrão do UPX"),tr(L"Não comprimir (0)"),tr(L"Comprimir (1)")},options.exports);
        combo(3,tr(L"Recursos"),112,{tr(L"Padrão do UPX"),tr(L"Não comprimir recursos")},options.resources);
        combo(4,tr(L"Relocações PE"),146,{tr(L"Padrão do UPX"),tr(L"Preservar (0)"),tr(L"Remover quando permitido (1)")},options.relocs);
        combo(5,L"Overlay",180,{tr(L"Padrão do UPX"),tr(L"Copiar"),tr(L"Não processar arquivos com overlay"),tr(L"Remover — pode inutilizar o programa")},options.overlay);
        label(tr(L"Preservar recursos (lista)"),20,219,205);advControls[6]=make(h,L"EDIT",options.keepResource.c_str(),ES_AUTOHSCROLL|WS_TABSTOP,6,228,216,460,26,WS_EX_CLIENTEDGE);
        label(tr(L"ID de filtro personalizado"),20,253,205);advControls[7]=make(h,L"EDIT",options.filterId.c_str(),ES_AUTOHSCROLL|WS_TABSTOP,7,228,250,130,26,WS_EX_CLIENTEDGE);
        label(tr(L"Usado quando Filtro = ID personalizado."),370,253,330);
        flag(10,tr(L"Todos os métodos (--all-methods)"),20,288,options.allMethods);
        flag(11,tr(L"Exatidão (--exact; não suporta PE)"),360,288,options.exact);
        flag(12,tr(L"Forçar compressão (--force)"),20,316,options.force);
        flag(13,tr(L"Não preservar data (--no-time)"),360,316,options.noTime);
        label(tr(L"Outros formatos — ative somente para arquivos do formato correspondente."),20,354,680);
        flag(14,tr(L"DOS: compatibilidade 8086"),20,382,options.dos8086);
        flag(15,tr(L"DOS EXE: sem relocações"),360,382,options.noReloc);
        flag(16,tr(L"DJGPP: saída COFF"),20,410,options.coff);
        flag(17,tr(L"Watcom: saída LE"),360,410,options.le);
        flag(18,tr(L"PlayStation: 8 bits"),20,438,options.ps8bit);
        flag(19,tr(L"PlayStation: RAM de 8 MiB"),360,438,options.ps8mib);
        flag(20,tr(L"PlayStation: somente boot"),20,466,options.bootOnly);
        flag(21,tr(L"PlayStation: não alinhar"),360,466,options.noAlign);
        flag(22,tr(L"ELF: preservar build ID"),20,494,options.buildId);
        flag(23,L"ELF: catch SIGSEGV",360,494,options.catchSegv);
        label(tr(L"--exact é para compressão; o UPX 5.2.1 não o suporta em Windows PE."),20,534,680);
        if(choice(ACTION)==1)for(auto& control:advControls)EnableWindow(control.second,control.first==5||control.first==13);
        make(h,L"BUTTON",tr(L"Restaurar padrões"),WS_TABSTOP,101,20,576,170,32);
        make(h,L"BUTTON",tr(L"Cancelar"),WS_TABSTOP,202,466,576,105,32);
        make(h,L"BUTTON",tr(L"Aplicar"),WS_TABSTOP|BS_DEFPUSHBUTTON,IDOK+200,583,576,105,32);
        return 0;
    }
    if(m==WM_COMMAND) {
        int id=LOWORD(w);
        if(id==IDOK+200) {
            options.icons=choice(advControls[1]);options.exports=choice(advControls[2]);options.resources=choice(advControls[3]);
            options.relocs=choice(advControls[4]);options.overlay=choice(advControls[5]);
            options.keepResource=txt(advControls[6]);options.filterId=txt(advControls[7]);
            bool* fields[]={&options.allMethods,&options.exact,&options.force,&options.noTime,&options.dos8086,&options.noReloc,&options.coff,&options.le,
                &options.ps8bit,&options.ps8mib,&options.bootOnly,&options.noAlign,&options.buildId,&options.catchSegv};
            for(int i=0;i<14;++i)*fields[i]=checked(advControls[i+10]);
            DestroyWindow(h);return 0;
        }
        if(id==101){for(int i=1;i<=5;++i)if(IsWindowEnabled(advControls[i]))select(advControls[i],0);for(int i=6;i<=7;++i)if(IsWindowEnabled(advControls[i]))SetWindowTextW(advControls[i],L"");for(int i=10;i<=23;++i)if(IsWindowEnabled(advControls[i]))check(advControls[i],false);return 0;}
        if(id==202){DestroyWindow(h);return 0;}
    }
    if(m==WM_CLOSE){DestroyWindow(h);return 0;}
    if(m==WM_DESTROY){advanced=nullptr;advControls.clear();EnableWindow(win,TRUE);SetForegroundWindow(win);updateCommand();return 0;}
    return DefWindowProcW(h,m,w,l);
}
void showAdvanced() {
    RECT r{0,0,scale(710),scale(630)};AdjustWindowRectEx(&r,WS_CAPTION|WS_SYSMENU,FALSE,WS_EX_DLGMODALFRAME);
    RECT p;GetWindowRect(win,&p);
    const LONG width=r.right-r.left,height=r.bottom-r.top;
    LONG x=p.left+(p.right-p.left-width)/2;
    LONG y=p.top+(p.bottom-p.top-height)/2;
    // Center on the owner; keep the dialog within its monitor's work area.
    MONITORINFO monitor{};monitor.cbSize=sizeof(monitor);
    if(GetMonitorInfoW(MonitorFromWindow(win,MONITOR_DEFAULTTONEAREST),&monitor)) {
        const RECT& work=monitor.rcWork;
        x=std::max(work.left,std::min(x,work.right-width));
        y=std::max(work.top,std::min(y,work.bottom-height));
    }
    EnableWindow(win,FALSE);
    advanced=CreateWindowExW(WS_EX_DLGMODALFRAME,L"UPXGUI_ADV",tr(L"Opções avançadas"),WS_CAPTION|WS_SYSMENU|WS_VISIBLE,
        x,y,width,height,win,nullptr,instance,nullptr);
    if(!advanced)EnableWindow(win,TRUE);else theme::apply(advanced);
}
void applyLanguage();
profiles::Profile currentProfile(){
    updateCommand();profiles::Profile p;p.compression=options;p.action=choice(ACTION);p.backup=checked(BACKUP);
    p.recursive=checked(RECURSE);p.english=i18n::english;p.language=i18n::active();p.dark=theme::dark;p.extensions=txt(EXTENSIONS);return p;
}
void applyProfile(const profiles::Profile& p){
    options=p.compression;select(controls[LEVEL],options.level);select(controls[ALGORITHM],options.algorithm);select(controls[FILTER],options.filter);
    select(controls[ACTION],p.action);check(controls[BACKUP],p.backup);check(controls[RECURSE],p.recursive);set(EXTENSIONS,p.extensions);
    i18n::setLanguage(p.language>=2?p.language:p.english?1:0);SetThreadUILanguage(i18n::localeIds[i18n::active()]);
    theme::dark=p.dark;theme::brushes();check(controls[THEME],theme::dark);theme::apply(win);
}
void writeAtomic(const fs::path& path,const std::string& data){
    wchar_t temporary[32768];if(!GetTempFileNameW(path.parent_path().c_str(),L"upg",0,temporary))throw std::runtime_error(utf8(errorText()));
    fs::path temp=temporary;
    try{std::ofstream out(temp,std::ios::binary|std::ios::trunc);out.write(data.data(),static_cast<std::streamsize>(data.size()));out.close();
        if(!out)throw std::runtime_error("Failed to write settings");
        if(!MoveFileExW(temp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))throw std::runtime_error(utf8(errorText()));
    }catch(...){std::error_code ec;fs::remove(temp,ec);throw;}
}
void loadSettings() {
    auto get=[&](const wchar_t* key,const wchar_t* fallback){wchar_t b[32768];GetPrivateProfileStringW(L"Geral",key,fallback,b,32768,iniPath.c_str());return std::wstring(b);};
    bool keep=get(L"ManterConfiguracoes",L"1")==L"1";check(controls[KEEPSETTINGS],keep);
    theme::dark=keep&&get(L"TemaEscuro",L"0")==L"1";theme::brushes();check(controls[THEME],theme::dark);
    if(get(L"MenuContexto",L"0")==L"1")shellctx::install(selfPath);
    auto localUpx=selfPath.parent_path()/L"upx.exe";profiles::Profile p;p.english=i18n::english;p.language=i18n::active();p.dark=theme::dark;
    set(UPX,keep?get(L"UPX",localUpx.c_str()):localUpx.wstring());
    if(keep){
        p.extensions=get(L"Extensoes",p.extensions.c_str());p.recursive=get(L"Subdiretorios",L"0")==L"1";p.backup=get(L"Backup",L"1")==L"1";
        sourceHeight=std::clamp(static_cast<int>(GetPrivateProfileIntW(L"Geral",L"AlturaOrigens",88,iniPath.c_str())),88,4096);
        auto path=iniPath.parent_path()/L"last-settings.json";std::error_code ec;
        if(fs::exists(path,ec))try{
            if(fs::file_size(path)>262144)throw std::runtime_error("Settings exceed 256 KiB");
            std::ifstream input(path,std::ios::binary);if(!input)throw std::runtime_error("Cannot read settings");
            std::string data((std::istreambuf_iterator<char>(input)),{});p=profiles::load(data,false);
        }catch(const std::exception& e){appendLog(std::wstring(tr(L"Não foi possível carregar as configurações: "))+wide(e.what())+L"\r\n");}
    }
    applyProfile(p);
}
void saveSettings() {
    auto put=[&](const wchar_t* k,const std::wstring& v){return WritePrivateProfileStringW(L"Geral",k,v.c_str(),iniPath.c_str())!=0;};
    bool keep=checked(KEEPSETTINGS);bool ok=put(L"ManterConfiguracoes",keep?L"1":L"0");
    ok=put(L"MenuContexto",shellctx::isInstalled()?L"1":L"0")&&ok;
    if(keep){
        try{writeAtomic(iniPath.parent_path()/L"last-settings.json",profiles::save(currentProfile(),false));}catch(const std::exception&){ok=false;}
        ok=put(L"UPX",txt(UPX))&&ok;ok=put(L"Extensoes",txt(EXTENSIONS))&&ok;
        ok=put(L"Subdiretorios",checked(RECURSE)?L"1":L"0")&&ok;ok=put(L"Backup",checked(BACKUP)?L"1":L"0")&&ok;
        ok=put(L"TemaEscuro",theme::dark?L"1":L"0")&&ok;ok=put(L"Idioma",wide(i18n::codes[i18n::active()]))&&ok;ok=put(L"AlturaOrigens",std::to_wstring(sourceHeight))&&ok;
    }
    if(!ok)note(tr(L"Não foi possível salvar as preferências em AppData."));
}
void restoreSettings(){
    profiles::Profile defaults;defaults.english=i18n::english;defaults.language=i18n::active();defaults.dark=theme::dark;
    bool previousDirty=dirty;
    applyProfile(defaults);dirty=previousDirty;sourceHeight=88;applyLanguage();setBusy(false);
    if(!dirty&&!rows.empty())set(STATUS,tr(L"Configurações padrão restauradas, incluindo as opções avançadas."));
    RECT r;GetClientRect(win,&r);layout(r.right,r.bottom);saveSettings();
    note(tr(L"Configurações padrão restauradas, incluindo as opções avançadas."));
}
void profileDialog(bool saving) {
    wchar_t buffer[32768]=L"perfil-upx.json";OPENFILENAMEW dialog{};dialog.lStructSize=sizeof(dialog);dialog.hwndOwner=win;
    dialog.lpstrFile=buffer;dialog.nMaxFile=32768;dialog.lpstrDefExt=L"json";
    std::wstring filter=tr(L"Perfil UPX (JSON)");filter+=L'\0';filter+=L"*.json";filter.append(2,L'\0');dialog.lpstrFilter=filter.c_str();
    dialog.lpstrTitle=saving?tr(L"Salvar perfil"):tr(L"Carregar perfil");
    dialog.Flags=OFN_PATHMUSTEXIST|OFN_NOCHANGEDIR|(saving?OFN_OVERWRITEPROMPT:OFN_FILEMUSTEXIST);
    if(!(saving?GetSaveFileNameW(&dialog):GetOpenFileNameW(&dialog)))return;
    fs::path path=buffer,temp;
    try {
        if(saving){
            updateCommand();profiles::Profile p;p.compression=options;p.action=choice(ACTION);p.backup=checked(BACKUP);
            p.recursive=checked(RECURSE);p.english=i18n::english;p.language=i18n::active();p.dark=theme::dark;p.extensions=txt(EXTENSIONS);auto data=profiles::save(p);
            wchar_t temporary[32768];if(!GetTempFileNameW(path.parent_path().c_str(),L"upg",0,temporary))throw std::runtime_error(utf8(errorText()));temp=temporary;
            std::ofstream out(temp,std::ios::binary|std::ios::trunc);out.write(data.data(),static_cast<std::streamsize>(data.size()));out.close();
            if(!out)throw std::runtime_error("Failed to write profile");
            if(!MoveFileExW(temp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))throw std::runtime_error(utf8(errorText()));
            temp.clear();note(tr(L"Perfil salvo."));
        }else{
            if(fs::file_size(path)>262144)throw std::runtime_error("Profile exceeds 256 KiB");
            std::ifstream input(path,std::ios::binary);if(!input)throw std::runtime_error("Cannot read profile");
            std::string data((std::istreambuf_iterator<char>(input)),{});auto p=profiles::load(data);
            // Validate the whole document before changing any current setting.
            // Profile options affect the next scan; the current queue remains usable.
            const bool previousDirty=dirty;const auto previousStatus=txt(STATUS);
            applyProfile(p);
            // ES_READONLY still sends EN_CHANGE for programmatic SetWindowText.
            dirty=previousDirty;set(STATUS,previousStatus);
            applyLanguage();setBusy(false);saveSettings();
            note(tr(L"Perfil carregado."));
        }
    }catch(const std::exception& e){if(!temp.empty()){std::error_code ec;fs::remove(temp,ec);}note(std::wstring(tr(L"Não foi possível salvar/carregar o perfil: "))+wide(e.what()));}
}

void importCsv(){
    if(busy)return;
    wchar_t file[32768]{};OPENFILENAMEW dialog{};dialog.lStructSize=sizeof(dialog);dialog.hwndOwner=win;
    dialog.lpstrTitle=tr(L"Importar…");dialog.lpstrFile=file;dialog.nMaxFile=32768;
    dialog.lpstrFilter=L"CSV (*.csv)\0*.csv\0\0";dialog.Flags=OFN_FILEMUSTEXIST|OFN_PATHMUSTEXIST|OFN_NOCHANGEDIR;
    if(!GetOpenFileNameW(&dialog))return;
    try{
        fs::path csvPath=file;if(fs::file_size(csvPath)>32*1024*1024)throw std::runtime_error("CSV exceeds 32 MiB");
        std::ifstream input(csvPath,std::ios::binary);if(!input)throw std::runtime_error("Cannot read CSV");
        std::string text((std::istreambuf_iterator<char>(input)),{});(void)profiles::decode(text);
        auto data=csvio::parse(text);const auto& header=data[0];
        // Exported versions have 11 or 12 columns; the full path is always last.
        if((header.size()!=11&&header.size()!=12)||i18n::canonical(profiles::decode(header[0]))!=L"Arquivo"||
           i18n::canonical(profiles::decode(header.back()))!=L"Caminho")throw std::runtime_error("Not a UPX GUI CSV report");
        std::vector<Row> imported;std::set<std::wstring> seen;size_t skipped=0;
        seen.insert(fileIdentity(selfPath));seen.insert(fileIdentity(fs::path(txt(UPX))));
        for(size_t i=1;i<data.size();++i){
            fs::path path=profiles::decode(data[i].back());
            if(path.is_relative())path=csvPath.parent_path()/path;
            DWORD attributes=GetFileAttributesW(path.c_str());std::error_code error;
            if(attributes==INVALID_FILE_ATTRIBUTES||(attributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))){++skipped;continue;}
            auto bytes=fs::file_size(path,error);if(error||!seen.insert(fileIdentity(path)).second){++skipped;continue;}
            Row row;row.path=fs::absolute(path);row.before=bytes;row.format=detectFormat(path);
            auto savedStatus=i18n::canonical(profiles::decode(data[i][1]));
            for(auto known:{L"Comprimido",L"Descomprimido",L"Teste OK",L"Consultado",L"Erro / não processado",L"Erro",L"Interrompido",L"Não iniciado"})
                if(savedStatus==known){row.status=tr(known);break;}
            if(header.size()==12&&(i18n::canonical(profiles::decode(header[10]))==L"Detalhe (output)"||i18n::canonical(profiles::decode(header[10]))==L"Detalhes (output)"))row.detailMessage=profiles::decode(data[i][10]);
            row.failed=savedStatus==L"Erro"||savedStatus==L"Erro / não processado"||savedStatus==L"Falhou"||savedStatus==L"Interrompido";
            imported.push_back(std::move(row));
        }
        if(imported.empty()){note(tr(L"Nenhum arquivo válido no CSV. A lista atual foi mantida."));return;}
        rows=std::move(imported);currentRow=-1;dirty=false;fillGrid();setBusy(false);syncProgressLayout();
        setProgress(FILEPROGRESS,0);setProgress(OVERALL,0);
        std::wstring summary=std::wstring(tr(L"CSV importado: "))+std::to_wstring(rows.size())+tr(L" | Ignorados: ")+std::to_wstring(skipped);
        set(STATUS,summary);appendLog(summary+L"\r\n");note(summary);
    }catch(const std::exception& error){note(std::wstring(tr(L"Falha ao importar CSV: "))+wide(error.what()));}
}
void exportResults() {
    wchar_t b[32768]{};wcscpy_s(b,32768,i18n::english?L"upx-results.csv":L"upx-resultados.csv");OPENFILENAMEW o{};o.lStructSize=sizeof(o);o.hwndOwner=win;
    o.lpstrTitle=tr(L"Exportar relatório");
    std::wstring filter=tr(L"Relatório CSV");filter+=L'\0';filter+=L"*.csv";filter+=L'\0';filter+=tr(L"Log de processamento");filter+=L'\0';filter+=L"*.txt";filter.append(2,L'\0');
    o.lpstrFilter=filter.c_str();o.lpstrFile=b;o.nMaxFile=32768;o.lpstrDefExt=L"csv";
    o.Flags=OFN_OVERWRITEPROMPT|OFN_PATHMUSTEXIST|OFN_NOCHANGEDIR;
    if(!GetSaveFileNameW(&o))return;
    std::ofstream f(fs::path(b),std::ios::binary);if(!f){note(tr(L"Não foi possível gravar o relatório."));return;}f<<"\xEF\xBB\xBF";
    if(o.nFilterIndex==2||core::lower(fs::path(b).extension().wstring())==L".txt")f<<utf8(logText);
    else {
        f<<utf8(tr(L"Arquivo;Status;Progresso;Antes (bytes);Depois (bytes);Diferença (bytes);Ratio (%);"))<<utf8(tr(L"Diferença (%)"))<<';'<<utf8(tr(L"Formato"))<<';'<<utf8(tr(L"Extensão"))<<';'<<utf8(tr(L"Detalhes (output)"))<<';'<<utf8(tr(L"Caminho"))<<"\r\n";
        auto csv=[](std::wstring s){std::wstring r=L"\"";if(!s.empty()&&(s[0]==L'='||s[0]==L'+'||s[0]==L'-'||s[0]==L'@'))r+=L"'";
            for(auto c:s){if(c==L'\"')r+=L'\"';r+=c;}return utf8(r+L"\"");};
        for(int v=0;v<ListView_GetItemCount(controls[GRID]);++v) {
            const auto& r=rows.at(modelIndex(v));
            f<<csv(r.path.filename().wstring())<<';'<<csv(tr(r.status))<<';'<<csv(i18n::status(r.progress))<<';'<<r.before<<';';if(r.finalSize)f<<r.after;f<<';';
            if(r.finalSize)f<<core::difference(r.before,r.after);f<<';';
            if(r.finalSize&&r.before)f<<100.0*r.after/r.before;f<<';';
            if(r.finalSize&&r.before)f<<core::differencePercent(r.before,r.after);
            f<<';'<<csv(r.format)<<';'<<csv(core::extensionLabel(r.path.extension().wstring()))<<';'<<csv(outputDetail(r))<<';'<<csv(r.path.wstring())<<"\r\n";
        }
    }f.close();note(f?tr(L"Relatório salvo."):tr(L"Falha ao concluir a gravação do relatório."));
}
void rememberLayout() {
    for(HWND child=GetWindow(win,GW_CHILD);child;child=GetWindow(child,GW_HWNDNEXT)){
        RECT r;GetWindowRect(child,&r);wchar_t cls[64];GetClassNameW(child,cls,64);
        if(_wcsicmp(cls,L"ComboBox")==0){
            RECT dropped{};
            // The dropdown may be wider than the closed control. Preserve only its height.
            if(SendMessageW(child,CB_GETDROPPEDCONTROLRECT,0,reinterpret_cast<LPARAM>(&dropped)))
                r.bottom=r.top+(dropped.bottom-dropped.top);
        }
        MapWindowPoints(nullptr,win,reinterpret_cast<POINT*>(&r),2);
        originalLayout[child]={MulDiv(r.left,96,dpi),MulDiv(r.top,96,dpi),MulDiv(r.right,96,dpi),MulDiv(r.bottom,96,dpi)};
    }
}
void layout(int width,int height) {
    int w=MulDiv(width,96,dpi),h=MulDiv(height,96,dpi);
    sourceHeight=std::clamp(sourceHeight,88,88+std::max(0,h-735));int delta=sourceHeight-88;
    auto move=[&](int id,int x,int y,int cw,int ch){MoveWindow(controls[id],scale(x),scale(y),scale(cw),scale(ch),TRUE);};
    for(auto& entry:originalLayout){const RECT& r=entry.second;if(r.top>=182&&r.top<374)
        MoveWindow(entry.first,scale(r.left),scale(r.top+delta),scale(r.right-r.left),scale(r.bottom-r.top),TRUE);}
    move(UPX,64,14,w-238,26);move(UPXBROWSE,w-168,12,152,30);
    move(SOURCES,16,83,w-190,sourceHeight);move(RECURSE,w-168,87,152,24);move(REMOVE,w-168,83+sourceHeight-54,152,24);move(CLEAR,w-168,83+sourceHeight-24,152,24);
    move(SPLITTER,16,83+sourceHeight+4,w-32,7);
    move(EXTENSIONS,102,184+delta,w-118,26);
    move(ADVANCED,16,274+delta,188,28);move(BACKUP,221,274+delta,150,28);
    move(BACKUPMENU,406,274+delta,190,28);
    move(CONTEXTMENU,611,274+delta,137,28);
    move(THEME,396,48,130,28);
    move(KEEPSETTINGS,w-340,238+delta,156,28);move(RESETSETTINGS,w-168,238+delta,152,28);
    move(SAVEPROFILE,w-340,274+delta,156,28);move(HELP,w-168,274+delta,152,28);
    move(COMMAND,16,311+delta,w-32,25);
    move(SCAN,179,340+delta,128,29);
    move(GRID,16,374+delta,w-32,std::max(80,h-632-delta+(singleFileProgress?30:0)));
    int y=h-250+(singleFileProgress?30:0);move(STATUS,16,y,w-32,22);move(CURRENT,16,y+24,w-76,22);move(CLEARLOG,w-44,y+20,28,28);
    move(FILEPROGRESS,16,y+49,w-32,24);move(OVERALL,16,y+(singleFileProgress?49:79),w-32,24);
    ShowWindow(controls[FILEPROGRESS],singleFileProgress?SW_HIDE:SW_SHOWNOACTIVATE);
    ShowWindow(controls[OVERALL],SW_SHOWNOACTIVATE);
    move(LOG,16,h-138,w-32,120);
}
void progressLayout(bool single){
    singleFileProgress=single;RECT r;GetClientRect(win,&r);layout(r.right,r.bottom);
}
void syncProgressLayout(){
    if(!layoutReady||busy)return;
    int marked=0;for(int i=0;i<ListView_GetItemCount(controls[GRID])&&marked<2;++i)if(ListView_GetCheckState(controls[GRID],i))++marked;
    bool single=marked==1||(marked==0&&rows.size()==1);
    if(single!=singleFileProgress)progressLayout(single);
}
LRESULT CALLBACK splitterProc(HWND h,UINT m,WPARAM w,LPARAM l,UINT_PTR,DWORD_PTR) {
    if(m==WM_SETCURSOR){SetCursor(LoadCursorW(nullptr,IDC_SIZENS));return TRUE;}
    if(m==WM_LBUTTONDOWN){POINT p;GetCursorPos(&p);splitterStart=p.y;splitterHeight=sourceHeight;sizingSources=true;SetCapture(h);return 0;}
    if(m==WM_MOUSEMOVE&&sizingSources){POINT p;GetCursorPos(&p);sourceHeight=splitterHeight+MulDiv(p.y-splitterStart,96,dpi);
        RECT r;GetClientRect(win,&r);layout(r.right,r.bottom);return 0;}
    if(m==WM_LBUTTONUP){sizingSources=false;ReleaseCapture();return 0;}
    if(m==WM_CAPTURECHANGED){sizingSources=false;return 0;}
    if(m==WM_LBUTTONDBLCLK){sourceHeight=88;RECT r;GetClientRect(win,&r);layout(r.right,r.bottom);return 0;}
    return DefSubclassProc(h,m,w,l);
}

void createUi() {
    add(L"STATIC",L"UPX",0,0,16,18,45,22);
    add(L"EDIT",L"",ES_READONLY|ES_AUTOHSCROLL|WS_TABSTOP,UPX,64,14,850,26,WS_EX_CLIENTEDGE);
    add(L"BUTTON",tr(L"Localizar…"),WS_TABSTOP,UPXBROWSE,940,12,110,30);
    add(L"BUTTON",tr(L"Adicionar arquivos…"),WS_TABSTOP,FILES,16,48,180,28);
    add(L"BUTTON",tr(L"Adicionar diretório…"),WS_TABSTOP,FOLDER,206,48,180,28);
    add(L"BUTTON",tr(L"Backups…"),BS_SPLITBUTTON|WS_TABSTOP,BACKUPMENU,406,274,190,28);
    EnableWindow(controls[BACKUPMENU],FALSE);
    add(L"BUTTON",tr(L"Perfis…"),BS_SPLITBUTTON|WS_TABSTOP,SAVEPROFILE,764,274,156,28);
    add(L"BUTTON",tr(L"Manter configurações"),BS_AUTOCHECKBOX|WS_TABSTOP,KEEPSETTINGS,764,238,156,28);
    add(L"BUTTON",tr(L"Restaurar padrões"),WS_TABSTOP,RESETSETTINGS,936,238,152,28);
    add(L"LISTBOX",L"",LBS_EXTENDEDSEL|LBS_NOINTEGRALHEIGHT|WS_VSCROLL|WS_HSCROLL|WS_TABSTOP,SOURCES,16,83,850,88,WS_EX_CLIENTEDGE);
    SendMessageW(controls[SOURCES],LB_SETHORIZONTALEXTENT,scale(2500),0);
    add(L"BUTTON",tr(L"Subdiretórios"),BS_AUTOCHECKBOX|WS_TABSTOP,RECURSE,888,87,154,24);
    add(L"BUTTON",tr(L"Remover origem"),WS_TABSTOP,REMOVE,936,117,152,24);
    add(L"BUTTON",tr(L"Limpar lista"),WS_TABSTOP,CLEAR,936,147,152,24);
    add(L"STATIC",tr(L"Extensões"),0,0,16,188,86,22);
    add(L"EDIT",L"",ES_READONLY|ES_AUTOHSCROLL|WS_TABSTOP,EXTENSIONS,102,184,775,26,WS_EX_CLIENTEDGE);
    add(L"STATIC",L"",SS_NOTIFY|SS_ETCHEDHORZ,SPLITTER,16,175,1048,7);
    SetWindowSubclass(controls[SPLITTER],splitterProc,1,0);
    add(L"STATIC",tr(L"Nível / estratégia"),0,0,16,216,188,20);
    add(L"STATIC",tr(L"Algoritmo"),0,0,221,216,169,20);
    add(L"STATIC",tr(L"Filtro"),0,0,406,216,190,20);
    auto level=add(L"COMBOBOX",L"",CBS_DROPDOWNLIST|WS_TABSTOP|WS_VSCROLL,LEVEL,16,240,188,380);
    items(level,{tr(L"Padrão do UPX"),tr(L"1 — Mais rápido"),L"2",L"3",L"4",L"5",L"6",L"7",L"8",tr(L"9 — Maior compressão"),L"Best (--best)",L"Brute (--brute)",L"Ultra Brute (--ultra-brute)"});
    items(add(L"COMBOBOX",L"",CBS_DROPDOWNLIST|WS_TABSTOP,ALGORITHM,221,240,169,240),
        {tr(L"Automático"),L"LZMA (--lzma)",tr(L"Sem LZMA (--no-lzma)"),L"NRV2B",L"NRV2D",L"NRV2E"});
    items(add(L"COMBOBOX",L"",CBS_DROPDOWNLIST|WS_TABSTOP,FILTER,406,240,190,180),
        {tr(L"Automático"),tr(L"Todos os filtros"),tr(L"Sem filtro"),tr(L"ID personalizado (avançado)")});
    add(L"BUTTON",tr(L"Realizar backup"),BS_AUTOCHECKBOX|WS_TABSTOP,BACKUP,221,274,150,28);
    add(L"BUTTON",tr(L"Opções avançadas…"),WS_TABSTOP,ADVANCED,16,274,188,28);
    add(L"BUTTON",tr(L"Tema escuro"),BS_AUTOCHECKBOX|WS_TABSTOP,THEME,396,48,130,28);
    add(L"BUTTON",tr(L"Menu contexto"),BS_SPLITBUTTON|WS_TABSTOP,CONTEXTMENU,611,274,137,28);
    add(L"BUTTON",tr(L"Ajuda UPX"),WS_TABSTOP,HELP,936,274,152,28);
    add(L"EDIT",L"",ES_READONLY|ES_AUTOHSCROLL,COMMAND,16,311,1024,25,WS_EX_CLIENTEDGE);
    items(add(L"COMBOBOX",L"",CBS_DROPDOWNLIST|WS_TABSTOP,ACTION,16,342,155,170),{tr(L"Comprimir"),tr(L"Descomprimir"),tr(L"Testar integridade"),tr(L"Consultar (UPX -l)")});
    add(L"BUTTON",tr(L"Listar arquivos"),WS_TABSTOP,SCAN,179,340,128,29);
    add(L"BUTTON",tr(L"Iniciar"),WS_TABSTOP|BS_DEFPUSHBUTTON,START,315,340,78,29);
    add(L"BUTTON",tr(L"Parar execução"),BS_SPLITBUTTON|WS_TABSTOP,STOP,401,340,134,29);
    add(L"BUTTON",tr(L"Marcar"),BS_SPLITBUTTON|WS_TABSTOP,MARK,543,340,86,29);
    add(L"BUTTON",tr(L"Remover"),WS_TABSTOP,REMOVEGRID,637,340,86,29);
    add(L"BUTTON",tr(L"Exportar…"),WS_TABSTOP,EXPORT,731,340,90,29);
    add(L"BUTTON",tr(L"Importar…"),WS_TABSTOP,IMPORTCSV,829,340,88,29);
    add(L"BUTTON",tr(L"Sobre"),WS_TABSTOP,ABOUT,925,340,64,29);
    add(L"BUTTON",tr(L"Limpar log"),BS_OWNERDRAW|WS_TABSTOP,CLEARLOG,1036,590,28,28);
    add(L"BUTTON",L"Switch to English",BS_OWNERDRAW|WS_TABSTOP,LANGUAGE,997,340,42,29);
}
HWND cellTip=nullptr;std::wstring cellTipText;int tipRow=-1,tipColumn=-1;
void hideCellTip(){if(cellTip){TOOLINFOW ti{};ti.cbSize=sizeof(ti);ti.hwnd=controls[GRID];ti.uId=1;SendMessageW(cellTip,TTM_TRACKACTIVATE,FALSE,reinterpret_cast<LPARAM>(&ti));}}
LRESULT CALLBACK gridTipProc(HWND h,UINT m,WPARAM w,LPARAM l,UINT_PTR,DWORD_PTR){
    if(m==WM_MOUSEMOVE){
        POINT pt;GetCursorPos(&pt);ScreenToClient(h,&pt);LVHITTESTINFO hit{};hit.pt=pt;ListView_SubItemHitTest(h,&hit);
        if(hit.iItem!=tipRow||hit.iSubItem!=tipColumn){hideCellTip();tipRow=hit.iItem;tipColumn=hit.iSubItem;}
        TRACKMOUSEEVENT track{sizeof(track),TME_HOVER|TME_LEAVE,h,HOVER_DEFAULT};TrackMouseEvent(&track);
    }else if(m==WM_MOUSEHOVER){
        POINT pt;GetCursorPos(&pt);POINT local=pt;ScreenToClient(h,&local);LVHITTESTINFO hit{};hit.pt=local;ListView_SubItemHitTest(h,&hit);
        int i=modelIndex(hit.iItem);int col=hit.iSubItem;
        if(i>=0&&i<static_cast<int>(rows.size())&&(col==0||col==10||col==11)){
            cellTipText=col==0?rows[i].path.filename().wstring():col==10?rows[i].path.wstring():outputDetail(rows[i]);
            RECT r{},client{};ListView_GetSubItemRect(h,hit.iItem,col,LVIR_LABEL,&r);
            if(col==0){ListView_GetItemRect(h,hit.iItem,&r,LVIR_LABEL);r.right=ListView_GetColumnWidth(h,0)+r.left;RECT bounds{};ListView_GetItemRect(h,hit.iItem,&bounds,LVIR_BOUNDS);r.right=bounds.left+ListView_GetColumnWidth(h,0);}
            GetClientRect(h,&client);int available=std::max(0,static_cast<int>(std::min(r.right,client.right)-std::max(r.left,client.left)))-scale(8);
            HDC dc=GetDC(h);auto previous=SelectObject(dc,reinterpret_cast<HFONT>(SendMessageW(h,WM_GETFONT,0,0)));SIZE size{};
            GetTextExtentPoint32W(dc,cellTipText.c_str(),static_cast<int>(cellTipText.size()),&size);SelectObject(dc,previous);ReleaseDC(h,dc);
            if(!cellTipText.empty()&&(size.cx>available||cellTipText.find(L'\n')!=std::wstring::npos)){
                TOOLINFOW ti{};ti.cbSize=sizeof(ti);ti.hwnd=h;ti.uId=1;ti.lpszText=cellTipText.data();
                SendMessageW(cellTip,TTM_UPDATETIPTEXTW,0,reinterpret_cast<LPARAM>(&ti));
                SendMessageW(cellTip,TTM_TRACKPOSITION,0,MAKELPARAM(pt.x+scale(12),pt.y+scale(20)));
                SendMessageW(cellTip,TTM_TRACKACTIVATE,TRUE,reinterpret_cast<LPARAM>(&ti));
            }
        }
        return 0; // Our tooltip hover must never reach the list-view's selection logic.
    }else if(m==WM_MOUSELEAVE||m==WM_MOUSEWHEEL||m==WM_HSCROLL||m==WM_VSCROLL||m==WM_LBUTTONDOWN||m==WM_KEYDOWN||m==WM_SIZE||m==LVM_DELETEALLITEMS||m==LVM_SORTITEMS){hideCellTip();tipRow=tipColumn=-1;}
    return DefSubclassProc(h,m,w,l);
}
void createCellTip(){
    cellTip=CreateWindowExW(WS_EX_TOPMOST,TOOLTIPS_CLASSW,nullptr,WS_POPUP|TTS_NOPREFIX|TTS_ALWAYSTIP,CW_USEDEFAULT,CW_USEDEFAULT,CW_USEDEFAULT,CW_USEDEFAULT,controls[GRID],nullptr,instance,nullptr);
    TOOLINFOW ti{};ti.cbSize=sizeof(ti);ti.uFlags=TTF_TRACK|TTF_ABSOLUTE;ti.hwnd=controls[GRID];ti.uId=1;ti.lpszText=const_cast<wchar_t*>(L"");
    SendMessageW(cellTip,TTM_ADDTOOLW,0,reinterpret_cast<LPARAM>(&ti));SendMessageW(cellTip,TTM_SETMAXTIPWIDTH,0,scale(720));
    SetWindowSubclass(controls[GRID],gridTipProc,3,0);
}

void createRest() {
    add(WC_LISTVIEWW,L"",LVS_REPORT|LVS_SHOWSELALWAYS|WS_TABSTOP,GRID,16,374,1048,200,WS_EX_CLIENTEDGE);
    ListView_SetExtendedListViewStyle(controls[GRID],LVS_EX_FULLROWSELECT|LVS_EX_GRIDLINES|LVS_EX_CHECKBOXES|LVS_EX_DOUBLEBUFFER);
    ListView_SetExtendedListViewStyleEx(controls[GRID],LVS_EX_TRACKSELECT|LVS_EX_ONECLICKACTIVATE|LVS_EX_TWOCLICKACTIVATE,0);
    const wchar_t* names[]={tr(L"Arquivo"),tr(L"Status"),tr(L"Progresso"),tr(L"Antes (bytes)"),tr(L"Depois (bytes)"),tr(L"Diferença (bytes)"),tr(L"Ratio (%)"),tr(L"Diferença (%)"),tr(L"Formato"),tr(L"Extensão"),tr(L"Caminho completo"),tr(L"Detalhes (output)")};
    int widths[]={210,165,154,115,115,130,100,135,112,88,420,500};
    for(int i=0;i<12;++i){LVCOLUMNW c{};c.mask=LVCF_TEXT|LVCF_WIDTH|LVCF_FMT;c.pszText=const_cast<wchar_t*>(names[i]);c.cx=scale(widths[i]);c.fmt=(i>=3&&i<=7)?LVCFMT_RIGHT:LVCFMT_LEFT;ListView_InsertColumn(controls[GRID],i,&c);}
    createCellTip();
    add(L"STATIC",tr(L"Adicione as origens e clique em Listar arquivos."),SS_LEFTNOWORDWRAP|SS_ENDELLIPSIS,STATUS,16,578,1048,24);
    add(L"STATIC",L"0.00%",SS_OWNERDRAW,FILEPROGRESS,16,596,1048,24);
    add(L"STATIC",L"0.00%",SS_OWNERDRAW,OVERALL,16,626,1048,24);
    captions.erase(controls[FILEPROGRESS]);captions.erase(controls[OVERALL]);
    add(L"STATIC",tr(L"Progresso do arquivo via UPX; total proporcional ao tamanho dos arquivos."),SS_LEFTNOWORDWRAP|SS_ENDELLIPSIS,CURRENT,16,629,1048,22);
    add(L"EDIT",L"",ES_MULTILINE|ES_READONLY|ES_AUTOVSCROLL|ES_AUTOHSCROLL|WS_VSCROLL|WS_HSCROLL|WS_TABSTOP,LOG,16,662,1048,120,WS_EX_CLIENTEDGE);
    SetWindowSubclass(controls[LOG],logProc,4,0);
    SendMessageW(controls[LOG],WM_SETFONT,reinterpret_cast<WPARAM>(logFont),TRUE);
    SendMessageW(controls[LOG],EM_SETLIMITTEXT,2000000,0);
    EnableWindow(controls[STOP],FALSE);EnableWindow(controls[START],FALSE);loadSettings();applyLanguage();updateCommand();
}
// Paint flags with GDI: no emoji fonts, image DLLs or external assets are required.
void loadGlobe(){
    Gdiplus::GdiplusStartupInput startup;
    if(Gdiplus::GdiplusStartup(&graphicsToken,&startup,nullptr)!=Gdiplus::Ok){graphicsToken=0;return;}
    HRSRC resource=FindResourceW(instance,MAKEINTRESOURCEW(300),RT_RCDATA);if(!resource)return;
    DWORD bytes=SizeofResource(instance,resource);HGLOBAL loaded=LoadResource(instance,resource);
    const void* source=LockResource(loaded);if(!bytes||!source)return;
    HGLOBAL memory=GlobalAlloc(GMEM_MOVEABLE,bytes);if(!memory)return;
    void* destination=GlobalLock(memory);if(!destination){GlobalFree(memory);return;}
    memcpy(destination,source,bytes);GlobalUnlock(memory);
    if(FAILED(CreateStreamOnHGlobal(memory,TRUE,&globeStream))){GlobalFree(memory);return;}
    globeImage=Gdiplus::Bitmap::FromStream(globeStream);
    if(globeImage&&globeImage->GetLastStatus()!=Gdiplus::Ok){delete globeImage;globeImage=nullptr;}
}
void releaseGlobe(){
    delete globeImage;globeImage=nullptr;if(globeStream){globeStream->Release();globeStream=nullptr;}
    if(graphicsToken){Gdiplus::GdiplusShutdown(graphicsToken);graphicsToken=0;}
}
void drawClearLogButton(const DRAWITEMSTRUCT& item){
    HDC dc=item.hDC;RECT r=item.rcItem;FillRect(dc,&r,theme::background);
    int saved=SaveDC(dc);int x=(r.left+r.right)/2,y=(r.top+r.bottom)/2;
    if(item.itemState&ODS_SELECTED){x+=scale(1);y+=scale(1);}
    HPEN pen=CreatePen(PS_SOLID,std::max(1,scale(1)),theme::text());SelectObject(dc,pen);SelectObject(dc,GetStockObject(NULL_BRUSH));
    Rectangle(dc,x-scale(6),y-scale(5),x+scale(7),y+scale(9));
    MoveToEx(dc,x-scale(8),y-scale(7),nullptr);LineTo(dc,x+scale(9),y-scale(7));
    MoveToEx(dc,x-scale(3),y-scale(7),nullptr);LineTo(dc,x-scale(3),y-scale(10));LineTo(dc,x+scale(4),y-scale(10));LineTo(dc,x+scale(4),y-scale(7));
    for(int d=-3;d<=3;d+=3){MoveToEx(dc,x+scale(d),y-scale(2),nullptr);LineTo(dc,x+scale(d),y+scale(6));}
    if(item.itemState&ODS_FOCUS){InflateRect(&r,-scale(2),-scale(2));DrawFocusRect(dc,&r);}
    RestoreDC(dc,saved);DeleteObject(pen);
}
void drawLanguageButton(const DRAWITEMSTRUCT& item){
    HDC dc=item.hDC;RECT r=item.rcItem;FillRect(dc,&r,theme::background);
    if(globeImage){
        Gdiplus::Graphics graphics(dc);graphics.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
        const double factor=std::min(static_cast<double>(scale(25))/globeImage->GetWidth(),static_cast<double>(scale(25))/globeImage->GetHeight());
        int width=static_cast<int>(globeImage->GetWidth()*factor),height=static_cast<int>(globeImage->GetHeight()*factor);
        graphics.DrawImage(globeImage,(r.left+r.right-width)/2,(r.top+r.bottom-height)/2,width,height);
    }
}
void chooseLanguage(){
    if(busy)return;HMENU menu=CreatePopupMenu();if(!menu)return;
    HBITMAP flags[9]{};
    for(int i=0;i<9;++i){
        AppendMenuW(menu,MF_STRING|(i==i18n::active()?MF_CHECKED:0),i+1,i18n::names[i]);
        flags[i]=static_cast<HBITMAP>(LoadImageW(instance,MAKEINTRESOURCEW(200+i),IMAGE_BITMAP,scale(30),scale(20),LR_CREATEDIBSECTION));
        MENUITEMINFOW item{};item.cbSize=sizeof(item);item.fMask=MIIM_BITMAP;item.hbmpItem=flags[i];SetMenuItemInfoW(menu,i,TRUE,&item);
    }
    RECT r;GetWindowRect(controls[LANGUAGE],&r);UINT selected=TrackPopupMenu(menu,TPM_RETURNCMD|TPM_NONOTIFY|TPM_RIGHTALIGN,r.right,r.bottom,0,win,nullptr);
    DestroyMenu(menu);for(auto flag:flags)if(flag)DeleteObject(flag);
    if(selected){i18n::setLanguage(static_cast<int>(selected)-1);SetThreadUILanguage(i18n::localeIds[i18n::active()]);applyLanguage();saveSettings();}
}
void updateShortcutHints(){
    if(!shortcutTip){
        shortcutTip=CreateWindowExW(WS_EX_TOPMOST,TOOLTIPS_CLASSW,nullptr,WS_POPUP|TTS_ALWAYSTIP,
            CW_USEDEFAULT,CW_USEDEFAULT,CW_USEDEFAULT,CW_USEDEFAULT,win,nullptr,instance,nullptr);
        SendMessageW(shortcutTip,TTM_SETMAXTIPWIDTH,0,scale(420));
    }
    std::map<int,std::wstring> labels;
    for(const auto& shortcut:shortcuts){
        auto& text=labels[shortcut.target];if(!text.empty())text+=L"\r\n";
        text+=tr(shortcut.caption);
        if(shortcut.unmodified)text+=L" (F1)";
        else{text+=shortcut.control?L" (Ctrl+":L" (Alt+";if(shortcut.shift)text+=L"Shift+";text+=shortcut.key;text+=L")";}
    }
    for(const auto& label:labels){
        bool exists=shortcutHints.count(label.first)!=0;auto& text=shortcutHints[label.first];text=label.second;
        TOOLINFOW info{};info.cbSize=sizeof(info);info.uFlags=TTF_IDISHWND|TTF_SUBCLASS;
        info.hwnd=win;info.uId=reinterpret_cast<UINT_PTR>(controls[label.first]);info.lpszText=text.data();
        SendMessageW(shortcutTip,exists?TTM_UPDATETIPTEXTW:TTM_ADDTOOLW,0,reinterpret_cast<LPARAM>(&info));
    }
}
void applyLanguage() {
    auto previousStatus=txt(STATUS);
    for(const auto& c:captions)if(c.first!=controls[STATUS]&&c.first!=controls[CURRENT]&&c.first!=controls[LANGUAGE])
        SetWindowTextW(c.first,tr(c.second).c_str());
    // Rebuild text only; index-based UPX choices and every checked row stay unchanged.
    for(const auto& c:comboCaptions) {
        int selected=choice(c.first);SendMessageW(c.first,CB_RESETCONTENT,0,0);
        for(const auto& text:c.second){auto label=tr(text);SendMessageW(c.first,CB_ADDSTRING,0,reinterpret_cast<LPARAM>(label.c_str()));}
        select(c.first,selected);SendMessageW(c.first,CB_SETDROPPEDWIDTH,scale(310),0);
    }
    for(int i=0;i<12;++i){wchar_t text[128];LVCOLUMNW col{};col.mask=LVCF_TEXT;col.pszText=text;col.cchTextMax=128;
        if(ListView_GetColumn(controls[GRID],i,&col)){col.pszText=const_cast<wchar_t*>(tr(text));ListView_SetColumn(controls[GRID],i,&col);}}
    for(size_t i=0;i<rows.size();++i)paintRow(static_cast<int>(i));
    set(STATUS,i18n::status(previousStatus));
    if(currentRow>=0&&currentRow<static_cast<int>(rows.size())) {
        auto& r=rows[currentRow];set(CURRENT,r.path.filename().wstring()+L" — "+tr(r.status)+L" | "+i18n::status(r.progress));
    }else set(CURRENT,tr(L"Progresso do arquivo via UPX; total proporcional ao tamanho dos arquivos."));
    const wchar_t* target=tr(L"Idioma");
    set(LANGUAGE,target);InvalidateRect(controls[LANGUAGE],nullptr,TRUE);
    TOOLINFOW info{};info.cbSize=sizeof(info);info.uFlags=TTF_IDISHWND|TTF_SUBCLASS;
    info.hwnd=win;info.uId=reinterpret_cast<UINT_PTR>(controls[LANGUAGE]);info.lpszText=const_cast<wchar_t*>(target);
    if(!languageTip){
        languageTip=CreateWindowExW(WS_EX_TOPMOST,TOOLTIPS_CLASSW,nullptr,WS_POPUP|TTS_ALWAYSTIP,CW_USEDEFAULT,CW_USEDEFAULT,CW_USEDEFAULT,CW_USEDEFAULT,win,nullptr,instance,nullptr);
        SendMessageW(languageTip,TTM_ADDTOOLW,0,reinterpret_cast<LPARAM>(&info));
    }else SendMessageW(languageTip,TTM_UPDATETIPTEXTW,0,reinterpret_cast<LPARAM>(&info));
    if(shellctx::isInstalled())shellctx::install(selfPath);
    updateShortcutHints();
    updateCommand();
    theme::apply(win);theme::apply(advanced);
}

struct PopupItem { std::wstring label; UINT id=0; bool separator=false; bool disabled=false; };
const std::vector<PopupItem>* activePopupItems=nullptr;
std::wstring popupMenuPlain(const std::wstring& label) {
    std::wstring out;
    for(size_t i=0;i<label.size();++i){
        if(label[i]==L'&'){ if(i+1<label.size()&&label[i+1]==L'&'){out+=L'&';++i;} }
        else out+=label[i];
    }
    return out;
}
UINT showThemedPopup(const std::vector<PopupItem>& items,int x,int y,UINT flags) {
    HMENU menu=CreatePopupMenu(); if(!menu) return 0;
    MENUINFO info{}; info.cbSize=sizeof(info); info.fMask=MIM_BACKGROUND|MIM_APPLYTOSUBMENUS;
    info.hbrBack=theme::dark?theme::field:GetSysColorBrush(COLOR_MENU);
    SetMenuInfo(menu,&info);
    for(size_t i=0;i<items.size();++i){
        MENUITEMINFOW entry{}; entry.cbSize=sizeof(entry);
        entry.fMask=MIIM_ID|MIIM_DATA|MIIM_FTYPE|MIIM_STATE;
        entry.fType=items[i].separator?MFT_SEPARATOR|MFT_OWNERDRAW:MFT_OWNERDRAW;
        entry.wID=items[i].id; entry.dwItemData=static_cast<ULONG_PTR>(i);
        entry.fState=items[i].disabled?MFS_GRAYED:MFS_ENABLED;
        InsertMenuItemW(menu,static_cast<UINT>(i),TRUE,&entry);
    }
    activePopupItems=&items;
    UINT selected=TrackPopupMenu(menu,TPM_RETURNCMD|TPM_NONOTIFY|flags,x,y,0,win,nullptr);
    activePopupItems=nullptr;
    DestroyMenu(menu);
    return selected;
}
bool measurePopupMenuItem(MEASUREITEMSTRUCT& item) {
    if(item.CtlType!=ODT_MENU||!activePopupItems||item.itemData>=activePopupItems->size())return false;
    const auto& entry=(*activePopupItems)[item.itemData];
    if(entry.separator){ item.itemWidth=scale(10); item.itemHeight=scale(9); return true; }
    HDC dc=GetDC(win); if(!dc)return false;
    auto old=SelectObject(dc,font);
    auto plain=popupMenuPlain(entry.label);
    auto tab=plain.find(L'\t');
    std::wstring left=tab==std::wstring::npos?plain:plain.substr(0,tab);
    std::wstring right=tab==std::wstring::npos?std::wstring{}:plain.substr(tab+1);
    SIZE leftSize{}; GetTextExtentPoint32W(dc,left.c_str(),static_cast<int>(left.size()),&leftSize);
    int width=leftSize.cx+scale(20);
    if(!right.empty()){
        SIZE rightSize{}; GetTextExtentPoint32W(dc,right.c_str(),static_cast<int>(right.size()),&rightSize);
        width+=scale(32)+rightSize.cx;
    }
    TEXTMETRIC tm{}; GetTextMetrics(dc,&tm);
    SelectObject(dc,old); ReleaseDC(win,dc);
    item.itemWidth=static_cast<UINT>(width);
    item.itemHeight=static_cast<UINT>(std::max(static_cast<int>(tm.tmHeight)+scale(8),scale(24)));
    return true;
}
void drawPopupMenuItem(const DRAWITEMSTRUCT& item) {
    if(item.CtlType!=ODT_MENU||!activePopupItems||item.itemData>=activePopupItems->size())return;
    const auto& entry=(*activePopupItems)[item.itemData];
    HDC dc=item.hDC; RECT r=item.rcItem;
    bool selected=(item.itemState&ODS_SELECTED)!=0;
    bool disabled=(item.itemState&(ODS_DISABLED|ODS_GRAYED))!=0;
    COLORREF bg=theme::dark?(selected?RGB(0,105,200):theme::surface()):(selected?GetSysColor(COLOR_HIGHLIGHT):GetSysColor(COLOR_MENU));
    COLORREF fg=theme::dark?(disabled?theme::muted():selected?RGB(255,255,255):theme::text()):(disabled?GetSysColor(COLOR_GRAYTEXT):selected?GetSysColor(COLOR_HIGHLIGHTTEXT):GetSysColor(COLOR_MENUTEXT));
    HBRUSH brush=CreateSolidBrush(bg); FillRect(dc,&r,brush); DeleteObject(brush);
    if(entry.separator){
        RECT line{r.left+scale(8),(r.top+r.bottom)/2,r.right-scale(8),(r.top+r.bottom)/2+1};
        HBRUSH lineBrush=CreateSolidBrush(theme::dark?RGB(74,78,85):GetSysColor(COLOR_BTNSHADOW));
        FillRect(dc,&line,lineBrush); DeleteObject(lineBrush);
        return;
    }
    int saved=SaveDC(dc); SelectObject(dc,font); SetBkMode(dc,TRANSPARENT); SetTextColor(dc,fg);
    int pad=scale(10);
    auto tab=entry.label.find(L'\t');
    std::wstring mainText=tab==std::wstring::npos?entry.label:entry.label.substr(0,tab);
    RECT textRect{r.left+pad,r.top,r.right-pad,r.bottom};
    DrawTextW(dc,mainText.c_str(),-1,&textRect,DT_SINGLELINE|DT_VCENTER);
    if(tab!=std::wstring::npos){
        std::wstring accel=entry.label.substr(tab+1);
        SetTextColor(dc,disabled||selected?fg:theme::dark?theme::muted():GetSysColor(COLOR_GRAYTEXT));
        RECT accelRect{r.left+pad,r.top,r.right-pad,r.bottom};
        DrawTextW(dc,accel.c_str(),-1,&accelRect,DT_SINGLELINE|DT_VCENTER|DT_RIGHT);
    }
    if(item.itemState&ODS_CHECKED){
        RECT check{r.left+scale(2),r.top,r.left+pad,r.bottom};
        DrawTextW(dc,L"✓",1,&check,DT_SINGLELINE|DT_VCENTER|DT_CENTER);
    }
    RestoreDC(dc,saved);
}
LRESULT CALLBACK windowProc(HWND h,UINT msg,WPARAM w,LPARAM l) {
    if(auto result=theme::message(h,msg,w,l))return *result;
    switch(msg) {
    case WM_CREATE: win=h;createUi();createRest();theme::apply(win);rememberLayout();layoutReady=true;syncProgressLayout();installDropTargets();return 0;
    case WM_SIZE: if(controls.count(GRID))layout(LOWORD(l),HIWORD(l));return 0;
    case WM_GETMINMAXINFO: {
        auto mm=reinterpret_cast<MINMAXINFO*>(l);mm->ptMinTrackSize.x=scale(1100);mm->ptMinTrackSize.y=scale(800);return 0;
    }
    case WM_MEASUREITEM: if(measurePopupMenuItem(*reinterpret_cast<MEASUREITEMSTRUCT*>(l)))return TRUE;break;
    case WM_DRAWITEM: if(reinterpret_cast<DRAWITEMSTRUCT*>(l)->CtlType==ODT_MENU){drawPopupMenuItem(*reinterpret_cast<DRAWITEMSTRUCT*>(l));return TRUE;}if(static_cast<int>(w)==CLEARLOG){drawClearLogButton(*reinterpret_cast<DRAWITEMSTRUCT*>(l));return TRUE;}if(static_cast<int>(w)==FILEPROGRESS||static_cast<int>(w)==OVERALL){drawProgress(*reinterpret_cast<DRAWITEMSTRUCT*>(l));return TRUE;}if(static_cast<int>(w)==LANGUAGE){drawLanguageButton(*reinterpret_cast<DRAWITEMSTRUCT*>(l));return TRUE;}break;
    case WM_COPYDATA: {
        auto* cds=reinterpret_cast<const COPYDATASTRUCT*>(l);
        if(cds&&cds->dwData==COPYDATA_CONTEXT_FILES&&cds->lpData&&cds->cbData>=sizeof(wchar_t)){
            std::wstring payload(static_cast<const wchar_t*>(cds->lpData));
            std::wistringstream stream(payload);
            std::wstring line;
            if(std::getline(stream,line)){
                int m=std::stoi(line);
                if(pendingContextMode==shellctx::Mode::None)pendingContextMode=static_cast<shellctx::Mode>(m);
                while(std::getline(stream,line))if(!line.empty())pendingContextFiles.emplace_back(line);
                SetTimer(win,TIMER_CONTEXT_BATCH,250,nullptr);
            }
            return TRUE;
        }
        break;
    }
    case WM_TIMER:
        if(w==TIMER_PROGRESS)updateProgress();
        else if(w==TIMER_CONTEXT_BATCH){KillTimer(win,TIMER_CONTEXT_BATCH);runPendingContextBatch();}
        return 0;
    case WM_NOTIFY: {
        auto hdr=reinterpret_cast<NMHDR*>(l);
        if(hdr->code==BCN_DROPDOWN){
            int id=GetDlgCtrlID(hdr->hwndFrom);
            if(id==MARK||id==SAVEPROFILE||id==STOP||id==BACKUPMENU||id==CONTEXTMENU){
                SendMessageW(h,WM_COMMAND,MAKEWPARAM(id,BN_CLICKED),reinterpret_cast<LPARAM>(hdr->hwndFrom));
                SendMessageW(hdr->hwndFrom,BCM_SETDROPDOWNSTATE,FALSE,0);return 0;
            }
        }
        if(hdr->hwndFrom==controls[GRID]){
            if(hdr->code==LVN_HOTTRACK)return TRUE;
            if(hdr->code==NM_CUSTOMDRAW&&theme::dark){
                auto draw=reinterpret_cast<NMLVCUSTOMDRAW*>(l);
                if(draw->nmcd.dwDrawStage==CDDS_PREPAINT)return CDRF_NOTIFYITEMDRAW;
                if(draw->nmcd.dwDrawStage==CDDS_ITEMPREPAINT){
                    int item=static_cast<int>(draw->nmcd.dwItemSpec);
                    bool blue=(ListView_GetItemState(controls[GRID],item,LVIS_SELECTED)&LVIS_SELECTED)!=0;
                    draw->clrText=blue?RGB(255,255,255):theme::text();draw->clrTextBk=blue?RGB(0,105,200):theme::surface();
                    draw->nmcd.uItemState&=~(CDIS_SELECTED|CDIS_FOCUS);return CDRF_NEWFONT;
                }
            }
            if(hdr->code==LVN_ITEMCHANGED){if(theme::dark)InvalidateRect(controls[GRID],nullptr,FALSE);updateBackupActions();if(!rebuildingGrid)syncProgressLayout();}
            if(hdr->code==LVN_COLUMNCLICK){sortGrid(reinterpret_cast<NMLISTVIEW*>(l)->iSubItem);return 0;}
            if(hdr->code==LVN_ITEMCHANGING&&busy&&!rebuildingGrid){auto item=reinterpret_cast<NMLISTVIEW*>(l);
                if((item->uChanged&LVIF_STATE)&&((item->uNewState^item->uOldState)&LVIS_STATEIMAGEMASK))return TRUE;}
        }break;
    }
    case WM_DROPFILES:ingestDrop(reinterpret_cast<HDROP>(w));DragFinish(reinterpret_cast<HDROP>(w));return 0;
    case WM_COMMAND: {
        int id=LOWORD(w),notification=HIWORD(w);
        if((id==EXTENSIONS||id==UPX)&&notification==EN_CHANGE&&!busy){dirtyQueue();return 0;}
        if((id==LEVEL||id==ALGORITHM||id==FILTER||id==ACTION)&&notification==CBN_SELCHANGE){updateCommand();if(id==ACTION){for(size_t i=0;i<rows.size();++i)paintRow(static_cast<int>(i));if(sortColumn>=0)sortGrid(sortColumn,false);}return 0;}
        if(notification!=BN_CLICKED)return 0;
        switch(id) {
        case UPXBROWSE:{auto p=chooseFiles(true);if(!p.empty())set(UPX,p[0].wstring());break;}
        case FILES:for(auto& p:chooseFiles())addSource(p);refreshSources();break;
        case FOLDER:{auto p=chooseFolder();if(!p.empty()){addSource(p);refreshSources();}break;}
        case REMOVE:for(int i=static_cast<int>(sources.size())-1;i>=0;--i)if(SendMessageW(controls[SOURCES],LB_GETSEL,i,0)>0)sources.erase(sources.begin()+i);refreshSources();break;
        case CLEAR:sources.clear();rows.clear();fillGrid();refreshSources();progressLayout(false);break;
        case RECURSE:dirtyQueue();break;
        case SCAN:startScan();break;
        case ADVANCED:showAdvanced();break;
        case MARK:{
            if(busy)break;
            std::vector<PopupItem> items;
            auto append=[&](UINT id,const wchar_t* text,wchar_t key){
                items.push_back({core::menuMnemonic(tr(text),key)+L"\tAlt+M, "+std::wstring(1,key),id});
            };
            append(5,L"Linhas selecionadas",L'L');
            append(6,L"Linhas selecionadas (Desmarcar)",L'D');
            append(1,L"Todos",L'T');append(2,L"Com erro",L'E');
            append(3,L"Inverter marcação",L'I');append(4,L"Nenhum",L'N');
            items.push_back({{},0,true});
            const wchar_t* states[]={L"Comprimido",L"Descomprimido",L"Teste OK",L"Consultado",L"Na fila",L"Não iniciado"};
            const wchar_t stateKeys[]={L'C',L'S',L'O',L'U',L'F',L'A'};
            for(int i=0;i<6;++i)append(10+i,states[i],stateKeys[i]);
            RECT r;GetWindowRect(controls[MARK],&r);UINT selected=showThemedPopup(items,r.left,r.bottom,TPM_LEFTALIGN|TPM_TOPALIGN);
            if(selected)for(int v=0;v<ListView_GetItemCount(controls[GRID]);++v){int model=modelIndex(v);if(model<0)continue;
                bool mark=selected>=10&&selected<16?i18n::canonical(rows[model].status)==states[selected-10]:core::markedByCommand(selected,ListView_GetCheckState(controls[GRID],v)!=FALSE,rows[model].failed,(ListView_GetItemState(controls[GRID],v,LVIS_SELECTED)&LVIS_SELECTED)!=0);ListView_SetCheckState(controls[GRID],v,mark);}
            break;
        }
        case REMOVEGRID:{
            if(busy)break;
            std::vector<bool> remove(rows.size(),false);
            for(int v=0;v<ListView_GetItemCount(controls[GRID]);++v){int model=modelIndex(v);if(model>=0&&ListView_GetCheckState(controls[GRID],v))remove[model]=true;}
            std::vector<Row> kept;for(size_t i=0;i<rows.size();++i)if(!remove[i])kept.push_back(std::move(rows[i]));
            rows=std::move(kept);currentRow=-1;fillGrid();
            for(int v=0;v<ListView_GetItemCount(controls[GRID]);++v)ListView_SetCheckState(controls[GRID],v,FALSE);
            setBusy(false);break;
        }
        case BACKUPMENU:{
            if(busy)break;updateBackupActions();if(!IsWindowEnabled(controls[BACKUPMENU]))break;
            std::vector<PopupItem> items;
            const wchar_t* labels[]={L"Restaurar backups",L"Apagar backups (mais recentes)",L"Apagar backups (TODOS)"};
            const wchar_t keys[]={L'R',L'A',L'T'};
            for(int i=0;i<3;++i)items.push_back({core::menuMnemonic(tr(labels[i]),keys[i])+L"\tAlt+B, "+std::wstring(1,keys[i]),static_cast<UINT>(i+1)});
            RECT r;GetWindowRect(controls[BACKUPMENU],&r);
            auto selected=showThemedPopup(items,r.left,r.bottom,0);
            if(selected>=1&&selected<=3)backupWork(static_cast<int>(selected));break;
        }
        case START:startWork();break;
        case ABORTNOW:
            if(!busy||!processingBatch||abortRequested)break;
            if(MessageBoxW(win,tr(L"Interromper o UPX agora e cancelar o restante do lote? O arquivo atual será restaurado a partir da cópia temporária, se estiver sendo alterado."),tr(L"Interromper agora"),MB_YESNO|MB_ICONQUESTION|MB_DEFBUTTON2)!=IDYES)break;
            if(!busy||!processingBatch)break;
            abortRequested=true;stopRequested=true;EnableWindow(controls[STOP],FALSE);
            set(STATUS,tr(L"Interrompendo o processo atual…"));break;
        case STOP:{
            if(!busy||(abortRequested&&processingBatch))break;
            HMENU menu=CreatePopupMenu();if(!menu)break;
            auto immediately=core::menuMnemonic(tr(L"Imediatamente"),L'I')+L"\tAlt+P, I";
            auto after=core::menuMnemonic(tr(L"Após arquivo atual"),L'A')+L"\tAlt+P, A";
            AppendMenuW(menu,MF_STRING|(processingBatch?0:MF_GRAYED),1,immediately.c_str());
            AppendMenuW(menu,MF_STRING|(stopRequested?MF_GRAYED:0),2,after.c_str());
            RECT r;GetWindowRect(controls[STOP],&r);
            auto selected=TrackPopupMenu(menu,TPM_RETURNCMD|TPM_NONOTIFY,r.left,r.bottom,0,win,nullptr);DestroyMenu(menu);
            if(selected&&busy)SendMessageW(h,WM_COMMAND,MAKEWPARAM(selected==1?ABORTNOW:STOPAFTER,BN_CLICKED),0);
            break;
        }
        case STOPAFTER:
            if(!busy)break;stopRequested=true;
            set(STATUS,tr(L"Parada solicitada. Aguardando o arquivo atual terminar…"));break;
        case EXPORT:exportResults();break;
        case IMPORTCSV:importCsv();break;
        case SAVEPROFILE:{
            if(busy)break;HMENU menu=CreatePopupMenu();if(!menu)break;
            const wchar_t* labels[]={L"Salvar perfil…",L"Carregar perfil…"};const wchar_t keys[]={L'S',L'C'};
            for(int i=0;i<2;++i){auto label=core::menuMnemonic(tr(labels[i]),keys[i])+L"\tAlt+F, "+std::wstring(1,keys[i]);AppendMenuW(menu,MF_STRING,i+1,label.c_str());}
            RECT r;GetWindowRect(controls[SAVEPROFILE],&r);
            auto selected=TrackPopupMenu(menu,TPM_RETURNCMD|TPM_NONOTIFY,r.left,r.bottom,0,win,nullptr);DestroyMenu(menu);
            if(selected==1||selected==2)profileDialog(selected==1);break;
        }
        case CLEARLOG:logText.clear();set(LOG,L"");break;
        case KEEPSETTINGS:saveSettings();break;
        case RESETSETTINGS:restoreSettings();break;
        case THEME:theme::dark=checked(THEME);theme::brushes();theme::apply(win);theme::apply(advanced);saveSettings();break;
        case CONTEXTMENU:{
            if(busy)break;
            bool installed=shellctx::isInstalled();
            std::vector<PopupItem> items;
            auto append=[&](UINT id,const wchar_t* text,wchar_t key,bool disabled){
                items.push_back({core::menuMnemonic(tr(text),key)+L"\tAlt+X, "+std::wstring(1,key),id,false,disabled});
            };
            append(1,L"Adicionar",L'A',installed);
            append(2,L"Remover",L'R',!installed);
            RECT r;GetWindowRect(controls[CONTEXTMENU],&r);
            UINT selected=showThemedPopup(items,r.left,r.bottom,TPM_LEFTALIGN|TPM_TOPALIGN);
            if(selected==1){
                if(!shellctx::install(selfPath))note(tr(L"Não foi possível registrar o menu de contexto."));
                saveSettings();
            }else if(selected==2){
                shellctx::uninstall();saveSettings();
            }
            break;
        }
        case HELP:{
            fs::path exe=txt(UPX);std::error_code ec;if(!exe.is_absolute()||!fs::is_regular_file(exe,ec)){note(tr(L"Selecione o upx.exe."));break;}
            setBusy(true);stopRequested=false;
            worker=std::thread([exe]{auto r=run(exe,{L"--no-env",L"--no-color",L"--help"});Event out;out.text=wide(r.output)+r.error+L"\r\n";post(std::move(out));Event done;done.kind=3;done.text=tr(L"Ajuda do UPX exibida no log.");post(std::move(done));});break;
        }
        case LANGUAGE:
            chooseLanguage();
            break;
        case ABOUT:note(tr(L"UPX GUI 1.0.40\r\nInterface nativa C++ / Windows x64\r\n\r\nCopyright © 2026 Caio Fonseca.\r\nTodos os direitos reservados.\r\n\r\nUPX é um projeto independente de Markus Oberhumer,\r\nLaszlo Molnar e John Reiser. Licenças na pasta UPX-licencas."),true);break;
        }return 0;
    }
    case EVENT:{
        std::unique_ptr<Event> e(reinterpret_cast<Event*>(l));
        if(e->kind==0){appendLog(e->text);return 0;}
        if(e->kind==1){
            if(worker.joinable())worker.join();rows=std::move(e->scanned);currentRow=-1;dirty=false;fillGrid();setBusy(false);hideLoading();
            set(STATUS,e->text+L" "+std::to_wstring(rows.size())+tr(L" arquivo(s). Marque os desejados e clique em Iniciar."));
            if(closing)PostMessageW(h,WM_CLOSE,0,0);return 0;
        }
        if(e->kind==2&&e->index>=0&&e->index<static_cast<int>(rows.size())) {
            currentRow=e->index;rows[e->index]=std::move(e->row);paintRow(e->index);ListView_EnsureVisible(controls[GRID],gridIndex(e->index),FALSE);
            set(CURRENT,rows[e->index].path.filename().wstring()+L" — "+rows[e->index].status+L" | "+rows[e->index].progress);
            setProgress(FILEPROGRESS,std::max(0.0,rows[e->index].progressValue)/100);
            updateProgress();
            if(e->total&&!processingBatch){setProgress(OVERALL,static_cast<double>(e->completed)/e->total);
                if(!stopRequested)set(STATUS,tr(L"Progresso geral: ")+std::to_wstring(e->completed)+L"/"+std::to_wstring(e->total)+L" ("+percent(100.0*e->completed/e->total)+L")");}
            return 0;
        }
        if(e->kind==3) {
            if(worker.joinable())worker.join();
            for(size_t i=0;i<rows.size();++i)if(rows[i].status==tr(L"Aguardando lote")){rows[i].status=tr(L"Não iniciado");paintRow(static_cast<int>(i));}
            bool batch=processingBatch;tracking::Snapshot snapshot;
            {std::lock_guard<std::mutex> lock(meterMutex);snapshot=meter.snapshot();}
            processingBatch=false;KillTimer(win,TIMER_PROGRESS);
            setBusy(false);set(STATUS,e->text);appendLog(e->text+L"\r\n"+e->totals);
            if(sortColumn>=0)sortGrid(sortColumn,false);
            if(batch){setProgress(OVERALL,e->completed==e->total&&!e->interrupted?1:snapshot.overall);note(e->text);}
            if(e->total&&!batch)setProgress(OVERALL,static_cast<double>(e->completed)/e->total);
            if(e->notify)note(e->text);
            if(closing)PostMessageW(h,WM_CLOSE,0,0);return 0;
        }return 0;
    }
    case WM_CLOSE:
        if(busy){closing=true;stopRequested=true;EnableWindow(controls[STOP],FALSE);set(STATUS,tr(L"A janela fechará quando o arquivo atual terminar."));return 0;}
        saveSettings();removeDropTargets();DestroyWindow(h);return 0;
    case WM_DESTROY:PostQuitMessage(0);return 0;
    }return DefWindowProcW(h,msg,w,l);
}
int WINAPI wWinMain(HINSTANCE inst,HINSTANCE,PWSTR,int show) {
    instance=inst;SetProcessDPIAware();
    auto launchReq=shellctx::parseCommandLine();
    HANDLE instanceMutex=CreateMutexW(nullptr,FALSE,L"Local\\UPX_GUI_Context_Bridge");

    if(launchReq.mode!=shellctx::Mode::None&&!launchReq.files.empty()){
        if(GetLastError()==ERROR_ALREADY_EXISTS){
            for(int attempt=0;attempt<40;++attempt){
                HWND existing=FindWindowW(L"UPXGUI",nullptr);
                if(existing){
                    std::wstring payload=std::to_wstring(static_cast<int>(launchReq.mode))+L"\n";
                    for(const auto& f:launchReq.files)payload+=f.wstring()+L"\n";
                    COPYDATASTRUCT cds{};
                    cds.dwData=COPYDATA_CONTEXT_FILES;
                    cds.cbData=static_cast<DWORD>((payload.size()+1)*sizeof(wchar_t));
                    cds.lpData=payload.data();
                    SendMessageW(existing,WM_COPYDATA,0,reinterpret_cast<LPARAM>(&cds));
                    if(instanceMutex)CloseHandle(instanceMutex);
                    return 0;
                }
                Sleep(25);
            }
        }
    }

    HDC dc=GetDC(nullptr);dpi=GetDeviceCaps(dc,LOGPIXELSX);ReleaseDC(nullptr,dc);
    font=CreateFontW(-MulDiv(9,dpi,72),0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH,L"Verdana");
    logFont=CreateFontW(-MulDiv(10,dpi,72),0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,FIXED_PITCH,L"Consolas");
    theme::font=font;theme::brushes();
    INITCOMMONCONTROLSEX ic{sizeof(ic),ICC_LISTVIEW_CLASSES|ICC_PROGRESS_CLASS|ICC_STANDARD_CLASSES};InitCommonControlsEx(&ic);
    OleInitialize(nullptr);loadGlobe();
    wchar_t module[32768];GetModuleFileNameW(nullptr,module,32768);selfPath=module;
    PWSTR appdata=nullptr;
    if(SUCCEEDED(SHGetKnownFolderPath(FOLDERID_LocalAppData,0,nullptr,&appdata))) {
        iniPath=fs::path(appdata)/L"CaioFonseca"/L"UPX_GUI";CoTaskMemFree(appdata);std::error_code ec;fs::create_directories(iniPath,ec);iniPath/=L"config.ini";
    }else iniPath=selfPath.parent_path()/L"config.ini";
    wchar_t language[16];GetPrivateProfileStringW(L"Geral",L"Idioma",L"pt-BR",language,16,iniPath.c_str());
    i18n::setLanguage(GetPrivateProfileIntW(L"Geral",L"ManterConfiguracoes",1,iniPath.c_str())!=0?i18n::fromCode(utf8(language)):0);
    SetThreadUILanguage(i18n::localeIds[i18n::active()]);
    WNDCLASSEXW wc{};wc.cbSize=sizeof(wc);wc.lpfnWndProc=windowProc;wc.hInstance=inst;
    wc.hIcon=LoadIconW(inst,MAKEINTRESOURCEW(101));wc.hIconSm=static_cast<HICON>(LoadImageW(inst,MAKEINTRESOURCEW(101),IMAGE_ICON,GetSystemMetrics(SM_CXSMICON),GetSystemMetrics(SM_CYSMICON),0));
    wc.hCursor=LoadCursorW(nullptr,IDC_ARROW);wc.hbrBackground=reinterpret_cast<HBRUSH>(COLOR_BTNFACE+1);wc.lpszClassName=L"UPXGUI";RegisterClassExW(&wc);
    wc.lpfnWndProc=loadingProc;wc.lpszClassName=L"UPXGUI_LOADING";RegisterClassExW(&wc);
    wc.lpfnWndProc=advancedProc;wc.lpszClassName=L"UPXGUI_ADV";RegisterClassExW(&wc);
    RECT work;SystemParametersInfoW(SPI_GETWORKAREA,0,&work,0);int width=scale(1120),height=std::min(scale(835),static_cast<int>(work.bottom-work.top));
    win=CreateWindowExW(WS_EX_CONTROLPARENT,L"UPXGUI",L"UPX GUI 1.0.40",WS_OVERLAPPEDWINDOW,
        std::max(work.left,work.left+(work.right-work.left-width)/2),work.top+(work.bottom-work.top-height)/2,width,height,nullptr,nullptr,inst,nullptr);
    if(!win){if(instanceMutex)CloseHandle(instanceMutex);releaseGlobe();OleUninitialize();DeleteObject(font);DeleteObject(logFont);return 1;}
    ShowWindow(win,show);UpdateWindow(win);

    if(launchReq.mode!=shellctx::Mode::None&&!launchReq.files.empty()){
        pendingContextMode=launchReq.mode;
        pendingContextFiles=std::move(launchReq.files);
        SetTimer(win,TIMER_CONTEXT_BATCH,250,nullptr);
    }

    MSG msg;
    while(GetMessageW(&msg,nullptr,0,0)>0) {
        // Log editing shortcuts take priority over application commands.
        if(msg.message==WM_KEYDOWN&&(msg.wParam==L'C'||msg.wParam==L'A')&&GetFocus()==controls[LOG]&&
           (GetKeyState(VK_CONTROL)&0x8000)&&!(GetKeyState(VK_MENU)&0x8000)){
            if(msg.wParam==L'A')SendMessageW(controls[LOG],EM_SETSEL,0,-1);
            else SendMessageW(controls[LOG],WM_COPY,0,0);
            continue;
        }
        // Fixed in all languages. Respect disabled targets, modal windows and key repeat.
        if((msg.message==WM_SYSKEYDOWN||msg.message==WM_KEYDOWN)&&
           IsWindowEnabled(win)&&GetAncestor(msg.hwnd,GA_ROOT)==win){
            bool alt=(GetKeyState(VK_MENU)&0x8000)!=0,ctrl=(GetKeyState(VK_CONTROL)&0x8000)!=0;
            bool handled=false;
            for(const auto& shortcut:shortcuts){
                if(msg.wParam!=static_cast<WPARAM>(shortcut.key))continue;
                if(shortcut.shift!=((GetKeyState(VK_SHIFT)&0x8000)!=0))continue;
                if(shortcut.unmodified?(ctrl||alt):(ctrl!=shortcut.control||alt==shortcut.control))continue;
                handled=true;
                if(!(msg.lParam&(1LL<<30))&&IsWindowEnabled(controls[shortcut.target])){
                    if(shortcut.action>=0){
                        SendMessageW(controls[ACTION],CB_SHOWDROPDOWN,FALSE,0);
                        select(controls[ACTION],shortcut.action);
                        SendMessageW(win,WM_COMMAND,MAKEWPARAM(ACTION,CBN_SELCHANGE),reinterpret_cast<LPARAM>(controls[ACTION]));
                    }else SendMessageW(controls[shortcut.target],BM_CLICK,0,0);
                }
                break;
            }
            if(handled)continue;
        }
        if(msg.message==WM_KEYDOWN&&msg.wParam==VK_ESCAPE){if(advanced)PostMessageW(advanced,WM_CLOSE,0,0);else {HWND focused=GetFocus();wchar_t cls[64]{};GetClassNameW(focused,cls,64);if(_wcsicmp(cls,L"ComboBox")==0)SendMessageW(focused,CB_SHOWDROPDOWN,FALSE,0);}continue;}
        HWND dialog=loading?loading:advanced?advanced:win;
        if(!IsDialogMessageW(dialog,&msg)){TranslateMessage(&msg);DispatchMessageW(&msg);}
    }
    if(worker.joinable())worker.join();
    if(instanceMutex)CloseHandle(instanceMutex);
    theme::release();DeleteObject(font);DeleteObject(logFont);releaseGlobe();OleUninitialize();return 0;
}
