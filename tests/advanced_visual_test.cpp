// Visual probe (not a pass/fail test): opens the Advanced window in dark
// theme, drops down the first combo, and keeps pumping messages for a few
// seconds so a screenshot can be taken under Wine/Xvfb. Link with
// -municode and console subsystem, like ui_controls_windows_tests.cpp.
#include "../src/main.cpp"
#include <cstdio>
LRESULT CALLBACK testHost(HWND h,UINT m,WPARAM w,LPARAM l){
    return windowProc(h,m,w,l);
}
int wmain(){
    instance=GetModuleHandleW(nullptr);dpi=96;
    font=static_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));logFont=font;theme::font=font;theme::brushes();
    INITCOMMONCONTROLSEX common{sizeof(common),ICC_LISTVIEW_CLASSES|ICC_STANDARD_CLASSES};InitCommonControlsEx(&common);
    wchar_t module[32768],temp[MAX_PATH];GetModuleFileNameW(nullptr,module,32768);selfPath=module;GetTempPathW(MAX_PATH,temp);
    iniPath=fs::path(temp)/(L"UPXGUI_visual_test_"+std::to_wstring(GetCurrentProcessId())+L".ini");
    WNDCLASSW wc{};wc.lpfnWndProc=testHost;wc.hInstance=instance;wc.lpszClassName=L"UPXGUI_VISUAL_TEST";RegisterClassW(&wc);
    WNDCLASSEXW adv{};adv.cbSize=sizeof(adv);adv.lpfnWndProc=advancedProc;adv.hInstance=instance;
    adv.hCursor=LoadCursorW(nullptr,IDC_ARROW);adv.hbrBackground=reinterpret_cast<HBRUSH>(COLOR_BTNFACE+1);adv.lpszClassName=L"UPXGUI_ADV";RegisterClassExW(&adv);
    win=CreateWindowW(wc.lpszClassName,L"UPX GUI visual test",WS_OVERLAPPEDWINDOW,0,0,1120,835,nullptr,nullptr,instance,nullptr);
    createUi();createRest();rememberLayout();layoutReady=true;ShowWindow(win,SW_SHOWNOACTIVATE);
    theme::dark=true;theme::brushes();check(controls[THEME],true);theme::apply(win);
    UpdateWindow(win);
    showAdvanced();
    EnableWindow(win,TRUE);
    RedrawWindow(advanced,nullptr,nullptr,RDW_INVALIDATE|RDW_ERASE|RDW_ALLCHILDREN|RDW_UPDATENOW);
    UpdateWindow(advanced);
    {
        FILE* log=fopen("/tmp/visual_test_rects.txt","w");
        RECT r;
        GetWindowRect(win,&r);fprintf(log,"main: %ld,%ld %ldx%ld\n",r.left,r.top,r.right-r.left,r.bottom-r.top);
        GetWindowRect(advanced,&r);fprintf(log,"advanced: %ld,%ld %ldx%ld visible=%d\n",r.left,r.top,r.right-r.left,r.bottom-r.top,IsWindowVisible(advanced));
        LRESULT dropped=SendMessageW(advControls[1],CB_SHOWDROPDOWN,FALSE,0);
        fprintf(log,"showdropdown=%ld droppedstate=%ld\n",dropped,SendMessageW(advControls[1],CB_GETDROPPEDSTATE,0,0));
        COMBOBOXINFO info{};info.cbSize=sizeof(info);
        if(GetComboBoxInfo(advControls[1],&info)){GetWindowRect(info.hwndList,&r);fprintf(log,"list: %ld,%ld %ldx%ld visible=%d\n",r.left,r.top,r.right-r.left,r.bottom-r.top,IsWindowVisible(info.hwndList));}
        fclose(log);
    }
    for(;;){MSG msg;while(PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)){TranslateMessage(&msg);DispatchMessageW(&msg);}Sleep(10);}
    return 0;
}
