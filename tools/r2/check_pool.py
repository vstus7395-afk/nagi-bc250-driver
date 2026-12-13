"""Host check of actual BD-133 slot selection and budget arithmetic. No actual GPU or driver allocations."""
from pathlib import Path
import tempfile
import subprocess
import sys

source = Path(sys.argv[1]).resolve()
name = "driver/umd/d3d12/present-copy-sync.h"
def get(rev):
    return subprocess.check_output(["git", "-C", str(source), "show", rev+":"+name], text=True)
old = get("ec5326029afdc7950a2068ed5eece46a965b4eed")
new = get("06ed42694ed640df2e4ab6edec6438e5b79edc15")
assert old == new
start = new.index("constexpr unsigned kPresentCopySurfacesPerSource")
end = new.index("// What pfnPresent hands to the engine", start)
host = """
#include <atomic>
#include <cassert>
#include <cstdint>
using UINT64=uint64_t;
using D3DKMT_HANDLE=uint32_t;
""" + new[start:end] + """
int main() {
    constexpr uint64_t size = 5120u * ((785u + 3u) & ~3u);
    static_assert(size == 4034560 && kPresentCopySurfacesPerSource == 8);
    static_assert(kPresentCopyDeviceBytes == (512ull << 20));
    static_assert(present_copy_within_budget(kPresentCopyDeviceBytes-size,size));
    static_assert(!present_copy_within_budget(kPresentCopyDeviceBytes-size+1,size));
    static_assert(!present_copy_within_budget(UINT64_MAX,size));
    PresentCopySlot surfaces[8]{};
    const PresentCopySlot* slots[8]{};
    volatile UINT64 completed[8]{};
    unsigned index=99;
    auto pick=[&](unsigned n,UINT64 present) {
        return present_copy_choose(slots,n,present,&index);
    };
    for (unsigned i=0;i<8;i++) {
        assert(pick(i,0)==PresentCopyChoice::Grow);
        slots[i]=&surfaces[i];
        surfaces[i].fence_cpu=&completed[i];
        surfaces[i].issued=1;
        surfaces[i].reader=2;
    }
    assert(pick(8,2)==PresentCopyChoice::Budget);
    completed[5]=1;
    assert(pick(8,1)==PresentCopyChoice::Budget);
    assert(pick(8,2)==PresentCopyChoice::Reuse && index==5);
    surfaces[5].retained.store(true);
    assert(pick(8,2)==PresentCopyChoice::Budget);
    assert(pick(8,UINT64_MAX)==PresentCopyChoice::Removed);
    completed[1]=UINT64_MAX;
    assert(pick(8,2)==PresentCopyChoice::Removed);
}
"""
with tempfile.TemporaryDirectory() as d:
    cpp = Path(d, "pool.cpp")
    exe = Path(d, "pool")
    cpp.write_text(host)
    subprocess.run(["g++","-std=c++17","-Wall","-Wextra","-Werror",str(cpp),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True,timeout=5)
print("PASS: unchanged BD-133 pool, copy and reader retirement, retention, removal and budget")
