// Host substitutes. The copy reports its allocation and context, without executing GPU commands.
// Test labels refer to the first two WddmBuildGpuPresent checks only.
using DXGI_DDI_FLIP_INTERVAL_TYPE=unsigned;
enum {DXGI_DDI_FLIP_INTERVAL_IMMEDIATE, DXGI_DDI_FLIP_INTERVAL_ONE, E_UNEXPECTED=-6, TRUE=1, FALSE=0};
struct KmdContext { bool UmdContext; };
KmdContext queue_slot{true},copy_slot{false};
using HANDLE=KmdContext*;
using D3D12DDI_HCOMMANDLIST=Handle;
using D3D12DDI_HCOMMANDQUEUE=Handle;
struct DXGI_DDI_PRESENT_FLAGS { bool Blt,Flip;unsigned Value; };
struct NamedSurface { Handle hSurface;unsigned SubResourceIndex; };
struct D3D12DDIARG_PRESENT_0001 {
 unsigned SurfacesToPresent;NamedSurface *phSurfacesToPresent;Handle hDstResource;
 unsigned DstSubResourceIndex,DirtyRects;void*pDirtyRects;unsigned PrivateDriverDataSize;void*pPrivateDriverData;
 DXGI_DDI_PRESENT_FLAGS Flags;
};
struct D3D12DDI_PRESENT_0051 {
 unsigned BroadcastSrcAllocation[1],BroadcastDstAllocation[1],AddedGpuWork,BackBufferMultiplicity,
 SyncIntervalOverrideValid,SyncIntervalOverride;
};
struct D3D12DDI_PRESENT_CONTEXTS_0051 {HANDLE hContext;unsigned BroadcastContextCount;};
struct D3D12DDI_PRESENT_HWQUEUES_0051 {unsigned unused;};
namespace engine_ddi {
 using ::DeviceContext;using ::present_allocation;using ::present_destination_allocation;
}
struct Device {DeviceContext c;int settings(){return 0;}};
DeviceContext* engine_context(Device&d){return &d.c;}
int queue_present_context(Handle,Device&,HANDLE*q){*q=&queue_slot;return S_OK;}
namespace amdgpu_wddm::app_settings {
 struct Override{bool valid,interval;};
 Override sync_override(int){return {};}
}
bool is_l2=false;
bool l2_windowed_present_candidate(){return is_l2;}
int copies=0;int copy_hr=0;
void present_copy_flags_refused(unsigned){}
void present_copy_destination_check(DeviceContext*,Handle,Handle){}
