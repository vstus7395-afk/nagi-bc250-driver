# BC-250 — NAGI tester.39v5 / Lineage II High Five: consolidated

**Статус:** кандидат для перевірки на реальному BC-250. Компіляція, офлайн-тести та перевірка гри — різні етапи. Не називати виправлення підтвердженим, поки користувач не перевірить віконний режим.

## Точна база та порядок застосування

- Upstream D-Ogi/amdgpu-wddm: `06ed42694ed640df2e4ab6edec6438e5b79edc15` (0.7.216.117-tester.39v5).
- Вихідний overlay: `20560d513da266cad4dea146593910d25dd422a8` (R2).
- Ця гілка не змінює main чи port/l2-39v5.
- Спочатку `git apply --check patches/L2-39v5.patch`, потім apply; після нього аналогічно `patches/L2-39v5-extra.patch` (шляхи до patch відносно overlay). Другий патч створений за точними контекстами вже пропатченого upstream. Третім застосовується `patches/L2-39v5-present.patch` — кандидат виправлення віконного Present.
- Залежності та компілятор зафіксовані у .github/workflows/bd253-umd-x86.yml. Заміна тільки x86 UMD, не повний пакет KMD/VKD3D/RADV. Не змішувати DLL tester.37 і tester.39v5.

## Що саме перенесено

| Зміна | Файл / функція | Джерело | Статус |
|---|---|---|---|
| Bare allocation, 48-byte GDI1 та 32-byte LB7A | driver/contract/bc250_shared_surface.h: Bc250SharedSurfaceDecodeBareAllocation; resources.cpp: open_shared_surface | BD-253 BUILD27; стара гілка try/d3d9on12-bare-allocation; точний історичний diff docs/R2/tester37-build27.diff у коміті 7ee845f250dc9099f203d8d1dc6a6e6ee4159209 | успадковано з R2; tester.37 працював за повідомленням користувача; 39v5 не підтверджений на GPU |
| Округлення logical Size до фізичних 4096-byte сторінок для обох linear record forms | Bc250SharedSurfaceLayoutFits; open_shared_surface | BUILD29 90dbaa05abd963764a096adab61da37bdc7c6251; BUILD30 76a75c9c5aebc352d363bd92469fa934cfeddc98 | успадковано R2, збережені точний pitch, відмова при нульових/переповнених розмірах |
| Обробка вже втраченого пристрою | descriptors.cpp: create_heap | ALLOCDIAG v2 64ff91454bbbe2b898577fa41bfa98577e478b4d | успадковано; не перетворює звичайний OOM на device lost |
| Обмежені логи Close/Reset | commands.cpp: close_list, reset_list | HANGDIAG cb0bdb519140f27117ab651a64971c50eabba740 | перенесено у extra.patch без зміни порядку команд, replay, fence і PoolTagScope |
| Діагностика створення/знищення великих heaps | descriptors.cpp: create_heap/destroy_heap | HEAP-LIFETIME d85cead6d7ea5203ebe435f6b38fb116cf9409ba | перенесено з урахуванням capture_internal_allocations 39v5; лічильники DDI-об'єктів, не фізична VRAM |
| ALLOCDIAG v2: незалежні квоти та CPU VA snapshot | allocation-diag-policy.h, allocation-diag.h, resources.cpp, ddi-modern-core.h, hosted-dispatch.cpp | 64ff91454bbbe2b898577fa41bfa98577e478b4d | перенесено основні спостереження; hosted stage/raw HRESULT, без старих додаткових полів map/trim та без повної кореляції modern CORE |
| MaxSRVHeapSize 65536 | tools/consolidated/set-bc250-heap-limit.ps1 | 1afcac3c37cd12811df4321626e75e610a6e90f3 | окремий добровільний експеримент, не запускається інсталятором |
| AGP warning | feature/l2-agp-warning-only @ 082ddea66a6add25e288591c6351b4dedcb901ec | окремий dinput8.dll | не включено: це клієнтський proxy, а не виправлення драйвера |

Не знайдено окремих підтверджених функціональних патчів у доступних гілках для hotplug проєктора, screenshot, багатоклієнтних збоїв та всіх випадків OOM. Не видавати спостереження або документацію за фікси. Наявність фіксів BD-253/розміру сторінок в R2 перевірена за кодом; новий extra.patch переносить діагностичні зміни, а не вигадує ще один недоведений спосіб відкриття поверхні.

## Чому чорне вікно та OOM — окремі проблеми

- Чорне вікно: попередні OpenHeapAndResource відмови через bare record або layout; 39v5 має нову диспетчеризацію S26R, cross-adapter GDI 7/8, BC2A, E26R. Не видаляти ці маршрути. Перевіряти повний шлях decode → layout → adopt → engine heap → placement → present. Успішна перевірка layout не підтверджує успішне відображення.
- OOM: у попередніх логах 44 невдалі запити 64 262 272 байт (~61.3 MiB) за ~18 мс, а в іншому випадку 73 CreateHeapAndResource failures. Це не доводить витік або фактичне виділення всіх 44 heaps. Не обрізати desc.NumDescriptors після того, як runtime запросив heap: це порушує DDI-контракт.
- Окремий параметр D3D9On12 MaxSRVHeapSize=65536 зменшує запит runtime. За попереднім розрахунком один heap ~4.25 MiB, не загальна пам'ять процесу. Параметр впливає на всі нові 32-бітні D3D9On12 процеси, а не лише L2; може збільшити частоту rollover.

## Пакет та встановлення

Після успішного CI завантажити artifact `L2-39v5-consolidated-install-x86` із відповідного run. Розпакувати весь ZIP. Закрити всі L2 і програми, які використовують x86 D3D12, запустити Setup.exe. Варіант 1 — інсталяція, 2 — повернути попередню DLL з резервної копії, 3 — повернути оригінальну stock DLL за відомим SHA256, якщо резервна копія є. Інсталятор перевіряє зареєстрований DriverStore шлях та хеші сусідніх 39v5 DLL, не змінює реєстр, ACL, testsigning чи інші параметри Windows. Для невідомої модифікації цієї версії потрібне окреме Y-підтвердження; резервна копія створюється до заміни. Пакет містить тестову непідписану DLL; Windows може відмовитися її завантажити. Не обходити політики захисту автоматично.

Пам'ять: окремий файл set-bc250-heap-limit.ps1 запускати лише свідомо, від адміністратора, після закриття L2. -Rollback відновлює попереднє значення (включно з відсутністю). Якщо 65536 уже встановлено, скрипт не створює нову копію. Після перезапуску гри в DebugView перевірити descriptor_heap_large_ok count=65536. Не змішувати A/B перевірку heap з іншими змінами.

## Тести і подальша робота

1. CI: обидва patch --check, shared-surface contract x86/x64, quota/loss policy x86/x64, offline installer tests, heap settings tests в тимчасовому HKCU ключі, release x86 compile, PE machine 0x14c, version, SHA256. Ніяких змін до реального DriverStore під час тестів.
2. Спочатку запустити L2 в звичайному вікні. Не починати з Alt+Enter, якщо картинка чорна. Перевірити фактичний завантажений шлях DLL (Setup показує loaded module path і hash файлу на диску), порівняти hash зі SHA256.txt. Disk hash не доводить, що старий процес не тримає попереднє відображення DLL.
3. Окремо перевірити горизонтальний/вертикальний resize, Alt+Enter, minimize/restore, hotplug проєктора, screenshot, кілька клієнтів, довгу сесію. Записати результати по кожному тесту.
4. Якщо чорне вікно лишилося: не замінювати округлення навмання; зібрати короткий DebugView фрагмент OpenHeapAndResource, L2-R2 shared open, BC250-ALLOCDIAG. Якщо layout та placement успішні — порівняти present/copy/retirement між tester.37 і 39v5 включно з RADV/VKD3D, DWM і KMD. Не послаблювати pitch/size checks і не вимикати fences.
5. Якщо OOM лишився: перевірити count, live/made/freed/peak, hosted stage/raw HRESULT, CPU VA snapshot; не трактувати лічильники DDI як resident memory. Потрібні Vulkan memory budget/VkResult, якщо hosted callback не відмовляв. Не вмикати усі DxgKrnl keywords і не експортувати величезний ETL у XML без фільтрів.
6. Наступний порт починати з точної пари upstream commit + overlay commit + CI run + SHA256 реально перевіреної DLL. Зберігати functional diff, список змінених функцій, журнал runtime-тестів і rollback. Перевіряти еквівалентність шляхів, а не лише назви функцій чи release notes.

## Історія цієї гілки

- 20560d5 — успадковані R2 BD-253 та page rounding.
- 65867faca37d2cf9a87271ac2f49bf40e05872a7 — додано extra.patch; його контексти звірено зі справжніми файлами pinned 39v5 після R2.
- 8b25dc45, 99c3ef05 — збережено попередній експеримент MaxSRVHeapSize і тест.
- 1abb0a66 — тест ALLOCDIAG policy.
- 55910585, 65077755 — інсталятор, перевірка хешів, резервна копія та відкат.
- Результати фактичної компіляції дивитися в GitHub Actions; runtime-тест потребує BC-250. Не вважати цей README підтвердженням успіху.

## Новий кандидат: L2 Present (13.12.2026)

Build 40: встановлений SHA256 підтверджено, bare open та Descriptor Heap 65536 успішні, але вікно чорне/біле. KMD зафіксував 2557 відмов STATUS_INVALID_PARAMETER із 2591 GPU Present (98,69%); за 5,052 с додалося 5/5 відмов. Це лічильники всього адаптера, не FPS L2. Точну перевірку KMD release не повідомляє.

Кандидат `L2-39v5-present.patch`: BD-408 дозволив спільні лінійні ресурси X8 88/93, а старий present_source може вибрати прямий шлях на UMD-контексті, який WddmBuildGpuPresent відхиляє. Лише для L2.exe і віконного Blt (Blt && !Flip) повертаємо успішний direct allocation на наявний шлях BD-133 зі своїм Present-контекстом, GPU-копією та наявними fences. Flip, усі інші процеси, KMD, реєстр та правила виділення пам'яті не змінюємо. Точний причинний зв'язок поки не підтверджений на GPU. Тести додають випадки успішного forced copy, відмови copy і незмінності Flip. Логи DebugView L2-PRESENT обмежені першими 8 Blt і 8 інших Present. Очікуване підтвердження: stage=6 hr=00000000 direct_blt_bypassed=1 added_gpu_work=1 separate_context=1. Зайва копія може збільшити навантаження та пам'ять; перевірити resize, Alt+Enter і кілька клієнтів. Повний аналіз у docs/39v5-black-window-followup.md.

Коміти: 32c832e — патч маршруту; b903443 — виправлення кінця рядка логу; 4f174aa — детальний аналіз. Успішне складання не є доказом усунення чорного вікна.
