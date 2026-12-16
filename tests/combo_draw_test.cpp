// Verifies the owner-drawn combo item colors produced by theme::message
// (shared by the main window and the Advanced window) by drawing fabricated
// DRAWITEMSTRUCTs into a memory DIB and reading the pixels back. No on-screen
// painting is involved, so it runs under Wine even though owned windows do
// not paint on screen there.
#include "../src/main.cpp"
#include <cstdio>
static COLORREF sampleAt(HDC dc,int x,int y){return GetPixel(dc,x,y);}
int wmain(){
    instance=GetModuleHandleW(nullptr);dpi=96;
    font=static_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));logFont=font;theme::font=font;
    theme::dark=true;theme::brushes();
    INITCOMMONCONTROLSEX common{sizeof(common),ICC_LISTVIEW_CLASSES|ICC_STANDARD_CLASSES};InitCommonControlsEx(&common);
    wchar_t module[32768],temp[MAX_PATH];GetModuleFileNameW(nullptr,module,32768);selfPath=module;GetTempPathW(MAX_PATH,temp);
    iniPath=fs::path(temp)/(L"UPXGUI_draw_test_"+std::to_wstring(GetCurrentProcessId())+L".ini");
    WNDCLASSW wc{};wc.lpfnWndProc=windowProc;wc.hInstance=instance;wc.lpszClassName=L"UPXGUI_DRAW_TEST";RegisterClassW(&wc);
    WNDCLASSEXW adv{};adv.cbSize=sizeof(adv);adv.lpfnWndProc=advancedProc;adv.hInstance=instance;
    adv.hCursor=LoadCursorW(nullptr,IDC_ARROW);adv.hbrBackground=reinterpret_cast<HBRUSH>(COLOR_BTNFACE+1);adv.lpszClassName=L"UPXGUI_ADV";RegisterClassExW(&adv);
    win=CreateWindowW(wc.lpszClassName,L"UPX GUI draw test",WS_OVERLAPPEDWINDOW,0,0,1120,835,nullptr,nullptr,instance,nullptr);
    createUi();createRest();rememberLayout();layoutReady=true;
    // createRest() runs loadSettings(), which resets theme::dark from the
    // (absent) ini file, so force dark mode AFTER it.
    theme::dark=true;theme::brushes();check(controls[THEME],true);
    theme::apply(win);
    showAdvanced();
    // DIB 460x24 to receive one drawn item
    BITMAPINFO bi{};bi.bmiHeader.biSize=sizeof(bi.bmiHeader);bi.bmiHeader.biWidth=460;bi.bmiHeader.biHeight=-24;
    bi.bmiHeader.biPlanes=1;bi.bmiHeader.biBitCount=32;bi.bmiHeader.biCompression=BI_RGB;
    void* bits=nullptr;HDC mem=CreateCompatibleDC(nullptr);HBITMAP bmp=CreateDIBSection(mem,&bi,DIB_RGB_COLORS,&bits,nullptr,0);
    HGDIOBJ old=SelectObject(mem,bmp);
    auto drawOne=[&](HWND target,HWND combo,UINT state)->COLORREF{
        DRAWITEMSTRUCT d{};d.CtlType=ODT_COMBOBOX;d.CtlID=1;d.itemID=0;d.itemAction=ODA_DRAWENTIRE;
        d.itemState=state;d.hwndItem=combo;d.hDC=mem;d.rcItem={0,0,460,24};d.itemData=0;
        LRESULT r=SendMessageW(target,WM_DRAWITEM,1,reinterpret_cast<LPARAM>(&d));
        COLORREF c=sampleAt(mem,230,12);
        printf("target=%p state=0x%x -> handled=%ld pixel=(%d,%d,%d)\n",(void*)target,state,(long)r,GetRValue(c),GetGValue(c),GetBValue(c));
        return c;
    };
    HWND mainCombo=controls[LEVEL];
    HWND advCombo=advControls[1];
    printf("main combo=%p adv combo=%p\n",(void*)mainCombo,(void*)advCombo);
    COLORREF mSel=drawOne(win,mainCombo,ODS_SELECTED);
    COLORREF mPlain=drawOne(win,mainCombo,0);
    COLORREF aSel=drawOne(advanced,advCombo,ODS_SELECTED);
    COLORREF aPlain=drawOne(advanced,advCombo,0);
    COLORREF aFocus=drawOne(advanced,advCombo,ODS_SELECTED|ODS_FOCUS);
    COLORREF aDisabled=drawOne(advanced,advCombo,ODS_DISABLED);
    // Closed (edit) portion of a combo: focused or not, it must keep the
    // theme surface, never the blue selection bar.
    COLORREF aEditFocus=drawOne(advanced,advCombo,ODS_COMBOBOXEDIT|ODS_SELECTED|ODS_FOCUS);
    COLORREF aEditPlain=drawOne(advanced,advCombo,ODS_COMBOBOXEDIT);
    printf("expected selected RGB(0,105,200), unselected RGB(39,42,47)\n");
    bool ok = mSel==RGB(0,105,200)&&mPlain==RGB(39,42,47)&&aSel==RGB(0,105,200)&&aPlain==RGB(39,42,47)&&aFocus==RGB(0,105,200)
        &&aEditFocus==RGB(39,42,47)&&aEditPlain==RGB(39,42,47);
    printf(ok?"DRAW_OK\n":"DRAW_MISMATCH\n");
    SelectObject(mem,old);DeleteObject(bmp);DeleteDC(mem);
    theme::release();
    return ok?0:1;
}
