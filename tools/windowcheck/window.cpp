// Standalone x86 D3D9 probe. Does not start the game or change graphics settings.
#define NOMINMAX
#define UNICODE
#define _UNICODE
#include <windows.h>
#include <d3d9.h>
#include <initguid.h>
#include <d3d9on12.h>
#include <bcrypt.h>
#include <wrl/client.h>
#include <cstdio>
#include <cstdlib>
#include <cstdarg>
#include <cstring>
#include <string>
using Microsoft::WRL::ComPtr;
static_assert(sizeof(void*)==4,"Build x86");
static FILE* out;
static int failures=0;
static std::string version="not loaded",first="";

void logmsg(const char *fmt,...){
    va_list p; va_start(p,fmt); vfprintf(out,fmt,p); va_end(p);
    fputc('\n',out); fflush(out);
}
const char* result(HRESULT hr){
    switch(hr){
        case D3D_OK:return "OK";
        case D3DERR_INVALIDCALL:return "INVALIDCALL";
        case D3DERR_DEVICELOST:return "DEVICELOST";
        case D3DERR_DEVICENOTRESET:return "DEVICENOTRESET";
        case D3DERR_NOTFOUND:return "NOTFOUND";
        case D3DERR_NOTAVAILABLE:return "NOTAVAILABLE";
        case D3DERR_OUTOFVIDEOMEMORY:return "OUTOFVIDEOMEMORY";
        case D3DERR_DRIVERINTERNALERROR:return "DRIVERINTERNALERROR";
        case E_OUTOFMEMORY:return "E_OUTOFMEMORY";
        default:return FAILED(hr)?"FAIL":"success status";
    }
}
bool check(const char* op,HRESULT hr){
    logmsg("%s = 0x%08lX %s",op,(unsigned long)hr,result(hr));
    if(FAILED(hr)){
        if(!failures++)first=std::string(op)+" "+result(hr);
        return false;
    }
    return true;
}
std::string hashFile(const wchar_t* path){
    HANDLE f=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
        nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
    if(f==INVALID_HANDLE_VALUE)return "unreadable";
    BCRYPT_ALG_HANDLE a=nullptr; BCRYPT_HASH_HANDLE h=nullptr;
    std::string answer="hash unavailable";
    if(BCryptOpenAlgorithmProvider(&a,BCRYPT_SHA256_ALGORITHM,nullptr,0)>=0 &&
       BCryptCreateHash(a,&h,nullptr,0,nullptr,0,0)>=0){
        BYTE buf[32768],digest[32]; DWORD n=0;
        while(ReadFile(f,buf,sizeof(buf),&n,nullptr)){
            if(!n){
                if(BCryptFinishHash(h,digest,32,0)>=0){
                    char text[65]={};
                    for(int i=0;i<32;++i) sprintf_s(text+2*i,65-2*i,"%02x",digest[i]);
                    answer=text;
                }
                break;
            }
            if(BCryptHashData(h,buf,n,0)<0)break;
        }
    }
    if(h)BCryptDestroyHash(h);
    if(a)BCryptCloseAlgorithmProvider(a,0);
    CloseHandle(f);
    return answer;
}
const char* identify(const std::string& s){
    if(s=="ad1e71c9ebd67e9e66551cb23af69ea3a9cabde906f77da65e199f775aa14efa")return "39v5 stock";
    if(s=="1a5442a5531c473454e7ad1c5f00c255d06b294c1bc29e20ee573e43ee93377a")return "39v5 R1";
    if(s=="ec256600b0654c20d62a306a7274502c547b58b43d6c328966b5d782c4b98e4a")return "39v5 R2";
    if(s=="45aaa015d1993748914f5abd8284ef09e3b5180adce523f80f520909467cdcc2")return "39v5 build 40";
    return "unknown";
}
void modules(){
    for(const wchar_t* name:{L"d3d9.dll",L"d3d9on12.dll",L"d3d12.dll",L"D3D12Core.dll",L"amdgpu_wddm_d3d1232.dll",L"amdgpu_wddm_vkd3d32.dll",L"amdgpu_wddm_radv_d3d1232.dll"}){
        HMODULE m=GetModuleHandleW(name); if(!m)continue;
        wchar_t path[4096]={}; DWORD n=GetModuleFileNameW(m,path,4096);
        auto hash=n && n<4096?hashFile(path):"unknown";
        logmsg("%ls (loaded module, file SHA256) %s",name,hash.c_str());
        if(!_wcsicmp(name,L"amdgpu_wddm_d3d1232.dll"))version=identify(hash);
    }
    logmsg("NAGI %s",version.c_str());
}
static constexpr DWORD blue=D3DCOLOR_XRGB(14,72,208),green=D3DCOLOR_XRGB(22,191,116);
struct Case{D3DFORMAT fmt;UINT height;};
const Case cases[]={{D3DFMT_X8R8G8B8,785},{D3DFMT_A8R8G8B8,785},
                    {D3DFMT_X8R8G8B8,783},{D3DFMT_A8R8G8B8,783}};
bool colors(DWORD a,DWORD b){return ((a^green)&0xffffff)==0 && ((b^blue)&0xffffff)==0;}
bool readback(IDirect3DDevice9* d,const Case& c){
    ComPtr<IDirect3DSurface9> bb,rt,sys;
    if(!check("GetBackBuffer",d->GetBackBuffer(0,0,D3DBACKBUFFER_TYPE_MONO,bb.GetAddressOf())) ||
       !check("GetRenderTarget(0)",d->GetRenderTarget(0,rt.GetAddressOf())))return false;
    D3DSURFACE_DESC desc{};
    if(!check("GetDesc",bb->GetDesc(&desc)))return false;
    logmsg("Actual D3D9 buffer %ux%u fmt=%u, RT same pointer=%d",desc.Width,desc.Height,desc.Format,bb.Get()==rt.Get());
    if(desc.Width!=1280 || desc.Height!=c.height || desc.Format!=c.fmt)return check("unexpected desc",E_FAIL);
    if(!check("CreateOffscreenPlainSurface",d->CreateOffscreenPlainSurface(1280,c.height,c.fmt,D3DPOOL_SYSTEMMEM,sys.GetAddressOf(),nullptr)) ||
       !check("GetRenderTargetData",d->GetRenderTargetData(bb.Get(),sys.Get())))return false;
    D3DLOCKED_RECT r{};
    if(!check("LockRect",sys->LockRect(&r,nullptr,D3DLOCK_READONLY)))return false;
    bool match=false;
    if(r.pBits && r.Pitch>=5120){
        auto row=(const DWORD*)((const BYTE*)r.pBits+r.Pitch*(c.height/2));
        match=colors(row[160],row[1120]);
        logmsg("Private backbuffer RGB %06lX %06lX expected %06lX %06lX. RGB=%s",
            row[160]&0xffffff,row[1120]&0xffffff,green&0xffffff,blue&0xffffff,match?"MATCH":"MISMATCH");
    }
    return check("UnlockRect",sys->UnlockRect()) && check("RGB comparison",match?S_OK:E_FAIL);
}
bool pump(HWND w,DWORD ms){
    ULONGLONG end=GetTickCount64()+ms;
    while(IsWindow(w) && GetTickCount64()<end){
        MSG m;while(PeekMessageW(&m,nullptr,0,0,PM_REMOVE)){TranslateMessage(&m);DispatchMessageW(&m);}
        Sleep(2);
    }
    return IsWindow(w)!=FALSE;
}
bool draw(IDirect3DDevice9* d,const Case& c,int frame){
    LONG mid=420+frame*6;
    D3DRECT area={0,0,mid,(LONG)c.height};
    HRESULT hr=d->Clear(0,nullptr,D3DCLEAR_TARGET,blue,1,0);
    if(hr!=S_OK)return check("Clear blue",hr);
    hr=d->Clear(1,&area,D3DCLEAR_TARGET,green,1,0);
    return hr==S_OK || check("Clear green",hr);
}
struct Result{int frames=0;bool pixels=false;bool on12=false;int visual=0;};
bool run(HWND w,const Case& c,Result& r){
    ComPtr<IDirect3D9> api;
    api.Attach(Direct3DCreate9(D3D_SDK_VERSION));
    if(!api){check("Direct3DCreate9",E_FAIL);return true;}
    D3DADAPTER_IDENTIFIER9 id{};
    if(SUCCEEDED(api->GetAdapterIdentifier(0,0,&id)))logmsg("vendor=%04lX device=%04lX",id.VendorId,id.DeviceId);
    D3DPRESENT_PARAMETERS pp={};
    pp.Windowed=TRUE;pp.hDeviceWindow=w;pp.BackBufferCount=1;pp.SwapEffect=D3DSWAPEFFECT_DISCARD;
    pp.BackBufferFormat=c.fmt;pp.BackBufferWidth=1280;pp.BackBufferHeight=c.height;
    pp.PresentationInterval=D3DPRESENT_INTERVAL_IMMEDIATE;
    ComPtr<IDirect3DDevice9> d;
    HRESULT hr=api->CreateDevice(0,D3DDEVTYPE_HAL,w,D3DCREATE_HARDWARE_VERTEXPROCESSING|D3DCREATE_FPU_PRESERVE,&pp,d.GetAddressOf());
    if(!check("CreateDevice",hr)){modules();return true;}
    ComPtr<IDirect3DDevice9On12> on12;
    r.on12=SUCCEEDED(d->QueryInterface(IID_IDirect3DDevice9On12,(void**)on12.GetAddressOf()));
    logmsg("IDirect3DDevice9On12=%s",r.on12?"yes":"no");
    on12.Reset();version="not loaded";modules();
    // No readback or explicit GPU waits before the 60 visible frames.
    for(int frame=0;frame<60;frame++){
        if(!pump(w,28))return false;
        if(!draw(d.Get(),c,frame))break;
        hr=d->Present(nullptr,nullptr,nullptr,nullptr);
        if(hr!=S_OK){check("Present",hr);break;}
        ++r.frames;
    }
    logmsg("Present S_OK %d/60",r.frames);
    if(!pump(w,250))return false;
    if(r.frames){
        r.visual=MessageBoxW(w,L"Чи було видно зелений і синій кольори з рухомою межею?\n\nТак — кольори та рух були.\nНі — чорне, біле або застигле вікно.\nСкасувати — зупинити тест.",
            L"BC-250 | Перевірка вікна",MB_YESNOCANCEL|MB_ICONQUESTION);
        logmsg("User saw motion: %s",r.visual==IDYES?"yes":r.visual==IDNO?"no":"cancel");
        if(r.visual==IDCANCEL || !IsWindow(w))return false;
    }
    // A separate unpresented reference frame, never the desktop or other windows.
    if(r.frames==60 && draw(d.Get(),c,30))r.pixels=readback(d.Get(),c);
    check("TestCooperativeLevel",d->TestCooperativeLevel());
    return true;
}
int WINAPI wWinMain(HINSTANCE hi,HINSTANCE,LPWSTR cmd,int){
    wchar_t path[4096]={};
    DWORD len=GetModuleFileNameW(nullptr,path,4096);
    if(!len || len>=4096)return 1;
    if(wcsncmp(cmd,L"--self-test",11)==0){
        if(hashFile(path).size()!=64 || !colors(green,blue) || colors(0,0) || colors(blue,green) ||
            !colors(green&0xffffff,blue) || !strcmp(identify("45aaa015d1993748914f5abd8284ef09e3b5180adce523f80f520909467cdcc2"),"unknown"))return 1;
        return 0;
    }
    SetProcessDPIAware();
    std::wstring file=std::wstring(path).substr(0,std::wstring(path).find_last_of(L'\\')+1)+
        L"BC250-Window-"+std::to_wstring(GetCurrentProcessId())+L"-"+std::to_wstring(GetTickCount64())+L".txt";
    if(_wfopen_s(&out,file.c_str(),L"wx")){
        MessageBoxW(nullptr,L"Розпакуйте ZIP в окрему доступну для запису папку.",L"BC250",MB_ICONERROR);return 2;
    }
    logmsg("Window Check 1 | x86 Direct3DCreate9 HAL DISCARD | independent process");
    WNDCLASSW wc={};wc.hInstance=hi;wc.lpfnWndProc=DefWindowProcW;wc.lpszClassName=L"BC250_WINDOWCHECK";
    wc.hCursor=LoadCursorW(nullptr,IDC_ARROW);
    RegisterClassW(&wc);
    std::wstring summary;
    for(int i=0;i<4;i++){
        const Case& c=cases[i];
        RECT rc={0,0,1280,(LONG)c.height};DWORD style=WS_OVERLAPPEDWINDOW;
        AdjustWindowRect(&rc,style,FALSE);
        int width=rc.right-rc.left,height=rc.bottom-rc.top;
        int x=(GetSystemMetrics(SM_CXSCREEN)-width)/2,y=(GetSystemMetrics(SM_CYSCREEN)-height)/2;
        std::wstring title=L"BC250  "+std::to_wstring(i+1)+L"/4   "+(c.fmt==D3DFMT_X8R8G8B8?L"X8":L"A8")+L"  1280x"+std::to_wstring(c.height);
        logmsg("Case %d D3D9 %s 1280x%u",i+1,c.fmt==D3DFMT_X8R8G8B8?"X8":"A8",c.height);
        HWND w=CreateWindowW(wc.lpszClassName,title.c_str(),style,x>0?x:0,y>0?y:0,width,height,nullptr,nullptr,hi,nullptr);
        if(!w){check("CreateWindow",E_FAIL);break;}
        ShowWindow(w,SW_SHOWNORMAL);UpdateWindow(w);
        RECT client{},outer{};GetClientRect(w,&client);GetWindowRect(w,&outer);
        logmsg("client %ldx%ld window %ldx%ld",client.right,client.bottom,outer.right-outer.left,outer.bottom-outer.top);
        Result r;
        bool more=run(w,c,r);
        if(IsWindow(w))DestroyWindow(w);
        summary+=title+L"   Present "+std::to_wstring(r.frames)+L"/60  RGB "+(r.pixels?L"OK":L"—")+
            L"  Рух "+(r.visual==IDYES?L"так":r.visual==IDNO?L"ні":L"—")+L"\n";
        if(!more)break;
    }
    logmsg("Failures=%d first=%s",failures,first.c_str());fclose(out);
    summary+=L"\nРезультат у файлі поруч з програмою\n"+file;
    MessageBoxW(nullptr,summary.c_str(),L"BC-250 | Результат",MB_OK);
    return 0;
}
