# NAGI BC-250 L2

## 2026-12-13 · №41 Present

- 8b504183983913c9ec4a2e864cf410700248f903 у port/l2-39v5-consolidated збирає [кандидат з окремим контекстом](docs/fixes/12-window-present.md).
- 70eb71d5d8a4916156e93c23e7c457130ffb8136 і 2e004e7ff943ff3a6662ae5bee48abbc419fd8f5 у port/l2-39v5 додають тести маршруту, пулу, графічного інсталятора і відкату.
- Пакет GUI використовує точну DLL №41, окремий інсталятор, 3 вихідні патчі, звіт та контрольні суми. У ньому немає скрипту для реєстру.

## 2026-12-13 · перевірка Present

- У [журналі змін](docs/fixes/12-window-present.md) відокремлено успішне відкриття ресурсу від п'яти відмов GPU Present на адаптері.
- Додано вхідні дані 1296×834 і модель порівняння двох збірок із port/l2-39v5-consolidated. Зміни цієї перевірки не підміняють драйвер.
- fa8d021 додає самостійний тест вікна x86 з контролем кольорів та відповіддю користувача.

## 2026-12-13 · R2 · port/l2-39v5

- 20560d513da266cad4dea146593910d25dd422a8 повертає декодер BUILD27, перевірку сторінок BUILD30, тести та обмежені повідомлення про відкриття. Зміна create_heap з R1 збережена.
- 7ee845f250dc9099f203d8d1dc6a6e6ee4159209 додає відтворювані diff, інсталятор і тести шести версій.
- 9a5da8adde7f227e58bff6f80e18a16895e7a5ed додає повні тексти файлів і порівняння функцій.
- Пакування R2 прив’язує EXE до DLL за SHA256. Перевірку доповнено Present destination, п’ятьма відмовами та балансом ресурсів.
- [Докладний звіт](docs/R2/PORT.md). У користувача після встановлення R1 зображення у вікні не відновилося.

## R1

2026-12-13 | port/l2-39v5 | dc6e37f968166a14438b78dda9dc05c0f677162d | Descriptor loss checks. See docs/FIX_HISTORY.md and docs/CI.md.

## All earlier commits and file changes

```text
- 2026-11-09 61408b54c8e84cccc9f4b127cff1462c8a4dcc3c Add experimental GDI1 shared-surface compatibility patch

 patches/NAGI_GDI1_shared_open_fix.patch | 147 ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
 1 file changed, 147 insertions(+)
- 2026-11-09 de7dfe898d1a78fee90aa1293bcda7af54b767c3 Document experimental GDI1 patch and test status

 README.md | 33 +++++++++++++++++++++++++++++++++
 1 file changed, 33 insertions(+)
- 2026-11-09 abecf5251c3ecb782f4229bc4057efde55c62bf9 Add Windows MSVC CI for GDI1 shared-surface contract

 .github/workflows/gdi1-contract.yml | 52 ++++++++++++++++++++++++++++++++++++++++++++++++++++
 1 file changed, 52 insertions(+)
- 2026-11-09 19b0d82c73edb879566c829be6303d0a83f04086 Add upstream source import and Windows GDI1 test workflow

 .github/workflows/import-source.yml | 67 +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
 1 file changed, 67 insertions(+)
- 2026-11-09 ce743a72c16c38e23c27620266ece6e727a7ec1e Document source import branches and CI validation scope

 docs/SOURCE_IMPORT_AND_TEST.md | 31 +++++++++++++++++++++++++++++++
 1 file changed, 31 insertions(+)
- 2026-11-09 a1e7df9416fae2e681fe56968b093f33c5cb9408 Document upstream source import and current build validation

 README.md | 18 +++++++++---------
 1 file changed, 9 insertions(+), 9 deletions(-)
- 2026-11-09 6f1e7cc26d5e6a12c5bc0b30a5d7c3df346dc141 Fix unified diff hunk counts in GDI1 patch

 patches/NAGI_GDI1_shared_open_fix.patch | 4 ++--
 1 file changed, 2 insertions(+), 2 deletions(-)
- 2026-11-09 1123be860b594959065e3704946abe54e67299c4 Use a complete Git clone before mirroring upstream history

 .github/workflows/import-source.yml | 2 +-
 1 file changed, 1 insertion(+), 1 deletion(-)
- 2026-11-09 35170984bfa781f97a2ddf10aadef80d6be4996d Terminate unified diff with newline for Git parser

 patches/NAGI_GDI1_shared_open_fix.patch | 2 +-
 1 file changed, 1 insertion(+), 1 deletion(-)
- 2026-11-09 5f4c37d966d58543800bb53f292e6bb485a34a03 Import source snapshot without upstream workflow history

 .github/workflows/import-source.yml | 6 ++++++
 1 file changed, 6 insertions(+)
- 2026-11-09 5576462fa4f13ea12c9320bce2c3fba05e8b7937 Replace broken GDI1 patch with D3D9On12 bare-allocation fix

 patches/NAGI_GDI1_shared_open_fix.patch | 319 ++++++++++++++++++++++++++++++++++++++++----------------------
 1 file changed, 204 insertions(+), 115 deletions(-)
- 2026-11-09 dc75c1cdfc9a5ae25c58f50e49b52459ac8a3108 Keep verified decoder and UMD dispatch changes; defer unbuilt harness fixture

 patches/NAGI_GDI1_shared_open_fix.patch | 69 +--------------------------------------------------------------
 1 file changed, 1 insertion(+), 68 deletions(-)
- 2026-11-09 8d2b04129728a548a16efa009276379f9536e032 Add Windows x86/x64 build gate for BD-253 patch

 .github/workflows/bd253-build.yml | 70 +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
 1 file changed, 70 insertions(+)
- 2026-11-09 b1afcedfe22932b96105044b30dd01b0840b8b43 Fix GitHub Actions matrix expressions

 .github/workflows/bd253-build.yml | 8 ++++----
 1 file changed, 4 insertions(+), 4 deletions(-)
- 2026-11-09 813985573d98dbf5006574594d25a139940ab100 Fix patch hunk length for bare-allocation decoder

 patches/NAGI_GDI1_shared_open_fix.patch | 2 +-
 1 file changed, 1 insertion(+), 1 deletion(-)
- 2026-11-09 f993effaf62af163a725f16d73bdbe57578c9aa5 Remove obsolete import-source.yml workflow from experiment branch

 .github/workflows/import-source.yml | 73 -------------------------------------------------------------------
 1 file changed, 73 deletions(-)
- 2026-11-09 0585b023c234d8cec7c1b3d5aff8a60c3768e05f Remove obsolete gdi1-contract.yml workflow from experiment branch

 .github/workflows/gdi1-contract.yml | 52 ----------------------------------------------------
 1 file changed, 52 deletions(-)
- 2026-11-09 e95ae4148b40e002c058246396b5cbf66142be03 Terminate patch with required newline

 patches/NAGI_GDI1_shared_open_fix.patch | 2 +-
 1 file changed, 1 insertion(+), 1 deletion(-)
- 2026-11-09 805fefb3ddbc7ffb1c8b32359ade03fd9f8b89a4 Add real x86 D3D12 UMD build for BD-253

 .github/workflows/bd253-umd-x86.yml | 132 ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
 1 file changed, 132 insertions(+)
- 2026-11-09 9fc841f409c225f141497a939ebdc4a8516fd70f Make patch application failures fatal and recount hunks

 .github/workflows/bd253-build.yml | 10 ++++++++--
 1 file changed, 8 insertions(+), 2 deletions(-)
- 2026-11-09 ed9d428e8f5afabe8538828473ce87f4cbb01d65 Make patch application failures fatal and recount hunks

 .github/workflows/bd253-umd-x86.yml | 7 +++++--
 1 file changed, 5 insertions(+), 2 deletions(-)
- 2026-11-09 b7ae5e028ccbfbedf8edc99b7a67a9300f225506 Normalize Windows checkout line endings before applying source patch

 .github/workflows/bd253-build.yml | 10 ++++++++--
 1 file changed, 8 insertions(+), 2 deletions(-)
- 2026-11-09 a0e30bee9362f053134235ffde89df922984cd59 Normalize Windows checkout line endings before applying source patch

 .github/workflows/bd253-umd-x86.yml | 10 ++++++++--
 1 file changed, 8 insertions(+), 2 deletions(-)
- 2026-11-09 240af7bfbc330c05c797ae6598433f94d15951a8 Normalize pinned engine ABI header before its SHA-256 check

 .github/workflows/bd253-umd-x86.yml | 2 ++
 1 file changed, 2 insertions(+)
- 2026-11-09 61b3b6ae175211c0518a4a19a053cefb539bb203 Add reversible installer for the BD-253 x86 UMD test build

 tools/install-bd253-test-umd.ps1 | 89 ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
 1 file changed, 89 insertions(+)
- 2026-11-09 32f374c14d764ea53204313bb26b62a8fb8d4661 Document reversible BD-253 x86 UMD test install

 BD253-TEST-INSTALL.md | 31 +++++++++++++++++++++++++++++++
 1 file changed, 31 insertions(+)
- 2026-11-09 02c6ceef97266caf476e7c6c5e56b1a779f3c39d Install pinned LLVM toolchain required by native DXIL signature gate

 .github/workflows/bd253-umd-x86.yml | 27 +++++++++++++++++++++++++++
 1 file changed, 27 insertions(+)
- 2026-11-09 1371a5be7589fc22b6ea2bef76b8687b96cf1459 Cache pinned build toolchain and allow official LLVM archive window size

 .github/workflows/bd253-umd-x86.yml | 10 +++++++++-
 1 file changed, 9 insertions(+), 1 deletion(-)
- 2026-11-09 ec8aaf61fe237d87177c6d1793c0c247e7d98e3d Use official LLVM xz archive to avoid oversized Zstandard window

 .github/workflows/bd253-umd-x86.yml | 17 ++++++-----------
 1 file changed, 6 insertions(+), 11 deletions(-)
- 2026-11-09 0ead592d098d58250a7256e6970f47501ddbb66f Use supported MSVC mode for all CI gates and remove large LLVM download

 .github/workflows/bd253-umd-x86.yml | 64 +++++++++++++++++++++++++++++++++++++++++-----------------------
 1 file changed, 41 insertions(+), 23 deletions(-)
- 2026-11-09 970daae95edd595467f8f141eb60dc4ab5a7dc1a Persist SDK and WDK cache even when a build gate fails

 .github/workflows/bd253-umd-x86.yml | 3 ++-
 1 file changed, 2 insertions(+), 1 deletion(-)
- 2026-11-09 675442dbf2fb7c5a6aace5fc2e02ed9806cd48f3 Match LF line endings when forwarding MSVC to UMD host gates

 .github/workflows/bd253-umd-x86.yml | 4 ++--
 1 file changed, 2 insertions(+), 2 deletions(-)
- 2026-11-09 48194f3ed813747e3b71a9af324b9d3e81e74c0e Preserve source indentation in MSVC host-gate adapter

 .github/workflows/bd253-umd-x86.yml | 24 +++++++++++++-----------
 1 file changed, 13 insertions(+), 11 deletions(-)
- 2026-11-09 33047dd80e66ed3583ead57f665d3071e6e2e735 Correct indentation of the WDK include flags in MSVC gate

 .github/workflows/bd253-umd-x86.yml | 2 +-
 1 file changed, 1 insertion(+), 1 deletion(-)
- 2026-11-09 2353afc555c4e7ac017048aa9386a59c191c74a3 Normalize CRLF PowerShell build scripts before the CI-only MSVC override

 .github/workflows/bd253-umd-x86.yml | 6 ++++++
 1 file changed, 6 insertions(+)
- 2026-11-09 75593d26679e76f8622551048412792cbca5d038 Cancel stale UMD build runs when a corrected CI run is pushed

 .github/workflows/bd253-umd-x86.yml | 4 ++++
 1 file changed, 4 insertions(+)
- 2026-11-09 7f44129e7ce00ab85d432771f96d2d8cbe2dbfb4 Normalize PowerShell here-string line endings before matching build flags

 .github/workflows/bd253-umd-x86.yml | 4 ++--
 1 file changed, 2 insertions(+), 2 deletions(-)
- 2026-11-09 d935af3313699ab4e75a5e043fde316cdb6c9b3a Trim here-string line terminators without removing source indentation

 .github/workflows/bd253-umd-x86.yml | 4 ++--
 1 file changed, 2 insertions(+), 2 deletions(-)
- 2026-11-09 158af057daf4f4e5fcfa0cd999a22e6cd86ba371 Avoid PowerShell case-insensitive collision between compiler mode and executable path

 .github/workflows/bd253-umd-x86.yml | 6 +++---
 1 file changed, 3 insertions(+), 3 deletions(-)
- 2026-11-09 94d09aed134724124a125fbb3c810710a514dd85 Pass CompilerMode rather than executable variable to compiler resolver

 .github/workflows/bd253-umd-x86.yml | 2 +-
 1 file changed, 1 insertion(+), 1 deletion(-)
- 2026-11-09 38c0f6e347bbaeb0103767b4f63df66824a79739 Fetch the pinned x86 RADV Mesa host-contract header for the UMD build

 .github/workflows/bd253-umd-x86.yml | 14 ++++++++++++--
 1 file changed, 12 insertions(+), 2 deletions(-)
- 2026-11-09 57289e56121c98494d4ecad99291e7cd0c1546c3 Suppress MSVC constant-condition warning only in the unrelated FSR identity host test

 .github/workflows/bd253-umd-x86.yml | 1 +
 1 file changed, 1 insertion(+)
- 2026-11-09 e2c7ff70907cab0ffb113a50175b6611d1ac97f1 Locate dumpbin from the installed MSVC toolchain when validating the x86 UMD

 .github/workflows/bd253-umd-x86.yml | 9 ++++++++-
 1 file changed, 8 insertions(+), 1 deletion(-)
- 2026-11-09 0a56397742f64fb8847236f14f02a4a13ed4d6ea Package reversible BD-253 x86 UMD installer with build artifact

 .github/workflows/bd253-umd-x86.yml | 10 ++++++++++
 1 file changed, 10 insertions(+)
- 2026-11-09 fd0eb5984ebbe04d94db2a1cad5c4e2b1380ce8a Fix BD-253 installer registry enumeration

 tools/install-bd253-test-umd.ps1 | 90 +---------------------------------------------------------------------
 1 file changed, 1 insertion(+), 89 deletions(-)
- 2026-11-09 a342e025ba2b94a62ac71a076980e963ea4dd649 Fix BD-253 installer registry enumeration

 tools/install-bd253-test-umd.ps1 | 57 ++++++++++++++++++++++++++++++++++++++++++++++++++++++++-
 1 file changed, 56 insertions(+), 1 deletion(-)
- 2026-11-09 72b314c973f682e749bf856cd0824bfbbea6755f Build BD-253 UMD with exact tester.37 release toolchain

 .github/workflows/bd253-umd-x86.yml | 92 +++++++++++++++++++++----------------------------------------------
 1 file changed, 28 insertions(+), 64 deletions(-)
- 2026-11-09 3f8474335a183a486f5eeb9d6fb2fe7aa955c1ce Enforce release compiler and DLL sanity checks for BD-253

 .github/workflows/bd253-umd-x86.yml | 9 +++++++++
 1 file changed, 9 insertions(+)
- 2026-11-09 2fc686a055293ef7d285a691b08540949ecdfbf1 Extract pinned LLVM zstd archive with 7-Zip on Windows runners

 .github/workflows/bd253-umd-x86.yml | 17 ++++++++++++++---
 1 file changed, 14 insertions(+), 3 deletions(-)
- 2026-11-09 996f5cd930fe2501717af13c07770087ac1608ca Pin BD-253 engine headers to the upstream ABI revision

 .github/workflows/bd253-umd-x86.yml | 2 +-
 1 file changed, 1 insertion(+), 1 deletion(-)
- 2026-11-09 54179629d2d482a83d07947fac8b98a7c1a309ae Normalize pinned engine ABI header before BD-253 build

 .github/workflows/bd253-umd-x86.yml | 9 +++++++++
 1 file changed, 9 insertions(+)
- 2026-11-11 91b1701a50cafb7257e1195e3295c355449d801e Add x86 Lineage II AGP warning suppressor

 tools/l2-agp-warning-suppressor/CMakeLists.txt | 20 ++++++++++++++++++++
 1 file changed, 20 insertions(+)
- 2026-11-11 9e07b604bde35dffbf2ce4f3e18fe84e5e938251 Add x86 Lineage II AGP warning suppressor

 tools/l2-agp-warning-suppressor/src/agp_warning_hook.h | 2 ++
 1 file changed, 2 insertions(+)
- 2026-11-11 314e6c3a4d29514133afc74637018e1e49fd5b97 Add x86 Lineage II AGP warning suppressor

 tools/l2-agp-warning-suppressor/src/agp_warning_hook.cpp | 34 ++++++++++++++++++++++++++++++++++
 1 file changed, 34 insertions(+)
- 2026-11-11 1ebc1b3b173b4baaaacb0697e799c9f9b0dfbd5d Add x86 Lineage II AGP warning suppressor

 tools/l2-agp-warning-suppressor/src/proxy.cpp | 36 ++++++++++++++++++++++++++++++++++++
 1 file changed, 36 insertions(+)
- 2026-11-11 35b92097b43aaed2922b1c59883164f052164274 Add x86 Lineage II AGP warning suppressor

 tools/l2-agp-warning-suppressor/src/dllmain.cpp | 13 +++++++++++++
 1 file changed, 13 insertions(+)
- 2026-11-11 f1bbe2a2de05ce1e59c1267ac26116295c2b1490 Add x86 Lineage II AGP warning suppressor

 tools/l2-agp-warning-suppressor/src/exports.def | 8 ++++++++
 1 file changed, 8 insertions(+)
- 2026-11-11 ca21d65af531bfb148dc7a13207b60459d740611 Add x86 Lineage II AGP warning suppressor

 tools/l2-agp-warning-suppressor/README.md | 16 ++++++++++++++++
 1 file changed, 16 insertions(+)
- 2026-11-11 6bf43da8ead3f4bac1d3563e88bfd8376faa8810 Add x86 Lineage II AGP warning suppressor

 .github/workflows/build-l2-agp-warning-suppressor.yml | 34 ++++++++++++++++++++++++++++++++++
 1 file changed, 34 insertions(+)
- 2026-11-11 98f2fd5d0e1b5474e6ce2a15aa3b332677fe6a95 Fix x86 exports and simplify CI artifact build

 tools/l2-agp-warning-suppressor/src/exports.def | 12 ++++++------
 1 file changed, 6 insertions(+), 6 deletions(-)
- 2026-11-11 082ddea66a6add25e288591c6351b4dedcb901ec Fix x86 exports and simplify CI artifact build

 .github/workflows/build-l2-agp-warning-suppressor.yml | 10 ----------
 1 file changed, 10 deletions(-)
- 2026-11-11 d75c94bf06ea469adbf0a28a5c177fe2f902f732 Compare shared surface against page-rounded KMD allocation and log values

 patches/NAGI_GDI1_shared_open_fix.patch | 28 ++++++++++++++++++++++++++++
 1 file changed, 28 insertions(+)
- 2026-11-11 90dbaa05abd963764a096adab61da37bdc7c6251 Fix BD-253 page-rounded layout hunk location and correct diff counts

 patches/NAGI_GDI1_shared_open_fix.patch | 3 +--
 1 file changed, 1 insertion(+), 2 deletions(-)
- 2026-11-11 76a75c9c5aebc352d363bd92469fa934cfeddc98 Validate shared resize layouts and preserve refusal diagnostics

 .github/workflows/bd253-build.yml       |   3 +-
 .github/workflows/bd253-umd-x86.yml     |   3 +-
 docs/resize-layout-test.md              |  67 ++++++++++++++++++++++++++++++
 patches/NAGI_GDI1_shared_open_fix.patch | 140 ++++++++++++++++++++++++++++++++++++++++++++++++++++++--------
 4 files changed, 194 insertions(+), 19 deletions(-)
- 2026-11-11 100d1d64d0ca76373fb21dfcc0db6a8d85739ec8 Install test UMD with external verified backups and backup-mode copy

 .github/workflows/bd253-installer-test.yml |  21 ++++++++++++
 tools/install-bd253-test-umd.ps1           | 109 +++++++++++++++++++++++++++++++++++++++++++++++++----------
 tools/test-bd253-installer.ps1             |  78 ++++++++++++++++++++++++++++++++++++++++++
 3 files changed, 191 insertions(+), 17 deletions(-)
- 2026-11-11 5095fecd6e39279e608aee3cee9cef6213a4d8b3 Include change-time-only files in backup-mode replacement

 tools/install-bd253-test-umd.ps1 | 2 +-
 1 file changed, 1 insertion(+), 1 deletion(-)
- 2026-11-12 be3be2a8562f5f08f8a5ed494f62d65bf43a3600 Add L2 D3D12 command list failure diagnostics on resize baseline

 .github/workflows/bd253-umd-x86.yml |  13 ++++-
 docs/l2-hangdiag-20261112.md        |  21 ++++++++
 patches/BC250_L2_HANGDIAG.patch     | 172 ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
 3 files changed, 204 insertions(+), 2 deletions(-)
- 2026-11-14 e366a897aac92cbf069c7cfab6bcf4a5e6d70b64 Fix diagnostic patch by adding unified diff context

 patches/BC250_L2_HANGDIAG.patch | 8 +++++++-
 1 file changed, 7 insertions(+), 1 deletion(-)
- 2026-11-14 62747667942c1d5959c1186323d4a915cba0b09c Route BC250 HANGDIAG into bounded release DebugView sink; trace descriptor heap failures

 .github/workflows/bd253-umd-x86.yml |   3 +-
 patches/BC250_L2_HANGDIAG.patch     | 116 ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++----
 2 files changed, 111 insertions(+), 8 deletions(-)
- 2026-11-14 cb0bdb519140f27117ab651a64971c50eabba740 Fix diff indentation in HANGDIAG context and descriptor hunks

 patches/BC250_L2_HANGDIAG.patch | 8 ++++----
 1 file changed, 4 insertions(+), 4 deletions(-)
- 2026-11-14 3fa2e3087eb706caa8afbd51f8d0787eb1b13a99 diag: track 1M shader-visible descriptor heap lifetime and failure counts

 patches/BC250_L2_HANGDIAG.patch | 65 ++++++++++++++++++++++++++++++++++++++++++++++++++++++++---------
 1 file changed, 56 insertions(+), 9 deletions(-)
- 2026-11-14 e3642827ec024ea8e2125522cf33ebe25b2ed5dd ci: build heap lifetime diagnostics for BC250 x86 UMD

 .github/workflows/bd253-umd-x86.yml | 1 +
 1 file changed, 1 insertion(+)
- 2026-11-14 d85cead6d7ea5203ebe435f6b38fb116cf9409ba docs: capture two L2 E_OUTOFMEMORY reproductions and discriminating evidence

 docs/l2-gpu-memory-failures-20261114.md | 31 +++++++++++++++++++++++++++++++
 1 file changed, 31 insertions(+)
- 2026-11-14 8aebed3248982eed2951e529c84dfda53bd268f0 Preserve descriptor device loss and trace allocation failure stages

 .github/workflows/bd253-umd-x86.yml    |  50 +++++++++--
 docs/ALLOCATION-DIAG-V2.md             |  79 ++++++++++++++++
 patches/BC250_ALLOCATION_DIAG_V2.patch | 309 +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
 tools/test-allocdiag-policy.cpp        |  40 +++++++++
 4 files changed, 469 insertions(+), 9 deletions(-)
- 2026-11-15 fda2861ce27b5811430da5519417df0b8ef9cc4f Install allocdiag with verified desktop backup and backup-mode copy

 .github/workflows/bd253-installer-test.yml |  21 +++++++++++
 tools/install-bd253-test-umd.ps1           | 113 ++++++++++++++++++++++++++++++++++++++++++++++++++---------
 tools/test-bd253-installer.ps1             |  78 +++++++++++++++++++++++++++++++++++++++++
 3 files changed, 195 insertions(+), 17 deletions(-)
- 2026-11-15 64ff91454bbbe2b898577fa41bfa98577e478b4d Normalize successful installer exit and package verified DLL

 .github/workflows/bd253-installer-test.yml | 23 +++++++++++++++++++++++
 tools/install-bd253-test-umd.ps1           |  1 +
 tools/test-bd253-installer.ps1             |  1 +
 3 files changed, 25 insertions(+)
- 2026-11-15 1afcac3c37cd12811df4321626e75e610a6e90f3 Add reversible 32-bit D3D9On12 descriptor heap size experiment

 .github/workflows/bc250-heap-limit.yml |  32 +++++++++++++++++++
 docs/SMALL-DESCRIPTOR-HEAPS.md         |  26 ++++++++++++++++
 tools/set-bc250-heap-limit.ps1         | 105 +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
 tools/test-bc250-heap-limit.ps1        |  40 ++++++++++++++++++++++++
 4 files changed, 203 insertions(+)
```

## Port branch

- 2026-12-13 dc6e37f968166a14438b78dda9dc05c0f677162d. Два контрольні пункти втрати пристрою та переведення Windows x86 CI на нові ревізії заголовків.
- 2026-12-13 6c5e8f8e9a86b35611ea359635dd8a78494c0e9e. Історія, SHA256 артефактів, перевірки контракту x86/x64, відновлення скрипта 65536.
- 2026-12-13 7da991020d37dfe0ca064327d8e5a820ad398e21. INSTALL.cmd та ROLLBACK.cmd, окрема директорія резервних копій, випробування реєстру, вихідний файл descriptors.cpp і 11 документів про виправлення.
- 2026-12-13 5b932cea50e299c2096dc62240cc1ab140bc5704. Окреме тестове встановлення та повернення UMD, хеші залежностей, тести копіювання, підготовка GitHub Actions артефакту.
