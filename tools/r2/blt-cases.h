// The destination is an actual open_shared_surface result. The source is a fixture representing
// the committed imported allocation that could be returned by a successful shared linear retry.
int test_blt(){
 Device d{};
 BC250_GDI_PRIVATE blob{{0x4137424C,1,1296,834,5376,21,4494336},0x31494447,1,0,0};
 D3DDDI_OPENALLOCATIONINFO first{11,48,&blob};
 D3D12DDIARG_OPENHEAP_0003 a{1,0,nullptr,&first};
 HeapRecord heap{};ResourceRecord dst{};Handle H{&heap},R{&dst};
 pitch=5376;backing=4497408;
 if(open_heap_and_resource(&d.c,&a,H,{},{},R)!=S_OK)return 201;
 Backing srcmem{};
 srcmem.imported=true;srcmem.linear=true;srcmem.memory={22,4034560};
 ResourceRecord src{};
 src.h={Tag::Resource,0,&resobj,&d.c};src.backing=&srcmem;src.kind=ResourceKind::Committed;
 src.linear_row_pitch=5120;src.linear_size=4034560;
 NamedSurface named{{&src},0};
 D3D12DDIARG_PRESENT_0001 args{};args.SurfacesToPresent=1;args.phSurfacesToPresent=&named;args.hDstResource=R;
 for(unsigned i=0;i<16;++i){
  is_l2=i&1;srcmem.linear=i&2;bool flip=i&4;copy_hr=(i&8)?int(E_OUTOFMEMORY):int(S_OK);
  args.Flags={!flip,flip,flip?2u:1u};
  unsigned stage=0;HANDLE queue=nullptr;copies=0;
  D3D12DDI_PRESENT_0051 out{};D3D12DDI_PRESENT_CONTEXTS_0051 ct{};
  int hr=present_outputs(d,{},{},&args,&out,&ct,nullptr,stage,queue);
  const bool copy=!flip && (!srcmem.linear || (BUILD41 && is_l2));
  if(copies!=int(copy) || queue!=&queue_slot)return 202;
  if(flip && !srcmem.linear){
   if(hr!=E_INVALIDARG || stage!=8 || ct.hContext)return 203;
   continue;
  }
  if(copy && copy_hr){
   if(hr!=E_OUTOFMEMORY || stage!=6 || ct.hContext || out.BroadcastSrcAllocation[0])return 204;
   continue;
  }
  if(hr!=0 || stage || out.BroadcastDstAllocation[0]!=11 || out.BroadcastSrcAllocation[0]!=(copy?33u:22u))return 205;
  if(out.AddedGpuWork!=unsigned(copy) || ct.hContext!=(copy?&copy_slot:&queue_slot))return 206;
  // Explicitly assume the runtime forwards this context for an ordinary KMD Blt (flags 1).
  if(!flip && first_kmd_checks(ct.hContext,&args)!=(copy?0:Bc250GpuPresentUmdContext))return 207;
 }
 // An invalid destination fails before copying. Other KMD checks can still reject a separate context.
 args.Flags={true,false,1};dst.linear_row_pitch=0;copies=0;
 D3D12DDI_PRESENT_0051 out{};D3D12DDI_PRESENT_CONTEXTS_0051 ct{};unsigned stage=0;HANDLE queue=nullptr;
 if(present_outputs(d,{},{},&args,&out,&ct,nullptr,stage,queue)!=E_INVALIDARG || stage!=4 || copies)return 208;
 args.Flags.Value=5;
 if(first_kmd_checks(&copy_slot,&args)!=Bc250GpuPresentFlags)return 209;
 destroy_heap_and_resource(&d.c,H,R);
 if(imports || d.c.live.n || bad || storage.refs || heapobj.refs)return 210;
 return 0;
}
