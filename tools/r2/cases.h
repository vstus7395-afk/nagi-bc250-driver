static_assert(sizeof(BC250_GDI_PRIVATE)==48 && sizeof(BC250_WDDM_ALLOCATION_PRIVATE)==32);
static_assert(sizeof(BC250_SURFACE_RESOURCE_PRIVATE)==64);
int test(){
 DeviceContext c{};Handle h{&c};BC250_GDI_PRIVATE blob{{0x4137424C,1,256,254,1024,21,262144},0x31494447,1,0,0};
 D3DDDI_OPENALLOCATIONINFO first{1,48,&blob};
 D3D12DDIARG_OPENHEAP_0003 a{1,0,nullptr,&first};
 HeapRecord heap{}; ResourceRecord image{};Handle H{&heap},R{&image};
 int fault=0;
 auto attempt=[&](){
  int hr=open_heap_and_resource(&c,&a,H,{}, {},R);
  if(hr==0){
   D3DKMT_HANDLE dst=0,src=0;
   if(present_destination_allocation(&c,R,&dst)!=S_OK || dst!=first.hAllocation || !present_allocation(&c,R,&src) ||
     image.linear_size!=backing || image.linear_row_pitch!=pitch || c.live.n!=2 || imports!=1)fault=121;
   destroy_heap_and_resource(&c,H,R);
  }
  if(imports || c.live.n || c.errors || heapobj.refs || bad || storage.refs)fault=122;
  return hr;
 };
 int mask=0;
 if(!attempt()) mask|=1;
 a.pPrivateDriverData=&c;if(!attempt())mask|=2;
 first.PrivateDriverDataSize=32;if(!attempt())mask|=4;
 first.PrivateDriverDataSize=48;
 blob.Surface.Size=260096;if(!attempt())mask|=8;
 BC250_SURFACE_RESOURCE_PRIVATE pair{};
 BC250_SHARED_SURFACE in{};in.Width=256;in.Height=254;in.Pitch=1024;in.DxgiFormat=87;in.D3dDdiFormat=21;in.BindFlags=0x28;in.BytesPerPixel=4;in.Size=260096;in.Shared=1;
 if(Bc250SharedSurfaceEncode(&in,&blob.Surface,&pair)!=BC250_SHARED_SURFACE_OK)return 101;
 a.PrivateDriverDataSize=sizeof(pair);a.pPrivateDriverData=&pair;first.PrivateDriverDataSize=32;
 if(!attempt())mask|=16;
 blob.Surface.Size=262144;
 if(attempt())return 102;
 backing+=4096;if(!attempt())return 103;backing-=4096;
 pitch+=256;if(!attempt())return 104;pitch-=256;
 a.PrivateDriverDataSize=0;first.PrivateDriverDataSize=48;
 blob.Type=2;if(!attempt())return 105;blob.Type=1;
 blob.Magic=0;if(!attempt())return 106;blob.Magic=0x31494447;
 first.PrivateDriverDataSize=47;if(!attempt())return 107;first.PrivateDriverDataSize=48;
 c.removed=true;if(attempt()!=DXGI_ERROR_DEVICE_REMOVED)return 108;c.removed=false;
 first.hAllocation=0;if(!attempt())return 109;first.hAllocation=1;
 a.NumAllocations=2;if(!attempt())return 110;a.NumAllocations=1;
 if(!open_heap_and_resource(&c,&a,h,{},h,h))return 111;
 a.PrivateDriverDataSize=1;if(!attempt())return 112;
 // GDI texture from the upstream example. Model the KMD page end and one extra page.
 a.PrivateDriverDataSize=0;a.pPrivateDriverData=nullptr;
 blob.Surface.Width=624;blob.Surface.Height=441;blob.Surface.Pitch=pitch=2560;
 blob.Surface.Size=1136640;backing=1138688;
 if((attempt()==0)!=((mask&8)!=0))return 113;
 backing+=4096;if(!attempt())return 114;
 // BC250(6), events 326-327. The log did not report whether the bare record had 32 or 48 bytes.
 blob.Surface.Width=1296;blob.Surface.Height=834;blob.Surface.Pitch=pitch=5376;
 blob.Surface.Size=4494336;backing=4497408;
 if((attempt()==0)!=((mask&8)!=0))return 130;
 first.PrivateDriverDataSize=32;if((attempt()==0)!=((mask&8)!=0))return 131;
 first.PrivateDriverDataSize=48;
 backing+=4096;if(!attempt())return 132;
 blob.Surface.Width=1383;blob.Surface.Height=836;blob.Surface.Pitch=pitch=5632;
 blob.Surface.Size=4708352;backing=4710400;
 if((attempt()==0)!=((mask&8)!=0))return 115;
 blob.Surface.Version=2;if(!attempt())return 116;blob.Surface.Version=1;
 blob.Flags=1;if(!attempt())return 117;blob.Flags=0;
 blob.Reserved=1;if(!attempt())return 118;blob.Reserved=0;
 blob.Surface.Magic=0;if(!attempt())return 119;blob.Surface.Magic=0x4137424C;
 blob.Surface.Width=0;if(!attempt())return 120;
 blob.Surface.Width=1383;blob.Surface.Size=backing;
 if(mask&1)for(fail=1;fail<=5;fail++){
    int before=adopts;
    if(!attempt() || adopts!=before+1)return 123+fail;
 }
 fail=0;
 return fault ? fault : mask;
}
extern "C" void _start(){
 int r=test();
#ifdef BUILD41
 if(r==31){int b=test_blt();if(b)r=b;}
#endif
 asm volatile("int $0x80"::"a"(1),"b"(r));}
