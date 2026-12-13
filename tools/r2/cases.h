static_assert(sizeof(BC250_GDI_PRIVATE)==48 && sizeof(BC250_WDDM_ALLOCATION_PRIVATE)==32);
static_assert(sizeof(BC250_SURFACE_RESOURCE_PRIVATE)==64);
int test(){
 DeviceContext c{};Handle h{&c};BC250_GDI_PRIVATE blob{{0x4137424C,1,256,254,1024,21,262144},0x31494447,1,0,0};
 D3DDDI_OPENALLOCATIONINFO first{1,48,&blob};
 D3D12DDIARG_OPENHEAP_0003 a{1,0,nullptr,&first};
 auto attempt=[&](){return open_heap_and_resource(&c,&a,h,{}, {},h);};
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
 return mask;
}
extern "C" void _start(){int r=test();asm volatile("int $0x80"::"a"(1),"b"(r));}
