"""Linux offline test, needs git, g++, pip install lief unicorn.
python3 tools/r2/check_path.py /path/to/amdgpu-wddm-with-both-revisions
For builds 40 and 41 fetch port/l2-39v5-consolidated in the overlay repo and append --blt.
Uses extracted production code for dispatch, open, present allocation lookup and destroy. No driver or GPU is loaded.
"""
import sys, subprocess as sp, tempfile, pathlib, hashlib
from unicorn import Uc,UC_ARCH_X86,UC_MODE_32,UC_HOOK_INTR
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EAX,UC_X86_REG_EBX
import lief
P=pathlib.Path
overlay=P(__file__).resolve().parents[2]
base=P(sys.argv[1]).resolve()
def git(*args): return sp.check_output(['git','-C',str(base),*args])
def fun(s,mark):
    a=s.index(mark)
    return s[a:s.index('\n}',a)+2]+'\n'
def apply_consolidated(tmp,label):
    ref={'40':'61d26de841c80cd6dae8b6431c3a5e383d5cd580','41':'8b504183983913c9ec4a2e864cf410700248f903'}[label]
    def read(name):
        return sp.check_output(['git','-C',str(overlay),'show',ref+':patches/'+name])
    assert read('L2-39v5.patch')==(overlay/'patches/L2-39v5.patch').read_bytes()
    for suffix in (['extra','present'] if label=='41' else ['extra']):
        sp.run(['git','apply','-'],input=read('L2-39v5-'+suffix+'.patch'),cwd=tmp,check=True)

def blt_test(root,eng,label):
    tables=(eng.parent/'native-tables.cpp').read_text()
    outputs=(eng.parent/'present-outputs.h').read_text()
    kmd=(root/'driver/kmd/wddm.c').read_text()
    code=(P(__file__).parent/'blt-model.h').read_text()
    code+=outputs[outputs.index('inline HRESULT check_present('):outputs.rindex('}')]
    code+=tables[tables.index('struct PresentSourceCall {'):tables.index('HRESULT present_copy_mark_of(')]
    code+="""
HRESULT present_source_copy(void* p,D3DKMT_HANDLE* a) {
 ++copies;
 if(copy_hr)return copy_hr;
 static_cast<PresentSourceCall*>(p)->present_context=&copy_slot;
 *a=33;return S_OK;
}
enum {Bc250GpuPresentUmdContext=1,Bc250GpuPresentFlags=2};
#define BC250_REFUSE(step,...) return step
int first_kmd_checks(HANDLE Context,D3D12DDIARG_PRESENT_0001* Present){
"""
    start=kmd.index('if (Context->UmdContext) BC250_REFUSE(Bc250GpuPresentUmdContext')
    code+=kmd[start:kmd.index('if (Context->NodeOrdinal',start)]+'return 0;\n}\n'
    body=fun(tables,'HRESULT present_outputs(Device&')
    if label=='41':
        # Remove the debug output block only. The process predicate is supplied by the fixture.
        body=body[:body.index('    if(l2_candidate){')]+body[body.index('    if(stage==8)'):]
    code+=body+'#define BUILD41 '+str(int(label=='41'))+'\n'
    return code+(P(__file__).parent/'blt-cases.h').read_text()
def test(label,sha,patch,want):
    with tempfile.TemporaryDirectory() as tmp:
        root=P(tmp)
        sp.run(['tar','-x','-C',tmp],input=git('archive',sha,'driver/contract','driver/kmd','driver/umd/d3d12'),check=True)
        if patch: sp.run(['git','apply',str(overlay/patch)],cwd=tmp,check=True)
        if label in ('40','41'): apply_consolidated(tmp,label)
        eng=root/'driver/umd/d3d12/engine-ddi'
        s=(eng/'resources.cpp').read_text()
        header=(root/'driver/contract/bc250_shared_surface.h').read_text()
        for name in ['Bc250SharedSurfaceDecodeBareAllocation','Bc250SharedSurfaceLayoutFits']:
            if name+'(' in header:
                body=fun(header,'static __inline int '+name+'(').rstrip()
                digest=hashlib.sha256(body.encode()).hexdigest()
                assert digest==('e6a3b393adec56a13d46d6b9e3a5932b8ec1bee725b97e58ee975875aa5a7248' if 'Decode' in name else 'd02e4d4c52b67cb2075d17af7ff9921424879fb1cd5541b3a83e8e53856f322f')
        prefix=(P(__file__).parent/'model.h').read_text()
        if 'HRESULT open_arguments(' in s:
            prefix+=fun((eng/'shared-resource.cpp').read_text(),'bool is_engine_layout_record(')
            for sig in ['bool is_cross_adapter_gdi_blob(','bool is_cross_adapter_bc2a_blob(','bool is_cross_adapter_e26r_record(','HRESULT open_arguments(']:
                prefix+=fun(s,sig)
        entry=fun(s,'HRESULT APIENTRY open_heap_and_resource(')
        entry=entry[:entry.index('    if (SUCCEEDED(hr)) return hr;')]+'    return hr;\n}\n'
        op=fun(s,'HRESULT open_shared_surface(')
        model=(P(__file__).parent/'lifetime.h').read_text()
        tail=''.join(fun(s,marker) for marker in ['HRESULT linear_surface_allocation(', 'HRESULT present_allocation(', 'HRESULT present_destination_allocation(', 'void APIENTRY destroy_heap_and_resource('])
        cases=(P(__file__).parent/'cases.h').read_text()
        if label in ('40','41'):
            tail+=blt_test(root,eng,label)
            assert '#ifdef BUILD41' in cases
        (root/'test.cpp').write_text(prefix+model+op+entry+tail+cases)
        sp.run(['g++','-m32','-march=i686','-std=c++17','-ffreestanding','-fno-exceptions','-fno-pie','-no-pie','-nostdlib','test.cpp','-o','check'],cwd=tmp,check=True)
        exe=lief.parse(str(root/'check'))
        u=Uc(UC_ARCH_X86,UC_MODE_32)
        u.mem_map(0x8048000,0x200000);u.mem_map(0x70000000,0x200000)
        u.reg_write(UC_X86_REG_ESP,0x701ffff0)
        for seg in exe.segments:
            if seg.type==lief.ELF.Segment.TYPE.LOAD:u.mem_write(seg.virtual_address,bytes(seg.content))
        out=[]
        def end(u,n,d):
            assert n==128 and u.reg_read(UC_X86_REG_EAX)==1
            out.append(u.reg_read(UC_X86_REG_EBX));u.emu_stop()
        u.hook_add(UC_HOOK_INTR,end)
        u.emu_start(exe.entrypoint,0,count=8000000)
        print(label,out,flush=True)
        assert out==[want],(label,out,want)
old='ec5326029afdc7950a2068ed5eece46a965b4eed'
new='06ed42694ed640df2e4ab6edec6438e5b79edc15'
test('37',old,None,0)
test('27',old,'docs/R2/tester37-build27.diff',7)
test('30',old,'docs/R2/tester37-build30.diff',31)
test('36',old,'docs/R2/tester37-build36.diff',31)
test('39v5',new,None,15)
test('R2',new,'patches/L2-39v5.patch',31)

if '--blt' in sys.argv[2:]:
    for label in ('40','41'):
        test(label,new,'patches/L2-39v5.patch',31)
        print('  16 source / flag / process / copy result combinations and 2 negative controls passed')
