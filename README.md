# NAGI BC-250 · Lineage II High Five · 39v5 · тест №41

[Завантажити NAGI-39v5-L2-B41-Present.zip](https://github.com/vstus7395-afk/nagi-bc250-driver/actions/runs/49096749553/artifacts/16669261172) · [перевірка й пакування](https://github.com/vstus7395-afk/nagi-bc250-driver/actions/runs/49096749553). Експериментальна версія. Успішність у грі ще не підтверджена. GitHub може вимагати вхід. SHA256 архіву `dfe661ffe13fdfd95bee5b5c3caba12bec7ff3826bbdb4ef96731fed726e7b73`.

## №41 Present · графічна версія

[Інструкція та відкат](tools/present41/README.txt) · [код інсталятора](tools/present41/Setup.cs) · [третій патч](https://github.com/vstus7395-afk/nagi-bc250-driver/blob/8b504183983913c9ec4a2e864cf410700248f903/patches/L2-39v5-present.patch). Потрібна встановлена **0.7.216.117-tester.39v5**. Пакет змінює одну системну x86 DLL. Її використовують усі 32-бітні D3D12-програми. Умову для Blt застосовано тільки до процесів з іменем L2.exe. DLL та інсталятор непідписані. Windows може їх відхилити. Можливі нові збої. Перевірки гри на обладнанні немає.

Закрити клієнти та інші x86 D3D12-програми. В окремій розпакованій папці відкрити **BC250-41.exe**. Перевірити версію на диску. Для переходу з №40 чи stock є кнопка «Встановити №41» з окремим підтвердженням. Для скасування використати «Повернути попередню DLL» з перевіреною резервною копією. «Відновити штатну 39v5» шукає оригінал за хешем. Без копії цей спосіб недоступний. Не вимикати захист Windows. Під час нестабільної роботи робочого столу не випробовувати нову DLL.

SHA256 amdgpu_wddm_d3d1232.dll `53fa8313bea36dd9226e83be1dd5f92bd6aa5269d6f14a48e02eba6924781809`

## Оновлення 13 грудня · віконний Present

R1, R2 та консолідована збірка №40 не відновили зображення у вікні за повідомленнями власника. Новий журнал показує успішне відкриття bare 1296×834 і виділення heap по 65 536. Окремі загальні лічильники KMD показали 5 нових відмов GPU Present із STATUS_INVALID_PARAMETER за приблизно 5 секунд. Процес і точна перевірка не вказані.

[Розбір функцій та порівняння №40 і №41](docs/fixes/12-window-present.md) · [Код №41 в окремій гілці](https://github.com/vstus7395-afk/nagi-bc250-driver/tree/8b504183983913c9ec4a2e864cf410700248f903) · [Окремий тест без встановлення](tools/windowcheck/README.txt). У №41 змінився вибір контексту тільки для Blt без Flip у процесі з ім'ям L2.exe. Підтвердження з BC-250 поки немає. Гілка port/l2-39v5 містить додаткові тести та документацію. Архіви R2 нижче належать до попередньої спроби.

## R2 призупинено для встановлення · 13.12.2026

Після переходу з R1 на R2 власник повідомив про GetRenderTarget failed (D3DERR_INVALIDCALL) у Lobby01. Незалежний хеш на диску перед одним із відкатів підтвердив R2, а після нього штатну DLL 4 278 200 байтів з SHA256 `ad1e71c9ebd67e9e66551cb23af69ea3a9cabde906f77da65e199f775aa14efa`. Це не ідентифікує завантажений образ під час кожного збою. Панель NAGI тоді повідомляла про малювання робочого столу процесором. Під час нового запису робочий стіл уже плавний. Не встановлювати R2 для повторення збою. [Архівний опис відновлення](tools/recover/README.txt).

## Архів R2 для аналізу

SHA256 ZIP `9372ad8735a65ba8aa6593db902562468b9abb77dc55c00e92cd93eb3b7ef684`

**SHA256 DLL R2** `ec256600b0654c20d62a306a7274502c547b58b43d6c328966b5d782c4b98e4a`

**Для встановленого NAGI 0.7.216.117-tester.39v5, Windows 11 x64, клієнт L2 x86 через D3D9On12.** У ZIP один оновлений модуль драйвера WoW64. Він замінює штатний x86 D3D12 UMD або попередній R1. Решта компонентів залишаються від 39v5. Виправлення перевірене в грі на tester.37. За повідомленням власника, після встановлення R2 вікно залишалось чорним.

<details>
<summary>Попередня інструкція R2, встановлення призупинено</summary>


1. Закрийте всі L2 та інші 32-бітні ігри. Розпакуйте **весь ZIP** в окрему папку.
2. Відкрийте **INSTALL-R2.exe**, підтвердьте запит Windows на права адміністратора. Для встановленої версії з хешем 1a5442… очікуйте напису `Current: 39v5 R1`.
3. Натисніть **1**. Дочекайтеся `OK: 39v5 R2` з SHA256. Заново запустіть L2 у вікні. Якщо вже стоїть R2, файл повторно не копіюється.

Потрібен лише цей EXE. Команди PowerShell, зміни політик Windows, редагування реєстру й файлів гри не потрібні. Збережене раніше налаштування 65536 залишається як є. Старі CMD/PS1 в Git належать до попередніх версій, до ZIP R2 вони не входять.

**Ризик.** EXE і новий UMD не підписані. Зміниться файл у DriverStore для всіх 32-бітних програм, що використовують цей драйвер D3D12. Нова DLL не відповідає старому каталогу підписів. Windows може відхилити завантаження. Якщо Windows блокує файл, зупиніться без зміни захисту. Оновлення драйвера може повернути оригінальну DLL.

</details>

## Відкат

Закрийте гру, відкрийте той самий EXE. **2** повертає DLL, що стояла до R2, з останньої відповідної копії. Якщо там був R1, повернеться R1. **3** шукає оригінал 39v5 за SHA256 серед копій R2 і R1. Інша клавіша завершує роботу без заміни. Каталоги копій на робочому столі — `BC250-39v5-R2-backups` та `BC250-39v5-UMD-backups`. Не видаляйте їх. Для повернення штатної DLL за відсутності копії потрібне відновлення оригінального пакета.

Інсталятор лише читає UserModeDriverNameWow, перевіряє однозначність шляху bc250kmd.inf, комплект сусідніх DLL при встановленні й SHA256 вхідного файла. Копіює після збереження перевіреної копії, перевіряє результат та намагається відновити попередній файл при помилці. Якщо L2 запущена, показує доступний шлях модуля й хеш файла на диску та блокує зміну. Хеш на диску не підтверджує вміст уже завантажених сторінок процесу.

## Що перенесено

|Проблема|Джерело|Рішення R2|Межа перевірки|
|---|---|---|---|
|Звук є, чорне або біле вікно|[BUILD27](https://github.com/vstus7395-afk/nagi-bc250-driver/commit/54179629d2d482a83d07947fac8b98a7c1a309ae) від 09.11|Відновлено Bc250SharedSurfaceDecodeBareAllocation і виклик для нульового розміру даних ресурсу|Повний збіг тексту декодера. На tester.37 зображення з’явилося. R2 не усунула симптом|
|Зависання resize|[BUILD30](https://github.com/vstus7395-afk/nagi-bc250-driver/commit/76a75c9c5aebc352d363bd92469fa934cfeddc98)|Bc250SharedSurfaceLayoutFits для bare і звичайних пар E26R/LB7A|У старій версії після покращення ще траплялося зависання|
|Повтор створення heap після втрати пристрою|[BUILD36](https://github.com/vstus7395-afk/nagi-bc250-driver/commit/8aebed3248982eed2951e529c84dfda53bd268f0) → dc6e37f9|Збережено перевірки c->lost() до виклику та після невдачі. Справжній OOM повертається далі|24 сценарії з моделлю пристрою. Відновлення сесії після DEVICELOST не доведено|
|8007000E при Lock і CreateOffscreenPlainSurface|[1afcac3c](https://github.com/vstus7395-afk/nagi-bc250-driver/commit/1afcac3c37cd12811df4321626e75e610a6e90f3)|Діє наявне налаштування D3D9On12, R2 його не читає й не змінює|За повідомленням власника, кріти зникли після 65536. Розмір heap не підмінено всередині драйвера|
|Alt+Enter, згортання, закриття сусіднього клієнта, артефакти|HANGDIAG, HEAP-LIFETIME, ALLOCDIAG|Збережено робочі частини відкриття й звільнення. Суцільне діагностичне логування вилучене з порту|Окремого доведеного виправлення кожного симптому в Git немає|
|Проєктор, DWM і DirectFlip|b36fd100d та механізм present у D-Ogi|Залишено код актуального драйвера, зокрема утримання копій до завершення fence|Перепідключення на BC-250 не тестувалось|
|AGP deactivated|feature/l2-agp-warning-only|Зміна через dinput8 не включена. Драйверного виправлення в цій історії немає|Попередження може залишитися|

## Вихідний код

База [D-Ogi/amdgpu-wddm 06ed4269](https://github.com/D-Ogi/amdgpu-wddm/tree/06ed42694ed640df2e4ab6edec6438e5b79edc15). Зміни UMD [20560d513da266cad4dea146593910d25dd422a8](https://github.com/vstus7395-afk/nagi-bc250-driver/commit/20560d513da266cad4dea146593910d25dd422a8), гілка [port/l2-39v5](https://github.com/vstus7395-afk/nagi-bc250-driver/tree/port/l2-39v5). [Увесь diff](patches/L2-39v5.patch) та [п’ять файлів після застосування](upstream-39v5/driver). Збірка йде з чистої бази та diff. Коментар у заголовку згадує 76a75c9 як копію коду. Походження функції підтверджене ранішим BUILD27.

### Відкриття 0/48 і 0/32

[resources.cpp](upstream-39v5/driver/umd/d3d12/engine-ddi/resources.cpp), open_shared_surface. До R2 верхня гілка викликала код BD-408. Збережено точний критерій відсутності даних ресурсу, навіть якщо передано ненульовий вказівник.

```diff
 const bool bare = args->PrivateDriverDataSize == 0;
-    bare ? Bc250SharedSurfaceDecodeBareWhy(first.pPrivateDriverData, first.PrivateDriverDataSize, &shared, why)
+    bare ? Bc250SharedSurfaceDecodeBareAllocation(first.pPrivateDriverData, first.PrivateDriverDataSize, &shared, why)
          : Bc250SharedSurfaceDecodeWhy(args->pPrivateDriverData, args->PrivateDriverDataSize,
                                        first.pPrivateDriverData, first.PrivateDriverDataSize, &shared, why);
```

[bc250_shared_surface.h](upstream-39v5/driver/contract/bc250_shared_surface.h). Функція з BUILD27 копіює 32 байти LB7A v1 або 48 байтів із розширенням GDI1, допускає GPU texture типу 1 із нульовими Flags/Reserved, перевіряє формат, краї, pitch та обсяг. LB7A на початку 48-байтового запису очікуваний. Для успіху також потрібен коректний хвіст. Попередні спроби й точні умови маршрутизації розібрані в [історії](docs/R2/PORT.md).

### Узгодження розміру в open_shared_surface

```diff
-const uint64_t allocated = bare ? (uint64_t{shared.Size} + kLinearPage - 1) & ~uint64_t{kLinearPage - 1}
-                                : uint64_t{shared.Size};
-if (surface.info.RowPitch != shared.Pitch || surface.backing_size > allocated) {
+unsigned long long shared_allocation_size = 0;
+const bool layout_fits = Bc250SharedSurfaceLayoutFits(&shared, surface.info.RowPitch,
+                                                     surface.backing_size, &shared_allocation_size) != 0;
+if (!layout_fits)
     return E_INVALIDARG;
```

Фрагмент скорочено до умов. Перевірка на переповнення передує округленню до 4096. Невідповідність pitch завжди є відмовою. В 39v5 розмір bare уже округлювався. Підтверджена різниця стосується парного запису, розмір якого не кратний сторінці. З наявного 0/48 неможливо встановити, чи гра згодом відкриває саме таку пару.

### Descriptor heap

[descriptors.cpp](upstream-39v5/driver/umd/d3d12/engine-ddi/descriptors.cpp), create_heap. Збережено зміну R1 в обох варіантах створення heap.

```diff
+if (c->lost()) return kDriverDeviceRemoved;
 D3D12_DESCRIPTOR_HEAP_DESC desc{};
```

```diff
-if (FAILED(hr)) return hr;
+if (FAILED(hr)) return c->lost() ? kDriverDeviceRemoved : hr;
```

## Перевірки й супровід

- [Походження DLL, усі функціональні зміни, матриця тестів і ризики](docs/R2/PORT.md) · [Порівняння 28 функцій](docs/R2/FUNCTIONS.md)
- [Історія і файли кожного виправлення](docs/FIX_HISTORY.md) · [Коміти](CHANGELOG.md) · [Перенесення](docs/UPSTREAM_MERGE.md)
- [Виконані й невиконані тести](docs/TEST_RESULTS.md) · [Хеші старих DLL](docs/CI.md) · [Оригінальний пакет](docs/PACKAGE.md)
- [Код інсталятора](tools/r2/Setup.cs) · [Збірка Windows](https://github.com/vstus7395-afk/nagi-bc250-driver/actions/runs/49045221303) · SHA256SUMS.txt у ZIP
