#include "driver/contract/bc250_shared_surface.h"
namespace std {
inline void* memcpy(void*d,const void*s,unsigned n){for(unsigned i=0;i<n;i++)((char*)d)[i]=((const char*)s)[i];return d;}
enum { memory_order_relaxed };
template<class T> struct atomic{T v;bool exchange(bool val,int){bool old=v;v=val;return old;}};
}
using HRESULT=int;using uint64_t=unsigned long long;using uint32_t=unsigned;
enum {S_OK=0,E_INVALIDARG=-1,E_NOTIMPL=-2,DXGI_ERROR_DEVICE_REMOVED=-3,DXGI_FORMAT_UNKNOWN=0,kLinearPage=4096};
#define SUCCEEDED(v) ((v)>=0)
#define FAILED(v) ((v)<0)
#define APIENTRY
#define log_line(...) ((void)0)
#define log_refusal(...) ((void)0)
#define BC250_SHARED_RESOURCE_MAGIC 0x52363253u
#define BC250_UMD_ALLOC_MAGIC 0x41324342u
struct bc250_umd_alloc_private {unsigned magic,version,size,rest[45];};
using DXGI_FORMAT=unsigned;
enum class MemoryMode{RuntimeBacked,Other};
struct Count {int n;void fetch_add(int v){n+=v;}void fetch_sub(int v){n-=v;}};
struct DeviceContext{Count live;int hooks,errors;void report(int){errors++;}MemoryMode mode{};bool removed{};bool lost(){return removed;}void retire_at_resource(){}};
using D3D12DDI_HDEVICE=DeviceContext*;
DeviceContext*resolve(DeviceContext*c){return c;}
struct Handle{void*pDrvPrivate;};
using D3D12DDI_HHEAP=Handle;using D3D12DDI_HRESOURCE=Handle;
using D3D12DDI_HRTRESOURCE=Handle;using D3D12DDI_HPROTECTEDRESOURCESESSION_0030=Handle;
struct D3DDDI_OPENALLOCATIONINFO{unsigned hAllocation,PrivateDriverDataSize;void*pPrivateDriverData;};
struct D3D12DDIARG_OPENHEAP_0003{unsigned NumAllocations,PrivateDriverDataSize;void*pPrivateDriverData;D3DDDI_OPENALLOCATIONINFO*pOpenAllocationInfo;unsigned InitialResourceState;};
struct D3D12_RESOURCE_DESC1{unsigned Format;};
D3D12_RESOURCE_DESC1 opened_desc(BC250_SHARED_SURFACE s){return {unsigned(s.DxgiFormat)};}
struct LinearSurface{struct {uint64_t RowPitch,MemorySize,MemoryAlignment,MemoryTypeBits;}info;uint64_t backing_size;};
unsigned pitch=1024;uint64_t backing=262144;
HRESULT query_linear_surface(DeviceContext*,D3D12_RESOURCE_DESC1,LinearSurface*out){
 out->info.RowPitch=pitch;out->backing_size=backing;return S_OK;
}
#define open_engine_layout(...) (-10)
#define open_existing_heap(...) (-11)
#define open_cross_adapter_texture(...) (-12)
#define open_cross_adapter_heap(...) (-13)
