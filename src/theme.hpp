#pragma once
#include <windows.h>
#include <commctrl.h>
#include <uxtheme.h>
#include <optional>
#include <string>
namespace theme {
inline bool dark=false;inline HFONT font=nullptr;inline HBRUSH background=nullptr,field=nullptr;
inline COLORREF bg(){return dark?RGB(30,32,36):GetSysColor(COLOR_BTNFACE);}
inline COLORREF surface(){return dark?RGB(39,42,47):GetSysColor(COLOR_WINDOW);}
inline COLORREF text(){return dark?RGB(235,237,240):GetSysColor(COLOR_WINDOWTEXT);}
inline COLORREF muted(){return dark?RGB(145,149,155):GetSysColor(COLOR_GRAYTEXT);}
inline int unit(HWND h,int n){HDC dc=GetDC(h);int v=MulDiv(n,GetDeviceCaps(dc,LOGPIXELSX),96);ReleaseDC(h,dc);return v;}
inline void brushes(){if(background)DeleteObject(background);if(field)DeleteObject(field);background=CreateSolidBrush(bg());field=CreateSolidBrush(surface());}
inline std::wstring title(HWND h){int n=GetWindowTextLengthW(h);std::wstring s(n+1,L'\0');GetWindowTextW(h,s.data(),n+1);s.resize(n);return s;}
inline void buttonPaint(HWND h,HDC dc){
 RECT r;GetClientRect(h,&r);FillRect(dc,&r,background);int saved=SaveDC(dc);SelectObject(dc,font);SetBkMode(dc,TRANSPARENT);
 DWORD type=static_cast<DWORD>(GetWindowLongPtrW(h,GWL_STYLE))&BS_TYPEMASK;LRESULT state=SendMessageW(h,BM_GETSTATE,0,0);
 bool enabled=IsWindowEnabled(h)!=FALSE;SetTextColor(dc,enabled?text():muted());RECT label=r;
 if(type==BS_AUTOCHECKBOX||type==BS_CHECKBOX){
  int side=unit(h,13);int top=r.top+(r.bottom-r.top-side)/2;RECT box{r.left+unit(h,1),top,r.left+unit(h,1)+side,top+side};
  FillRect(dc,&box,field);HBRUSH border=CreateSolidBrush(enabled?RGB(160,165,174):muted());FrameRect(dc,&box,border);DeleteObject(border);
  if(SendMessageW(h,BM_GETCHECK,0,0)==BST_CHECKED){HPEN pen=CreatePen(PS_SOLID,unit(h,2),enabled?RGB(95,180,255):muted());auto old=SelectObject(dc,pen);
   MoveToEx(dc,box.left+unit(h,3),box.top+unit(h,6),nullptr);LineTo(dc,box.left+unit(h,6),box.top+unit(h,9));LineTo(dc,box.right-unit(h,2),box.top+unit(h,3));SelectObject(dc,old);DeleteObject(pen);}
  label.left=box.right+unit(h,6);
 }else{
  POINT p;GetCursorPos(&p);ScreenToClient(h,&p);bool hover=PtInRect(&r,p)!=FALSE;
  HBRUSH fill=CreateSolidBrush((state&BST_PUSHED)?RGB(42,73,104):hover&&enabled?RGB(65,70,79):RGB(49,53,60));FillRect(dc,&r,fill);DeleteObject(fill);
  HBRUSH border=CreateSolidBrush((state&BST_FOCUS)?RGB(80,165,245):RGB(100,106,116));FrameRect(dc,&r,border);DeleteObject(border);
 }
 if(type==BS_SPLITBUTTON||type==BS_DEFSPLITBUTTON){
  int width=unit(h,20);label.right-=width;
  int x=r.right-width/2-unit(h,1),y=(r.top+r.bottom)/2;
  HBRUSH arrow=CreateSolidBrush(enabled?text():muted());auto oldBrush=SelectObject(dc,arrow);auto oldPen=SelectObject(dc,GetStockObject(NULL_PEN));
  POINT points[]={{x-unit(h,4),y-unit(h,2)},{x+unit(h,4),y-unit(h,2)},{x,y+unit(h,3)}};Polygon(dc,points,3);
  SelectObject(dc,oldPen);SelectObject(dc,oldBrush);DeleteObject(arrow);
 }
 auto caption=title(h);DrawTextW(dc,caption.c_str(),-1,&label,DT_VCENTER|DT_SINGLELINE|((type==BS_SPLITBUTTON||type==BS_DEFSPLITBUTTON)?DT_END_ELLIPSIS:0)|((type==BS_AUTOCHECKBOX||type==BS_CHECKBOX)?DT_LEFT:DT_CENTER));
 if((state&BST_FOCUS)&&!(SendMessageW(h,WM_QUERYUISTATE,0,0)&UISF_HIDEFOCUS)){
  RECT focus=label;
  if(type==BS_AUTOCHECKBOX||type==BS_CHECKBOX){
   RECT measured{0,0,0,0};DrawTextW(dc,caption.c_str(),-1,&measured,DT_CALCRECT|DT_SINGLELINE);
   int height=measured.bottom-measured.top;
   focus.top=label.top+(label.bottom-label.top-height)/2;focus.bottom=focus.top+height;
   focus.right=std::min(label.right,label.left+measured.right-measured.left);
   InflateRect(&focus,unit(h,1),unit(h,1));IntersectRect(&focus,&focus,&r);
  }else InflateRect(&focus,-3,-3);
  DrawFocusRect(dc,&focus);
 }RestoreDC(dc,saved);
}
inline LRESULT CALLBACK buttonProc(HWND h,UINT m,WPARAM w,LPARAM l,UINT_PTR,DWORD_PTR){
 if(dark&&(m==WM_PAINT||m==WM_PRINTCLIENT)){PAINTSTRUCT ps{};HDC dc=m==WM_PAINT?BeginPaint(h,&ps):reinterpret_cast<HDC>(w);buttonPaint(h,dc);if(m==WM_PAINT)EndPaint(h,&ps);return 0;}
 if(dark&&m==WM_ERASEBKGND)return 1;
 if(m==WM_MOUSEMOVE){TRACKMOUSEEVENT t{sizeof(t),TME_LEAVE,h,0};TrackMouseEvent(&t);InvalidateRect(h,nullptr,FALSE);}
 LRESULT result=DefSubclassProc(h,m,w,l);
 // Native WM_SETTEXT can paint directly, bypassing our dark WM_PAINT path.
 if(dark&&(m==WM_SETTEXT||m==WM_THEMECHANGED||m==WM_UPDATEUISTATE))
  RedrawWindow(h,nullptr,nullptr,RDW_INVALIDATE|RDW_ERASE|RDW_UPDATENOW);
 if(m==BM_SETCHECK||m==BM_SETSTATE||m==WM_ENABLE||m==WM_SETFOCUS||m==WM_KILLFOCUS||m==WM_MOUSELEAVE)InvalidateRect(h,nullptr,FALSE);
 return result;
}
inline LRESULT CALLBACK headerProc(HWND h,UINT m,WPARAM w,LPARAM l,UINT_PTR,DWORD_PTR){
 if(dark&&m==WM_ERASEBKGND)return 1;
 if(dark&&m==WM_PAINT){PAINTSTRUCT ps;HDC dc=BeginPaint(h,&ps);RECT area;GetClientRect(h,&area);FillRect(dc,&area,background);
  int saved=SaveDC(dc);SelectObject(dc,font);SetBkMode(dc,TRANSPARENT);SetTextColor(dc,text());
  HBRUSH border=CreateSolidBrush(RGB(74,78,85));
  for(int i=0;i<Header_GetItemCount(h);++i){RECT r;Header_GetItemRect(h,i,&r);FrameRect(dc,&r,border);wchar_t label[256]{};
   HDITEMW item{};item.mask=HDI_TEXT|HDI_FORMAT;item.pszText=label;item.cchTextMax=256;Header_GetItem(h,i,&item);
   r.left+=unit(h,6);r.right-=unit(h,6);if(item.fmt&(HDF_SORTUP|HDF_SORTDOWN)){RECT arrow=r;arrow.left=arrow.right-unit(h,12);DrawTextW(dc,item.fmt&HDF_SORTUP?L"▲":L"▼",1,&arrow,DT_CENTER|DT_VCENTER|DT_SINGLELINE);r.right-=unit(h,14);}
   DrawTextW(dc,label,-1,&r,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS|((item.fmt&HDF_RIGHT)?DT_RIGHT:DT_LEFT));
  }
  DeleteObject(border);RestoreDC(dc,saved);EndPaint(h,&ps);return 0;
 }
 return DefSubclassProc(h,m,w,l);
}
// The DarkMode_Explorer theme does not darken the drop-down button of an
// owner-drawn combo, so it stays white in the dark theme (main window and
// Advanced options alike). Paint the button ourselves, over the system's
// light button, after the default paint.
inline LRESULT CALLBACK comboProc(HWND h,UINT m,WPARAM w,LPARAM l,UINT_PTR,DWORD_PTR){
 if(!dark)return DefSubclassProc(h,m,w,l);
 if(m==WM_PAINT||m==WM_PRINTCLIENT){
  LRESULT r=DefSubclassProc(h,m,w,l);
  HDC dc=nullptr;PAINTSTRUCT ps{};
  if(m==WM_PAINT)dc=GetDC(h);else dc=reinterpret_cast<HDC>(w);
  if(dc){
   RECT client;GetClientRect(h,&client);
   RECT btn{client.right-unit(h,20),client.top,client.right,client.bottom};
   COMBOBOXINFO info{};info.cbSize=sizeof(info);
   if(GetComboBoxInfo(h,&info))btn=info.rcButton;
   IntersectRect(&btn,&btn,&client);
   bool open=SendMessageW(h,CB_GETDROPPEDSTATE,0,0)!=0;
   POINT p;GetCursorPos(&p);ScreenToClient(h,&p);
   bool hover=PtInRect(&btn,p)!=FALSE;
   bool enabled=IsWindowEnabled(h)!=FALSE;
   COLORREF fill=!enabled?surface():open?RGB(42,73,104):hover?RGB(65,70,79):RGB(49,53,60);
   HBRUSH b=CreateSolidBrush(fill);FillRect(dc,&btn,b);DeleteObject(b);
   int cx=(btn.left+btn.right)/2,cy=(btn.top+btn.bottom)/2;
   HBRUSH arrow=CreateSolidBrush(enabled?text():muted());
   auto oldBrush=SelectObject(dc,arrow);auto oldPen=SelectObject(dc,GetStockObject(NULL_PEN));
   POINT pts[]={{cx-unit(h,4),cy-unit(h,2)},{cx+unit(h,4),cy-unit(h,2)},{cx,cy+unit(h,3)}};
   Polygon(dc,pts,3);
   SelectObject(dc,oldPen);SelectObject(dc,oldBrush);DeleteObject(arrow);
   if(m==WM_PAINT)ReleaseDC(h,dc);
  }
  return r;
 }
 if(m==WM_MOUSEMOVE||m==WM_MOUSELEAVE||m==WM_SETFOCUS||m==WM_KILLFOCUS||m==WM_ENABLE){
  if(m==WM_MOUSEMOVE){TRACKMOUSEEVENT t{sizeof(t),TME_LEAVE,h,0};TrackMouseEvent(&t);}
  InvalidateRect(h,nullptr,FALSE);
 }
 return DefSubclassProc(h,m,w,l);
}
inline void titleBar(HWND h){
 HMODULE dll=LoadLibraryW(L"dwmapi.dll");if(!dll)return;
 using SetAttribute=HRESULT(WINAPI*)(HWND,DWORD,LPCVOID,DWORD);auto set=reinterpret_cast<SetAttribute>(GetProcAddress(dll,"DwmSetWindowAttribute"));
 if(set){BOOL enabled=dark;set(h,20,&enabled,sizeof(enabled));COLORREF caption=dark?bg():0xffffffff,textColor=dark?text():0xffffffff;
  set(h,35,&caption,sizeof(caption));set(h,36,&textColor,sizeof(textColor));}FreeLibrary(dll);
 // Attributes set after the window is already visible do not always repaint
 // the caption on their own; force DWM to re-evaluate the non-client area.
 if(IsWindowVisible(h))SetWindowPos(h,nullptr,0,0,0,0,SWP_FRAMECHANGED|SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE);
}
inline BOOL CALLBACK child(HWND h,LPARAM){
 wchar_t cls[64];GetClassNameW(h,cls,64);SetWindowTheme(h,dark?L"DarkMode_Explorer":L"Explorer",nullptr);
 if(_wcsicmp(cls,L"Button")==0&&(GetWindowLongPtrW(h,GWL_STYLE)&BS_TYPEMASK)!=BS_OWNERDRAW)SetWindowSubclass(h,buttonProc,0x5448,0);
 if(_wcsicmp(cls,WC_HEADERW)==0)SetWindowSubclass(h,headerProc,0x5449,0);
 // A ListView mantém DarkMode_Explorer no tema escuro: sem tema, a barra de
 // rolagem da grid fica clara (estilo clássico). As cores das linhas vêm do
 // NM_CUSTOMDRAW e o cabeçalho do headerProc; o fundo/texto, do SetBkColor.
 if(_wcsicmp(cls,WC_LISTVIEWW)==0){ListView_SetBkColor(h,surface());ListView_SetTextBkColor(h,surface());ListView_SetTextColor(h,text());}
 if(_wcsicmp(cls,L"ComboBox")==0){SetWindowSubclass(h,comboProc,0x544A,0);COMBOBOXINFO info{};info.cbSize=sizeof(info);if(GetComboBoxInfo(h,&info)&&info.hwndList)SetWindowTheme(info.hwndList,dark?L"DarkMode_Explorer":L"Explorer",nullptr);}
 InvalidateRect(h,nullptr,TRUE);return TRUE;
}
inline void apply(HWND parent){if(!parent)return;titleBar(parent);EnumChildWindows(parent,child,0);RedrawWindow(parent,nullptr,nullptr,RDW_INVALIDATE|RDW_ERASE|RDW_ALLCHILDREN);}
inline std::optional<LRESULT> message(HWND h,UINT m,WPARAM w,LPARAM l){
 if(m==WM_ERASEBKGND){RECT r;GetClientRect(h,&r);FillRect(reinterpret_cast<HDC>(w),&r,background);return 1;}
 if(m==WM_CTLCOLORSTATIC||m==WM_CTLCOLOREDIT||m==WM_CTLCOLORLISTBOX||m==WM_CTLCOLORBTN){
  HWND control=reinterpret_cast<HWND>(l);HDC dc=reinterpret_cast<HDC>(w);wchar_t cls[64];GetClassNameW(control,cls,64);
  bool isField=_wcsicmp(cls,L"Edit")==0||m==WM_CTLCOLORLISTBOX||_wcsicmp(cls,L"ComboBox")==0;
  SetTextColor(dc,IsWindowEnabled(control)?text():muted());SetBkColor(dc,isField?surface():bg());return reinterpret_cast<LRESULT>(isField?field:background);
 }
 if(m==WM_MEASUREITEM){auto item=reinterpret_cast<MEASUREITEMSTRUCT*>(l);if(item->CtlType==ODT_COMBOBOX){item->itemHeight=unit(h,18);return TRUE;}}
 if(m==WM_DRAWITEM){auto item=reinterpret_cast<DRAWITEMSTRUCT*>(l);if(item->CtlType==ODT_COMBOBOX){
  HDC dc=item->hDC;int saved=SaveDC(dc);
  // The closed (edit) portion of a combo is drawn with ODS_SELECTED while it
  // has focus, which used to fill the whole closed combo with the blue
  // selection bar. Keep the blue bar only for the items inside the open
  // dropdown; the closed combo keeps the theme surface and shows focus with
  // a focus rectangle instead.
  bool edit=(item->itemState&ODS_COMBOBOXEDIT)!=0;
  bool selected=!edit&&(item->itemState&ODS_SELECTED)!=0;
  COLORREF color=selected?RGB(0,105,200):surface();HBRUSH b=CreateSolidBrush(color);FillRect(dc,&item->rcItem,b);DeleteObject(b);
  SetBkMode(dc,TRANSPARENT);SetTextColor(dc,item->itemState&ODS_DISABLED?muted():selected?RGB(255,255,255):text());SelectObject(dc,font);
  std::wstring label;if(item->itemID!=static_cast<UINT>(-1)){int n=static_cast<int>(SendMessageW(item->hwndItem,CB_GETLBTEXTLEN,item->itemID,0));if(n>=0){label.resize(n+1);SendMessageW(item->hwndItem,CB_GETLBTEXT,item->itemID,reinterpret_cast<LPARAM>(label.data()));label.resize(n);}}
  RECT r=item->rcItem;r.left+=unit(h,4);DrawTextW(dc,label.c_str(),-1,&r,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
  if(edit&&(item->itemState&ODS_FOCUS)){RECT f=item->rcItem;InflateRect(&f,-unit(h,2),-unit(h,2));DrawFocusRect(dc,&f);}
  RestoreDC(dc,saved);return TRUE;
 }}
 return std::nullopt;
}
inline void release(){if(background)DeleteObject(background);if(field)DeleteObject(field);background=field=nullptr;}
}
