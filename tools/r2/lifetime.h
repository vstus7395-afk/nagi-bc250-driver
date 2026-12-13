// Test doubles for WDDM, COM objects and the engine. One outstanding surface at a time.
inline void* operator new(unsigned,void*p){return p;}
struct LogOnce{bool first(){return true;}};
using D3DKMT_HANDLE=unsigned;using D3D12DDI_HEAP_FLAGS=unsigned;using D3D12_RESOURCE_STATES=unsigned;
enum {kMemoryDedicated=1,kMemoryShareable=2,kMemoryLinearSurface=4,D3D12DDI_CPU_PAGE_PROPERTY_NOT_AVAILABLE=1,D3D12DDI_MEMORY_POOL_L1=1,E_OUTOFMEMORY=-5};
enum class Tag{Invalid,Heap,Resource};
enum class ResourceKind{Opened,Committed};
enum class Drain{Destroy};
struct AdoptRequest{unsigned size,flags;Handle rt_owner;unsigned allocation;uint64_t memory_type_bits,byte_size,alignment;};
struct ImportedMemory{unsigned allocation;uint64_t byte_size;};
struct ID3D12Heap{int refs;void AddRef(){refs++;}}heapobj;
struct ID3D12Resource{}resobj;
struct D3D12DDIARG_CREATEHEAP_0001{uint64_t ByteSize,Alignment;unsigned CPUPageProperty,MemoryPool,Flags,CreationNodeMask,VisibleNodeMask;};
struct D3D12_HEAP_DESC {};
struct Backing{int refs;bool imported,dedicated,linear,adopted;ImportedMemory memory;void*retained;}storage;
struct Header{Tag tag;int zero;void*engine;DeviceContext*c;};
struct HeapRecord{Header h;Backing*backing;};
struct ResourceRecord{Header h;Backing*backing;ResourceKind kind;unsigned offset,linear_row_pitch;uint64_t linear_size;void*castable;unsigned castable_count,reserved_alloc_count;};
struct ReleasePayload{struct{ID3D12Heap*heap;void*res;}objects;bool own;ImportedMemory memory;int z;};
int fail,bad,imports,adopts;
int adopt_memory(DeviceContext*,AdoptRequest a,ImportedMemory*m){
 adopts++;if(a.byte_size!=backing || a.flags!=7 || !a.allocation)bad++;
 if(fail==1)return -21;
 imports++;*m={a.allocation,a.byte_size};return S_OK;
}
int category_of(D3D12_RESOURCE_DESC1){return 0;}
int heap_desc_of(D3D12DDIARG_CREATEHEAP_0001 d,D3D12_HEAP_DESC&){if(d.ByteSize!=backing)bad++;return fail==2?-22:0;}
int engine_heap_from_memory(DeviceContext*,D3D12_HEAP_DESC,ImportedMemory,ID3D12Heap**p){
 if(fail==3)return -23;*p=&heapobj;heapobj.AddRef();return 0;
}
void run_release(int,ReleasePayload p){if(p.objects.heap)heapobj.refs--;if(p.own)imports--;}
Backing*new_backing(DeviceContext*,D3D12DDIARG_CREATEHEAP_0001,ID3D12Heap*){if(fail==4)return nullptr;storage={};storage.refs=1;return &storage;}
void backing_release(Backing*b){if(--b->refs==0){if(!b->adopted)bad++;imports--;heapobj.refs--;}}
int place_linear_at(DeviceContext*,Backing*b,D3D12_RESOURCE_DESC1,unsigned,void*,LinearSurface,ID3D12Resource**p){
 if(!b->linear||!b->dedicated||!b->imported||!b->adopted)bad++;
 if(fail==5)return -25;*p=&resobj;return 0;
}
void construct_resource(ResourceRecord*r,DeviceContext*c,ID3D12Resource*e,Backing*b,unsigned off,D3D12_RESOURCE_DESC1,Handle,ResourceKind k,unsigned fmt,unsigned=0,void* =nullptr,uint64_t=0){
 if(!fmt)bad++;r->h={Tag::Resource,0,e,c};r->backing=b;r->kind=k;r->offset=off;b->refs++;c->live.fetch_add(1);
}
template<class T>T*record_of(void*p,Tag tag,DeviceContext*c){T*r=(T*)p;return r&&r->h.tag==tag&&r->h.c==c?r:nullptr;}
void drain_all(DeviceContext*,Drain){}
void release_present_copy(DeviceContext*,ResourceRecord*){}
bool cancel_initialization(DeviceContext*,ResourceRecord*){return false;}
void release_engine(Header&h){if(h.tag==Tag::Heap)heapobj.refs--;}
void poison(Header&h){h.tag=Tag::Invalid;}
void free_castable(void*){}
