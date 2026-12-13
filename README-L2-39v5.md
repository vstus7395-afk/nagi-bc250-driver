# BC-250 / L2 39v5 consolidated

Base overlay: 20560d513da266cad4dea146593910d25dd422a8. Upstream: D-Ogi/amdgpu-wddm @ 06ed42694ed640df2e4ab6edec6438e5b79edc15.

## Source audit
- patches/L2-39v5.patch already contains Bc250SharedSurfaceDecodeBareAllocation (48-byte GDI1 and 32-byte LB7A), Bc250SharedSurfaceLayoutFits (4096-byte rounding, exact pitch, zero and overflow rejection), and open_shared_surface integration. Provenance: 76a75c9 and 90dbaa05abd963764a096adab61da37bdc7c6251. This is inherited R2 code, not a newly verified hardware fix.
- descriptors.cpp create_heap checks c->lost() before creation and after failure. This is device-loss handling, NOT the MaxSRVHeapSize experiment. The latter is documented separately at 1afcac3c37cd12811df4321626e75e610a6e90f3; do not silently clamp requested DDI heap sizes.
- AGP branch 082ddea66a6add25e288591c6351b4dedcb901ec builds a separate dinput8.dll, not a driver-level fix. Not included.
- Resize, Alt+Enter, hotplug, multi-client stability and memory crashes remain unverified on 39v5 hardware. Do not claim resolved.

## Build
The isolated x86 workflow pins upstream and dependencies, builds release UMD, and uploads DLL and SHA256. It is not a complete signed driver installer. Do not mix tester.37 binaries with 39v5. No registry changes are made by this branch.

## Future ports
Recover exact known-good artifact SHA256, CI run, overlay commit and upstream SHA. Compare complete functional diff, not README or function names. Check patch application, x86/x64 contract tests, PE architecture and ABI. Test initial windowed rendering before resize, Alt+Enter, minimize/restore, projector hotplug, screenshots and multiple clients. Preserve rollback DLL and record results per build. Never declare success from compilation alone. Investigate present/adopt/fence paths if layout accepts but image remains black. Keep diagnostics bounded; avoid all-keyword DxgKrnl traces and unfiltered XML exports.
