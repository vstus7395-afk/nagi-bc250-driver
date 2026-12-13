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

## BC250(5).log: runtime result on build 40, 2026-12-13

The fresh DebugView Win32 capture is 60,470 bytes and 368 physical lines. Its L2 process is PID 2736. The first D3D12 settings line occurs at 17.00191879 s; the process is still making shared texture requests at 69.65850067 s. The user reports a black/white window, despite the exact build 40 hash having been verified at its loaded module path.

- DebugView record 96, and again 321: BC250-ALLOCDIAG descriptor_heap_large_ok type=0 count=65536 live=1. This confirms successful small shader-visible heap creation, not global freedom from OOM.
- Record 322 at 22.05409622 s: new shareable linear format 88 source-sized texture, 1280x785, pitch 5120, backing 4034560.
- Record 326 at 22.06129837 s: L2-R2 shared open: layout accepted (page rounding) for 1296x834 format 87: engine pitch 5376, backing 4497408; record pitch 5376, logical bytes 4494336, page-rounded allocation 4497408, memory 4483584, alignment 256.
- Record 327 at 22.06196785 s: L2-R2 open OK bare=1 1296x834 pitch=5376 logical=4494336 backing=4497408. This success is emitted after adoption, heap creation and image placement. This is the decisive evidence that the observed bare open is not the remaining refusal.
- Records 330-349 and 353-372: continued shareable texture creates/retries, mostly format 87, including another source-sized format 88 texture at 67.84504700 s. These are informational retry lines, not failures. The log does not timestamp the actual image transitions.
- No explicit OpenHeapAndResource refusal, failed memory allocation, device-removal or present-copy refusal appears in this captured interval. CheckFormatSupport format 89 E_FAIL is a format capability probe, not by itself a rendering failure.

The alignment 256 in record 326 matters: adopt_import clamps it to 4096, so PagingDomain::map's newer 4096 placement threshold does not trigger an extra aligned reservation for this observed successful open. Do not revert the VA safety rules.

Further exact upstream comparison: driver/umd/d3d12/native-tables.cpp (including present_outputs/present), native-queue-ddi.cpp, queue-engine.cpp, hosted-queue.cpp, present-copy.h and present-copy-sync.h are byte-identical between ec5326029afdc7950a2068ed5eece46a965b4eed and 06ed42694ed640df2e4ab6edec6438e5b79edc15. The differing engine/ICD, resource creation policies and KMD still matter. The D3D12 release shell's present_outputs detail is trace-gated, so absence of those lines is not evidence of no presents. BD-408 enables X-format 88/93 as linear resources over the A-format storage row; this is a candidate difference, not proof of an alpha or copy defect. The log does not identify the actual source resource or the KMD return.

Next discriminating test: use the existing installed CLI, from HKLM:\SOFTWARE\amdgpu-wddm\Release InstallRoot + tools\bc250kmd_cli.exe, command "log summary only". Take a baseline with L2 closed and a second snapshot while the black window is active. Compare aggregate GPU Present calls/records/refused, submits/rejected/failed, errors parameter/handle/color/other, snapshot refusals and contextless counts. The CLI summary is an on-demand KMD escape and can briefly stall GPU scheduling, not a continuous trace or registry write. Some detailed parameter counters are lab-only. If counters advance without a refusal, this alone cannot prove the pixels were produced or displayed, and the next instrumented candidate would need bounded per-process source/destination/present-stage tracing, rather than another blind decoder or VA modification.
