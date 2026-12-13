# 2026-12-13: 39v5 black/white window follow-up

## Observations and evidence
The user reports that Lineage II still has a black or white window. The consolidated build 61d26de841c80cd6dae8b6431c3a5e383d5cd580 completed successfully (Actions 49046408115); successful CI is not GPU validation. The earlier R2 installer was reported to print "PID 6984 no x86 UMD seen". That installer checks only the literal filename amdgpu_wddm_d3d1232.dll, so the line does not prove that no UMD was loaded. Establish the actual loaded modules and file hashes first. No fresh 39v5 DebugView refusal/present trace is available for this analysis.

## Exact source comparison
Upstream tester.37: ec5326029afdc7950a2068ed5eece46a965b4eed.
Upstream tester.39v5: 06ed42694ed640df2e4ab6edec6438e5b79edc15.
GitHub compare reports 1255 commits between these revisions. This is not merely a BD-253 decoder difference.

In driver/umd/d3d12/engine-ddi/resources.cpp, the bodies of adopt_memory, linear_desc, the 4-argument query_linear_surface, place_linear_at, linear_surface_allocation, present_allocation, present_destination_allocation, make_present_copy, make_present_copy_either, present_copy_allocation, present_copy_list_mark, present_copy_slots, present_copy_surface_format, present_destination_format and release_present_copy were compared; the checked bodies are identical upstream. The complete present-copy.h is also identical. This does not prove the same behavior of callees, input records, engine/ICD binaries or KMD.

open_shared_surface from adopt through placement is essentially the same apart from the extra construct_resource parameters in 39v5. The new dispatcher handles S26R, cross-adapter GDI 7/8, BC2A, E26R before the legacy linear route. Its dispatch through the adoption boundary was already tested in the R2 branch. The 39v5 stock BD-408 decoder itself accepts the same bare forms as the old overlay; our R2 overlay also preserves the old page-rounding rule for both linear record forms.

## Material differences (not established root causes)
- driver/umd/d3d12/heap-import.cpp: RuntimeHeapImports::adopt now delegates to adopt_import. Linear surface memory type selection remains device-local. 39v5 requests paging_.map(..., alignment, PagingDomain::kPage) rather than paging_.map(..., alignment). The map implementation in paging.h reserves a GPU VA range when alignment exceeds the supplied placement granularity. Old threshold 65536, new threshold 4096 for adopted surfaces. Other conditions and the request's actual MemoryAlignment determine whether this path is taken.
- BD-436 introduced the bounded hosted GPU VA window and importable range validation (driver/contract/bc250_hosted_va.h). Its documentation explains RADV's bit-46 PRT conflict. Do not remove these checks or blindly restore unrestricted mapping.
- KMD wddm.c: ordinary legacy GDI surface allocations are page-sized but do not promise a 64 KiB alignment. BD-373 explicitly documents a borrowed buffer observed at a 4 KiB VA. Therefore changing all adopted linear resources to the old 64 KiB placement assumption without evidence is not a justified fix.
- New shared X-format support BD-408 and shared resource dispatch are upstream changes. Do not roll them back or mix tester.37 and tester.39v5 binaries.
- The full present path additionally depends on the installed matching RADV, VKD3D, KMD and compositor; identical UMD functions cannot rule out those regressions.

## Next discriminating evidence (read-only)
With one black/white L2 window open, list the actual loaded graphics modules, their paths and product versions. Use 64-bit PowerShell; do not change Windows settings. If access is denied, elevate the read-only command. This distinguishes the expected 39v5 module from another driver path, software fallback or failed load. The R2 installer check was filename-specific.

```powershell
Get-Process -Name L2 | ForEach-Object { $_.Modules | Where-Object { $_.ModuleName -match 'd3d|dxgi|amdgpu|vkd3d|radv|dinput|vulkan' } | Select-Object ModuleName,FileName,@{N='Version';E={$_.FileVersionInfo.ProductVersion}} } | Format-List
```

If the expected patched UMD is loaded, capture a short targeted DebugView log including OpenHeapAndResource, L2-R2 shared open, heap import open failures and present failure. If the first failure names map/address/reservation, fix that path without removing VA bounds; if it names engine placement, compare engine/ICD calls; if open succeeds and Present is empty, examine KMD/DWM destination/copy and synchronization. Do not add another guessed driver binary before identifying the failing stage.

## Runtime identity confirmed, 2026-12-13
The user's 32-bit PowerShell module enumeration shows system d3d9.dll, d3d9on12.dll, d3d12.dll, D3D12Core.dll, amdgpu_wddm_d3d1232.dll, amdgpu_wddm_vkd3d32.dll and amdgpu_wddm_radv_d3d1232.dll. All three AMD modules are in the same registered wow64/d3d12 package. The earlier empty module enumeration from 64-bit PowerShell was misleading. The on-disk UMD hash is 45AAA015D1993748914F5ABD8284EF09E3B5180ADCE523F80F520909467CDCC2, exactly matching run 49046408115 job 150864829428 (artifact 16647034462). Thus the patch is installed on disk at the loaded module's path; if L2 was started after installation, it is the tested binary. The black/white window still occurs. A game-local d3d9.dll is also loaded alongside the system DLL; its role is unverified. Do not remove it on this evidence.

The dependency pins also changed: VKD3D 507890134f8e3e1313d45f03c6bbe7ddde8bda7a -> f76dbd779f1f277bbd77b0d9b1ba086572e8318d (177 commits); Mesa 68fc203599c1ce0b7143fee6e41f9a552b2dacf9 -> 86ed333ed2978f778c4e09725a9eea8804615da1 (3485 commits). A single UMD transplant cannot establish equivalence of the entire rendering stack. The 39v5 RuntimeHeapImports::adopt wrapper already emits a release-mode refusal with ImportStage and raw status. Capture a fresh launch with DebugView Win32 output for a few seconds, without ETW or registry changes. Distinguish a refused OpenHeapAndResource or import/open stage from a successful shared open followed by failed/empty presentation. Do not infer the failing stage from the disk hash alone.
