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
static int failures=0,gets=0,presents=0;
static std::string version="not loaded",first="";
static bool sawOn12=false;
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
void config(){
    DWORD val=0,n=sizeof(val);
    LSTATUS status=RegGetValueW(HKEY_LOCAL_MACHINE,L"SOFTWARE\\Microsoft\\Direct3D\\Direct3D9on12",
        L"MaxSRVHeapSize",RRF_RT_REG_DWORD|RRF_SUBKEY_WOW6432KEY,nullptr,&val,&n);
    if(status==ERROR_SUCCESS)logmsg("MaxSRVHeapSize Registry32 = %lu",val);
    else logmsg("MaxSRVHeapSize Registry32 unavailable (%ld)",status);
}
using Surface=ComPtr<IDirect3DSurface9>;
bool getRT(IDirect3DDevice9* dev,const char* phase,Surface &s,IDirect3DSurface9* expect=nullptr){
    logmsg("phase %s",phase);
    ++gets;
    if(!check("GetRenderTarget(0)",dev->GetRenderTarget(0,s.ReleaseAndGetAddressOf())))return false;
    if(!s)return check("null RT",E_POINTER);
    D3DSURFACE_DESC desc{};
    if(!check("GetDesc",s->GetDesc(&desc)))return false;
    logmsg("RT %ux%u format=%u sample=%u",desc.Width,desc.Height,desc.Format,desc.MultiSampleType);
    if(expect && s.Get()!=expect)logmsg("note: different surface interface pointer");
    return true;
}
void roundTrip(IDirect3DDevice9* dev){
    Surface back,initial,snapshot,color,copy;
    ComPtr<IDirect3DTexture9> tex;
    if(!check("GetBackBuffer",dev->GetBackBuffer(0,0,D3DBACKBUFFER_TYPE_MONO,back.GetAddressOf())))return;
    if(!getRT(dev,"back buffer",initial,back.Get()))return;
    if(check("BeginScene",dev->BeginScene())){
        getRT(dev,"inside scene",snapshot,initial.Get());
        check("EndScene",dev->EndScene());
    }
    if(check("CreateTexture(RT)",dev->CreateTexture(256,256,1,D3DUSAGE_RENDERTARGET,D3DFMT_A8R8G8B8,
             D3DPOOL_DEFAULT,tex.GetAddressOf(),nullptr)) &&
       check("GetSurfaceLevel",tex->GetSurfaceLevel(0,color.GetAddressOf())) &&
       check("SetRenderTarget(texture)",dev->SetRenderTarget(0,color.Get()))){
        getRT(dev,"texture",snapshot,color.Get());
        D3DCOLOR shade=D3DCOLOR_XRGB(17,89,174);
        if(check("Clear(texture)",dev->Clear(0,nullptr,D3DCLEAR_TARGET,shade,1,0)) &&
           check("CreateOffscreenPlainSurface",dev->CreateOffscreenPlainSurface(256,256,D3DFMT_A8R8G8B8,
                 D3DPOOL_SYSTEMMEM,copy.GetAddressOf(),nullptr)) &&
           check("GetRenderTargetData",dev->GetRenderTargetData(color.Get(),copy.Get()))){
            D3DLOCKED_RECT lock{};
            if(check("LockRect",copy->LockRect(&lock,nullptr,D3DLOCK_READONLY))){
                DWORD pixel=*(const DWORD*)lock.pBits;
                logmsg("Pixel=%08lX expected=%08lX",pixel,shade);
                if(pixel!=shade)check("texture readback",E_FAIL);
                check("UnlockRect",copy->UnlockRect());
            }
        }
        if(!check("SetRenderTarget(back)",dev->SetRenderTarget(0,initial.Get())))return;
        getRT(dev,"restored back buffer",snapshot,back.Get());
    }
    check("Clear(blue)",dev->Clear(0,nullptr,D3DCLEAR_TARGET,D3DCOLOR_XRGB(13,72,163),1,0));
    D3DRECT rect={0,0,236,440};
    check("Clear(green)",dev->Clear(1,&rect,D3DCLEAR_TARGET,D3DCOLOR_XRGB(10,185,110),1,0));
    if(check("Present",dev->Present(nullptr,nullptr,nullptr,nullptr)))++presents;
    getRT(dev,"after Present",snapshot,back.Get());
    check("TestCooperativeLevel",dev->TestCooperativeLevel());
}
void pump(){
    ULONGLONG end=GetTickCount64()+1200;
    while(GetTickCount64()<end){
        MSG m;
        while(PeekMessageW(&m,nullptr,0,0,PM_REMOVE)){TranslateMessage(&m);DispatchMessageW(&m);}
        Sleep(10);
    }
}
void run(HWND w){
    ComPtr<IDirect3D9> api;
    api.Attach(Direct3DCreate9(D3D_SDK_VERSION));
    if(!api){check("Direct3DCreate9",E_FAIL);modules();return;}
    D3DADAPTER_IDENTIFIER9 id{};
    if(check("GetAdapterIdentifier",api->GetAdapterIdentifier(0,0,&id)))
        logmsg("Adapter vendor=%04lX device=%04lX revision=%lu driver=%lu.%lu.%lu.%lu",id.VendorId,id.DeviceId,id.Revision,
               (DWORD)HIWORD(id.DriverVersion.HighPart),(DWORD)LOWORD(id.DriverVersion.HighPart),
               (DWORD)HIWORD(id.DriverVersion.LowPart),(DWORD)LOWORD(id.DriverVersion.LowPart));
    D3DCAPS9 caps{};
    if(check("GetDeviceCaps",api->GetDeviceCaps(0,D3DDEVTYPE_HAL,&caps)))
        logmsg("NumSimultaneousRTs = %lu",caps.NumSimultaneousRTs);
    D3DPRESENT_PARAMETERS p{};
    p.Windowed=TRUE;p.hDeviceWindow=w;p.SwapEffect=D3DSWAPEFFECT_DISCARD;
    p.BackBufferCount=1;p.BackBufferFormat=D3DFMT_UNKNOWN;p.BackBufferWidth=624;p.BackBufferHeight=441;
    p.PresentationInterval=D3DPRESENT_INTERVAL_IMMEDIATE;
    ComPtr<IDirect3DDevice9> dev;
    bool ok=check("CreateDevice(HAL windowed)",api->CreateDevice(0,D3DDEVTYPE_HAL,w,
        D3DCREATE_HARDWARE_VERTEXPROCESSING|D3DCREATE_MULTITHREADED|D3DCREATE_FPU_PRESERVE,&p,dev.GetAddressOf()));
    modules();
    if(!ok)return;
    ComPtr<IDirect3DDevice9On12> on12;
    HRESULT hr=dev->QueryInterface(IID_IDirect3DDevice9On12,(void**)on12.GetAddressOf());
    sawOn12=SUCCEEDED(hr);
    logmsg("IDirect3DDevice9On12 = %s (0x%08lX)",sawOn12?"yes":"no",(unsigned long)hr);
    on12.Reset();
    logmsg("windowed 624x441");roundTrip(dev.Get());pump();
    p.BackBufferWidth=800;p.BackBufferHeight=600;p.BackBufferCount=1;p.BackBufferFormat=D3DFMT_UNKNOWN;
    if(check("Reset(800x600 windowed)",dev->Reset(&p))){
        roundTrip(dev.Get());pump();
    }
}
int WINAPI wWinMain(HINSTANCE hi,HINSTANCE,LPWSTR cmd,int){
    wchar_t path[4096]={};
    if(!GetModuleFileNameW(nullptr,path,4096))return 1;
    if(wcsncmp(cmd,L"--self-test",11)==0){
        auto s=hashFile(path);
        return s.size()==64 && !strcmp(result(D3DERR_INVALIDCALL),"INVALIDCALL") &&
         !strcmp(identify("ad1e71c9ebd67e9e66551cb23af69ea3a9cabde906f77da65e199f775aa14efa"),"39v5 stock")?0:1;
    }
    wchar_t* sep=wcsrchr(path,L'\\'); if(!sep)return 1;
    *(sep+1)=0;
    std::wstring file=std::wstring(path)+L"BC250-RT-"+std::to_wstring(GetCurrentProcessId())+L"-"+std::to_wstring(GetTickCount64())+L".txt";
    if(_wfopen_s(&out,file.c_str(),L"wx")){
        MessageBoxW(nullptr,L"Розпакуйте архів в окрему доступну для запису папку.",L"BC250",MB_ICONERROR);return 2;
    }
    logmsg("BC250 RT1 x86 | Direct3DCreate9 | separate process | HAL | windowed");
    config();
    WNDCLASSW wc={};wc.hInstance=hi;wc.lpfnWndProc=DefWindowProcW;wc.lpszClassName=L"BC250_RT1";
    RegisterClassW(&wc);
    HWND w=CreateWindowW(wc.lpszClassName,L"BC250 | D3D9 | Green + Blue",WS_OVERLAPPED|WS_CAPTION,
                   CW_USEDEFAULT,CW_USEDEFAULT,640,480,nullptr,nullptr,hi,nullptr);
    if(w){ShowWindow(w,SW_SHOWNORMAL);UpdateWindow(w);run(w);DestroyWindow(w);}
    else check("CreateWindow",E_FAIL);
    logmsg("Summary: GetRenderTarget calls=%d, successful Presents=%d, failures=%d, first=%s",gets,presents,failures,first.c_str());
    fclose(out);
    bool passed=!failures && gets==10 && presents==2;
    std::wstring msg=L"UMD: "+std::wstring(version.begin(),version.end())+L"\nD3D9On12: "+(sawOn12?L"так":L"не підтверджено");
    msg+=L"\nGetRenderTarget(0): "+std::to_wstring(gets)+L"\nPresent OK: "+std::to_wstring(presents)+L"\n";
    msg+=passed?L"Виклики пройшли. Чи були видимі зелений і синій кольори?":L"Перша помилка: "+std::wstring(first.begin(),first.end());
    msg+=L"\n\nФайл результату поруч із програмою\n"+file;
    MessageBoxW(nullptr,msg.c_str(),L"BC-250 | Перевірка D3D9 x86",MB_OK|(passed?MB_ICONINFORMATION:MB_ICONWARNING));
    return passed?0:3;
}
