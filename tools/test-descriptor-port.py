"""Compile the actual create_heap body with a fake shell. Usage: python3 tools/test-descriptor-port.py ../src"""
import subprocess, sys, tempfile
from pathlib import Path
source = (Path(sys.argv[1])/'driver/umd/d3d12/engine-ddi/descriptors.cpp').read_text()
body = source[source.index('HRESULT APIENTRY create_heap('):source.index('void APIENTRY destroy_heap(')]
prefix = r"""
#include <atomic>
#include <cassert>
#include <cstdint>
#include <new>
#define APIENTRY
#define __uuidof(x) 0
#define FAILED(hr) ((hr)<0)
using HRESULT=int32_t;
constexpr HRESULT S_OK=0,E_INVALIDARG=int32_t(0x80070057),oom=int32_t(0x8007000e),kDriverDeviceRemoved=int32_t(0x88760870);
constexpr unsigned D3D12DDI_DESCRIPTOR_HEAP_TYPE_NUM_TYPES=4,D3D12DDI_DESCRIPTOR_HEAP_FLAG_CPU_VISIBLE=1,
 D3D12DDI_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE=2,D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE=1,
 D3D12_DESCRIPTOR_HEAP_FLAG_NONE=0,kMaxCapturedAllocations=4;
struct D3D12DDIARG_CREATE_DESCRIPTOR_HEAP_0001 {unsigned Type,NumDescriptors,NodeMask,Flags;};
struct D3D12DDI_HDESCRIPTORHEAP {void* pDrvPrivate;};
using D3D12_DESCRIPTOR_HEAP_TYPE=unsigned;
struct D3D12_DESCRIPTOR_HEAP_DESC {unsigned Type,NumDescriptors,Flags;};
using D3D12_GPU_DESCRIPTOR_HANDLE=unsigned;
struct ID3D12DescriptorHeap {
 unsigned GetGPUDescriptorHandleForHeapStart(){return 17;}
 unsigned GetCPUDescriptorHandleForHeapStart(){return 2;}
};
struct ID3D12Device {
 bool removed,loseDuring; HRESULT result; unsigned calls,count;
 ID3D12DescriptorHeap heap;
 HRESULT CreateDescriptorHeap(const D3D12_DESCRIPTOR_HEAP_DESC* d,int,void** out) {
  calls++;count=d->NumDescriptors;if(loseDuring)removed=true;
  if(!result)*out=&heap;
  return result;
 }
};
struct DeviceContext {
 ID3D12Device* device; std::atomic<int> live{0};
 bool lost(){return device->removed;}
};
using D3D12DDI_HDEVICE=DeviceContext*;
DeviceContext* resolve(DeviceContext*c){return c;}
enum class Tag {DescriptorHeap};
using InternalCapturedAllocation=unsigned;
struct DescriptorHeapRecord{
 struct {Tag tag;int unused;ID3D12DescriptorHeap* heap;DeviceContext* ctx;} h;
 unsigned type,count,cpu,gpu,n,allocs[4];
};
HRESULT capture_internal_allocations(DeviceContext*,HRESULT(*run)(void*),void* call,unsigned* allocs,unsigned,unsigned*n){
 *n=1; allocs[0]=77; return run(call);
}
"""
tests = r"""
int main(){
 for(unsigned flags:{1u,3u}) for(unsigned count:{65536u,1000000u}) for(int test=0;test<6;test++){
  ID3D12Device engine{};DeviceContext ctx{&engine};
  alignas(DescriptorHeapRecord) unsigned char raw[sizeof(DescriptorHeapRecord)]{};
  D3D12DDIARG_CREATE_DESCRIPTOR_HEAP_0001 arg{0,count,0,flags};
  engine.removed=test<2;engine.loseDuring=test==2;
  engine.result=test==5?S_OK:test==4?-123:oom;
  if(test==0)arg.NumDescriptors=0;
  HRESULT result=create_heap(&ctx,&arg,{raw});
  assert(result==(test==0?E_INVALIDARG:test<3?kDriverDeviceRemoved:engine.result));
  assert(engine.calls==(test<2?0u:1u));
  assert(ctx.live==(test==5?1:0));
  if(test>=2)assert(engine.count==count);
  if(test==5){
   auto*r=reinterpret_cast<DescriptorHeapRecord*>(raw);
   assert(r->count==count && r->gpu==(flags==3?17u:0u));
   assert(r->n==(flags==3?1u:0u));
   if(r->n)assert(r->allocs[0]==77);
  }
 }
}
"""
with tempfile.TemporaryDirectory() as tmp:
    p=Path(tmp)/'test'
    subprocess.run(['g++','-std=c++17','-include','initializer_list','-x','c++','-','-o',str(p)],input=prefix+body+tests,text=True,check=True)
    subprocess.run([str(p)],check=True)
    print('24 create_heap scenarios passed')
