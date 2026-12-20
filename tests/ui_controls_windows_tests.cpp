// Windows-only integration test; link the same libraries as main.cpp,
// with -municode and console subsystem. It briefly displays a test window.
#include "../src/main.cpp"
#include <cassert>
LRESULT CALLBACK testHost(HWND h,UINT m,WPARAM w,LPARAM l){
    if(m==WM_NOTIFY||m==WM_DRAWITEM||m==WM_MEASUREITEM||m==WM_COMMAND)return windowProc(h,m,w,l);
    return DefWindowProcW(h,m,w,l);
}
int wmain(){
    instance=GetModuleHandleW(nullptr);dpi=96;
    font=static_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));logFont=font;theme::font=font;theme::brushes();
    INITCOMMONCONTROLSEX common{sizeof(common),ICC_LISTVIEW_CLASSES|ICC_STANDARD_CLASSES};InitCommonControlsEx(&common);
    wchar_t module[32768],temp[MAX_PATH];GetModuleFileNameW(nullptr,module,32768);selfPath=module;GetTempPathW(MAX_PATH,temp);
    iniPath=fs::path(temp)/(L"UPXGUI_ui_test_"+std::to_wstring(GetCurrentProcessId())+L".ini");
    WNDCLASSW wc{};wc.lpfnWndProc=testHost;wc.hInstance=instance;wc.lpszClassName=L"UPXGUI_UI_TEST";RegisterClassW(&wc);
    win=CreateWindowW(wc.lpszClassName,L"UPX GUI UI tests",WS_OVERLAPPEDWINDOW,0,0,1120,835,nullptr,nullptr,instance,nullptr);
    createUi();createRest();rememberLayout();layoutReady=true;ShowWindow(win,SW_SHOWNOACTIVATE);
    for(int id:{STOP,MARK,SAVEPROFILE,BACKUPMENU,CONTEXTMENU})assert((GetWindowLongPtrW(controls[id],GWL_STYLE)&BS_TYPEMASK)==BS_SPLITBUTTON);
    assert(!controls.count(ABORTNOW));
    { // Tema escuro ao lado de Adicionar diretório (mesma linha, à direita dele)
        RECT fr,tr;GetWindowRect(controls[FOLDER],&fr);GetWindowRect(controls[THEME],&tr);
        assert(tr.top==fr.top&&tr.left>fr.right);
    }
    { // Layout do novo mockup (1.0.39): rótulos/combos e linha de botões, em coords do cliente
        auto clientRect=[&](int id){RECT r;GetWindowRect(controls[id],&r);MapWindowPoints(nullptr,win,reinterpret_cast<POINT*>(&r),2);return r;};
        RECT lv=clientRect(LEVEL),al=clientRect(ALGORITHM),fi=clientRect(FILTER);
        assert(lv.left==16&&lv.right-lv.left==188);
        assert(al.left==221&&al.right-al.left==169);
        assert(fi.left==406&&fi.right-fi.left==190);
        RECT ad=clientRect(ADVANCED),bk=clientRect(BACKUP),bm=clientRect(BACKUPMENU),cm=clientRect(CONTEXTMENU);
        assert(ad.left==16&&ad.right-ad.left==188);
        assert(bk.left==221&&bk.right-bk.left==150);
        assert(bm.left==406&&bm.right-bm.left==190);
        assert(cm.left==611&&cm.right-cm.left==137);
        wchar_t backupText[64]{};GetWindowTextW(controls[BACKUP],backupText,64);
        assert(std::wstring(backupText)==L"Realizar backup");
        wchar_t contextText[64]{};GetWindowTextW(controls[CONTEXTMENU],contextText,64);
        assert(std::wstring(contextText)==L"Menu contexto");
        // layout() explícito preserva as mesmas posições/larguras
        layout(1120,835);
        assert(clientRect(ADVANCED).left==16&&clientRect(ADVANCED).right-clientRect(ADVANCED).left==188);
        assert(clientRect(BACKUP).left==221&&clientRect(BACKUPMENU).left==406&&clientRect(CONTEXTMENU).left==611);
    }
    { // Grid no tema escuro: mantém DarkMode_Explorer (barra de rolagem escura)
      // e as cores da grade (fundo/texto) continuam as do tema.
        POINT saved;GetCursorPos(&saved);SetCursorPos(10,10);
        theme::dark=true;theme::brushes();theme::apply(win);
        assert(ListView_GetBkColor(controls[GRID])==theme::surface());
        assert(ListView_GetTextColor(controls[GRID])==theme::text());
        SetCursorPos(saved.x,saved.y);
    }
    { // Botão de seta do combo escuro no tema escuro (comboProc), via WM_PRINTCLIENT
        POINT saved;GetCursorPos(&saved);SetCursorPos(10,10);
        theme::dark=true;theme::brushes();theme::apply(win);
        BITMAPINFO bi{};bi.bmiHeader.biSize=sizeof(bi.bmiHeader);bi.bmiHeader.biWidth=200;bi.bmiHeader.biHeight=-30;
        bi.bmiHeader.biPlanes=1;bi.bmiHeader.biBitCount=32;bi.bmiHeader.biCompression=BI_RGB;
        void* bits=nullptr;HDC mem=CreateCompatibleDC(nullptr);HBITMAP bmp=CreateDIBSection(mem,&bi,DIB_RGB_COLORS,&bits,nullptr,0);
        HGDIOBJ oldBmp=SelectObject(mem,bmp);
        HBRUSH sentinel=CreateSolidBrush(RGB(255,0,255));RECT full{0,0,200,30};FillRect(mem,&full,sentinel);DeleteObject(sentinel);
        SendMessageW(controls[LEVEL],WM_PRINTCLIENT,reinterpret_cast<WPARAM>(mem),PRF_CLIENT|PRF_ERASEBKGND);
        COLORREF btn=GetPixel(mem,178,13);
        assert(btn==RGB(49,53,60));
        SelectObject(mem,oldBmp);DeleteObject(bmp);DeleteDC(mem);
        SetCursorPos(saved.x,saved.y);
    }
    { // Menus temáticos (Marcar/Backups/Menu contexto/Perfis/Parar execução):
      // medir + desenhar itens fabricados, nos dois temas, sem abrir um popup.
        std::vector<PopupItem> items;
        items.push_back({L"Adicionar\tAlt+X, A",1,false,false});
        items.push_back({{},0,true,false});
        items.push_back({L"Remover\tAlt+X, R",2,false,false});
        items.push_back({L"Salvar perfil…\tAlt+F, S",1,false,false});
        items.push_back({L"Carregar perfil…\tAlt+F, C",2,false,false});
        items.push_back({L"Imediatamente\tAlt+P, I",1,false,true});
        activePopupItems=&items;
        MEASUREITEMSTRUCT ms{};ms.CtlType=ODT_MENU;ms.itemID=1;ms.itemData=0;
        assert(SendMessageW(win,WM_MEASUREITEM,0,reinterpret_cast<LPARAM>(&ms))==TRUE&&ms.itemHeight>0&&ms.itemWidth>0);
        MEASUREITEMSTRUCT sep{};sep.CtlType=ODT_MENU;sep.itemID=0;sep.itemData=1;
        assert(SendMessageW(win,WM_MEASUREITEM,0,reinterpret_cast<LPARAM>(&sep))==TRUE&&sep.itemHeight>0);
        for(ULONG_PTR data:{3,4,5}){
            MEASUREITEMSTRUCT extra{};extra.CtlType=ODT_MENU;extra.itemID=1;extra.itemData=data;
            assert(SendMessageW(win,WM_MEASUREITEM,0,reinterpret_cast<LPARAM>(&extra))==TRUE&&extra.itemHeight>0&&extra.itemWidth>0);
        }
        BITMAPINFO bi{};bi.bmiHeader.biSize=sizeof(bi.bmiHeader);bi.bmiHeader.biWidth=400;bi.bmiHeader.biHeight=-30;
        bi.bmiHeader.biPlanes=1;bi.bmiHeader.biBitCount=32;bi.bmiHeader.biCompression=BI_RGB;
        void* bits=nullptr;HDC mem=CreateCompatibleDC(nullptr);HBITMAP bmp=CreateDIBSection(mem,&bi,DIB_RGB_COLORS,&bits,nullptr,0);
        HGDIOBJ oldBmp=SelectObject(mem,bmp);
        auto drawMenuItem=[&](UINT state,ULONG_PTR data=0)->COLORREF{
            DRAWITEMSTRUCT d{};d.CtlType=ODT_MENU;d.CtlID=1;d.itemID=1;d.itemAction=ODA_DRAWENTIRE;
            d.itemState=state;d.hwndItem=nullptr;d.hDC=mem;d.rcItem={0,0,400,30};d.itemData=data;
            assert(SendMessageW(win,WM_DRAWITEM,1,reinterpret_cast<LPARAM>(&d))==TRUE);
            return GetPixel(mem,200,15);
        };
        for(bool dark:{false,true}){
            theme::dark=dark;theme::brushes();theme::apply(win);
            COLORREF sel=drawMenuItem(ODS_SELECTED),plain=drawMenuItem(0);
            if(dark){assert(sel==RGB(0,105,200));assert(plain==theme::surface());}
            else{assert(sel==GetSysColor(COLOR_HIGHLIGHT));assert(plain==GetSysColor(COLOR_MENU));}
        }
        theme::dark=true;theme::brushes();theme::apply(win);
        assert(drawMenuItem(ODS_GRAYED,5)==theme::surface());
        SelectObject(mem,oldBmp);DeleteObject(bmp);DeleteDC(mem);
        activePopupItems=nullptr;
    }
    assert(!(ListView_GetExtendedListViewStyle(controls[GRID])&(LVS_EX_TRACKSELECT|LVS_EX_ONECLICKACTIVATE|LVS_EX_TWOCLICKACTIVATE)));
    Row first;first.path=L"C:\\test\\one.exe";Row second;second.path=L"C:\\test\\two.exe";rows={first};fillGrid();
    assert(singleFileProgress&&!(GetWindowLongPtrW(controls[FILEPROGRESS],GWL_STYLE)&WS_VISIBLE));
    setProgress(FILEPROGRESS,.5);assert(!(GetWindowLongPtrW(controls[FILEPROGRESS],GWL_STYLE)&WS_VISIBLE));
    rows.push_back(second);fillGrid();assert(!singleFileProgress&&(GetWindowLongPtrW(controls[FILEPROGRESS],GWL_STYLE)&WS_VISIBLE));
    ListView_SetCheckState(controls[GRID],1,FALSE);syncProgressLayout();assert(singleFileProgress);
    processingBatch=true;setBusy(true);progressLayout(true);syncProgressLayout();assert(singleFileProgress);
    stopRequested=false;SendMessageW(win,WM_COMMAND,MAKEWPARAM(STOPAFTER,BN_CLICKED),0);
    assert(stopRequested&&IsWindowEnabled(controls[STOP])); // immediate escalation remains available
    processingBatch=false;setBusy(false);
    ListView_SetItemState(controls[GRID],0,LVIS_SELECTED,LVIS_SELECTED);ListView_SetItemState(controls[GRID],1,0,LVIS_SELECTED);
    POINT saved;GetCursorPos(&saved);RECT r;ListView_GetItemRect(controls[GRID],1,&r,LVIR_BOUNDS);
    POINT hover{r.left+40,(r.top+r.bottom)/2};ClientToScreen(controls[GRID],&hover);SetCursorPos(hover.x,hover.y);
    SendMessageW(controls[GRID],WM_MOUSEHOVER,0,0);SetCursorPos(saved.x,saved.y);
    assert(ListView_GetItemState(controls[GRID],0,LVIS_SELECTED)&&!ListView_GetItemState(controls[GRID],1,LVIS_SELECTED));
    assert(!ListView_GetCheckState(controls[GRID],1));
    for(bool dark:{false,true}){theme::dark=dark;theme::brushes();theme::apply(win);assert(!(GetWindowLongPtrW(controls[FILEPROGRESS],GWL_STYLE)&WS_VISIBLE));}
    DestroyWindow(win);theme::release();return 0;
}
