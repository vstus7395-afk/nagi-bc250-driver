# Реконструкція R2 · 13 грудня 2026

## Який саме файл прибрав чорне вікно

Звіт BC250_CODEX_FULL_HANDOFF_2026-11-11.txt у рядках 50–54, 86, 177–185 і 222 прямо пов’язує відновлення зображення з BUILD27. DLL з вкладеного BD253-x86-UMD-BUILD27.zip у BC250_CODEX_EVIDENCE_2026-11-11.zip побайтово збігається з DLL артефакту 13682770246 з [Actions №27](https://github.com/vstus7395-afk/nagi-bc250-driver/actions/runs/42631549054). Тест у грі засвідчений старим звітом користувача. Первинної машини та її образу пам’яті тут немає.

|Етап|Коміт overlay і гілка|Розмір DLL і SHA256|
|---|---|---|
|09.11, перевірена робота у вікні|54179629d2d482a83d07947fac8b98a7c1a309ae · try/d3d9on12-bare-allocation|4 149 760 · b0386582d73f1b019b749b48d5b8cf61e91726e417673014af657b3a2fa5e954|
|[№30](https://github.com/vstus7395-afk/nagi-bc250-driver/actions/runs/43030424077), resize, відома перевірка після №27|76a75c9c5aebc352d363bd92469fa934cfeddc98 · fix/shared-resize-layout-20261111|4 150 272 · 47d1ce651edaf95a7c9d323b1f2d33186a6511079cfcd44db5fa295c106bee0a|
|[№36](https://github.com/vstus7395-afk/nagi-bc250-driver/actions/runs/43640708853), остання окрема DLL tester.37 у знайдених збірках|8aebed3248982eed2951e529c84dfda53bd268f0 · diagnostics/l2-allocation-stage-20261114|4 154 368 · 6aaafba4d026b4fce8df9946221847df806da4e06f107ec46fcf14cffb25e282|

Дати 9–10 листопада в описі змішують два результати. №30 має час CI 11.11 13:34 UTC. У матеріалі BC250_CODEX_AGP_ALTENTER_MASTER_PROMPT_2026-11-14.txt згадано тест 76a75c9. Коміт 64ff91454bbbe2b898577fa41bfa98577e478b4d пакує ті самі байти №36. Стабільність №36 у L2 не встановлена. Звіт про десять годин 16.11 не містить хешу завантаженої DLL. Довести номер останньої стабільної збірки за ним неможливо.

Історична послідовність доступна у [CHANGELOG](../../CHANGELOG.md), [гілках](../REFS.md) та [Actions](../CI.md). Від 61408b5 через виправлення формату diff до 5576462fa4f13ea12c9320bce2c3fba05e8b7937, що замінив невдалий GDI1. Далі dc75c1c відклав неперевірену тестову заготовку, 8139855 і e95ae41 виправили патч. Фактичний рецепт в історії BUILD27 — .github/workflows/bd253-umd-x86.yml. Заголовок коміту з BD-253 із відновленої підказки та d3d9-fix-ci.yml не ідентифікують успішну збірку. Хеш 54179629 фіксує використаний знімок, а не перше написання кожного рядка.

## Як відтворити

Репозиторій зберігає патчі до D-Ogi/amdgpu-wddm. Тег v0.7.216.109-tester.37 має SHA 2c5c828d2eb9e9f0c40751838954606896ad5fc4. У рецепті CI використано ec5326029afdc7950a2068ed5eece46a965b4eed. Для порівняння взято commit CI. [№27](tester37-build27.diff), [№30](tester37-build30.diff), [№36](tester37-build36.diff) містять повні зміни вихідних файлів драйвера до спільної бази, включно з новими заголовками. Кожен diff застосовується самостійно. №36 включає HANGDIAG і ALLOCATION_DIAG_V2. HEAP-LIFETIME має окрему лінію.

У чистому клоні D-Ogi з повною історією застосувати [патч R2](../../patches/L2-39v5.patch) за [інструкцією](../UPSTREAM_MERGE.md). Windows CI збирає з точними залежностями за .github/workflows/bd253-umd-x86.yml у port/l2-39v5. Перевірка шести варіантів під Linux потребує git, tar, g++ з підтримкою -m32, Python, lief та unicorn. Запуск з кореня overlay або розпакованого R2, якщо повний клон D-Ogi поряд і має назву upstream.

```sh
python3 tools/r2/check_path.py ../upstream
python3 tools/test-descriptor-port.py ../upstream
```

Перша команда використовує git archive з двох точних SHA, друга очікує дерево з уже накладеним R2. Перша автоматично звіряє тексти функцій від декларації до кінцевої дужки з LF. SHA256 Bc250SharedSurfaceDecodeBareAllocation у №27, №30, №36 та R2 дорівнює e6a3b393adec56a13d46d6b9e3a5932b8ec1bee725b97e58ee975875aa5a7248. Для Bc250SharedSurfaceLayoutFits у №30, №36 і R2 — d02e4d4c52b67cb2075d17af7ff9921424879fb1cd5541b3a83e8e53856f322f. Збіг тексту не охоплює зовнішні функції, компілятор, версію рушія чи робоче середовище.

## Шлях поверхні

1. У старих журналах BC250(1).log є 3980 відмов record length, у BC250(2).log є 3887 layout agreement. Повторну копію журналу не додано. Це підрахунок рядків. Відмова E_INVALIDARG, перетворена DDI на E_OUTOFMEMORY, сама по собі не доводить брак VRAM. Одного заголовка 0x4137424c v1 недостатньо для ідентифікації решти 48 байтів.
2. driver/kmd/gdi_private.h містить BC250_GDI_PRIVATE і WddmGdiAllocationPolicy. 32 байти LB7A передують полям GDI1, Type, Flags, Reserved. Нові політики cross-adapter відрізняються від типу 1. driver/kmd/wddm.c, CreateAllocation, рядок 7163 у 39v5, застосовує ROUND_TO_PAGES до приватного Size на звичайному шляху. Окрема форма cross-adapter heap не є об’єктом зміни. KMD лишився штатним.
3. driver/umd/d3d12/engine-ddi/resources.cpp, create_heap_and_resource та linear_surface_shape. У новій версії з’явилися окремі правила для shared record format, opaque storage, можливості представлення S26R і cross-adapter. Для звичайного shared linear збережено запит характеристик рушія і повтор створення, якщо оболонка вимагає shared surface. Рядок retrying as a shared linear surface позначає створення. Він не засвідчує успішне відкриття чи Present.
4. У open_heap_and_resource перед open_shared_surface окрема обробка S26R вимагає наявного заголовка ресурсу. При нульовому PrivateDriverDataSize він відсутній. GDI cross-adapter відбирає типи 7/8, BC2A має іншу сигнатуру й довжину, E26R cross-adapter потребує даних ресурсу. Отже, коректний 0/48 типу 1 і 0/32 проходять на відновлений шлях. Захищена сесія, невалідні handles, режим поза RuntimeBacked, втрата пристрою або кількість allocations, відмінна від однієї, зупиняють обробку раніше. Умови залишені навмисно.
5. У open_shared_surface вибір за довжиною. Для пари збережено Bc250SharedSurfaceDecodeWhy та перевірки Bc250SharedSurfaceDecodeDetail. Для bare працює код №27. Оригінальний Bc250SharedSurfaceDecodeBareWhy лишився в заголовку для інших викликів і тестів. Розрізняються назви причин відмов, копіювання полів та формування вихідної структури. Для коректної вибірки обидва декодери виставляють SHADER_RESOURCE і RENDER_TARGET. Додавання підтримки GDI у D-Ogi 7307167cf та 651d2606e (BD-408) стосується сумісності й HLK. У перевіреній історії змін між базами немає явного тесту Lineage II.
6. opened_desc делегує opened_resource_flags у shared-resource.cpp, для texture лишаються перевірки RT, UAV та заборони SRV. query_linear_surface отримує pitch, MemorySize та alignment для опису рушія, враховує блоки з чотирьох рядків і сторінки. Bc250SharedSurfaceLayoutFits перевіряє реальний pitch на рівність, обидва розміри на ненульове значення, переповнення і backing ≤ ceil(Size / 4096) × 4096. Для звичайної пари R2 може прийняти останню часткову сторінку, яку відхиляв 39v5. Ризик виникає, якщо інший постачальник ресурсу не дає доступ до повної останньої сторінки. Правило обмежене цим шляхом спільної лінійної поверхні.
7. Далі adopt_memory отримує handle, прапори Dedicated, Shareable та LinearSurface, фактичні backing_size, MemoryTypeBits і MemoryAlignment. Над імпортом створюється heap, place_linear_at відкриває зображення, construct_resource записує Opened, pitch і size. Ініціалізація render target не стирає вміст. Помилки heap та new_backing проходять run_release, помилка розташування викликає backing_release. Позитивна мітка L2-R2 open OK обмежена першим відкриттям кожного виду. Досягнення цієї точки не доводить проходження Present.
8. linear_surface_allocation для opened дозволяє destination. Виклики present_allocation і present_destination_allocation зберігають різні ролі. Для джерела, якому потрібна копія, працюють make_present_copy, present_copy_allocation і release_present_copy. Код native-tables.cpp, queue-engine.cpp, present-copy.h і present-copy-sync.h у порівняних базах збігся. destroy_heap_and_resource дренує pending work, відпускає копії, рушій і backing. У 39v5 додано скидання reserved_alloc_count. [Порівняння функцій](FUNCTIONS.md) показує також зміни create_heap_and_resource_slot, construct_resource і відкриття.

## Автоматичні перевірки

|Дерево|0/48 null|0/48 non-null|0/32|0/48 з округленням|64/32 з округленням|Маска|
|---|---|---|---|---|---|---|
|tester.37|ні|ні|ні|ні|ні|0|
|BUILD27|так|так|так|ні|ні|7|
|BUILD30|так|так|так|так|так|31|
|BUILD36|так|так|так|так|так|31|
|39v5|так|так|так|так|ні|15|
|R2|так|так|так|так|так|31|

tools/r2/check_path.py виконує x86 код у Unicorn. Використано справжню маршрутизацію до перетворення HRESULT, повне тіло open_shared_surface, пошук allocation для Present та destroy_heap_and_resource. Підставлено об’єкти і відповіді ОС та рушія, включно з query_linear_surface, COM, adopt, створенням ресурсів, лічильниками та поверненням пам’яті. Немає реального GPU, виконання команд, WDDM, DWM або сигналізації fence. Відмови змодельовано окремо в adopt, перетворенні опису heap, створенні heap, new_backing і place_linear_at. Після успіху перевірено номер allocation призначення, відмову використання Opened як прямого джерела та баланс змодельованих посилань після знищення. Перевірено також 624×441, pitch 2560, 1136640 → 1138688 та 1383×836, pitch 5632, 4708352 → 4710400, зіпсовані поля, зайву сторінку й невідповідний pitch.

[Windows x86 та x64](https://github.com/vstus7395-afk/nagi-bc250-driver/actions/runs/49045221333) — по 133 перевірки, 0 відмов. driver/contract/test/shared-surface-test.cpp містить перевірки відновлених функцій і перебір 2048 висот та 2048 ширин. В engine-ddi/tests/test-shared-open.cpp ширина негативного випадку збільшена, щоб пропущені рядки не вмістилися в останній сторінці. Перед запуском повного тесту engine-ddi додатково застосувати [зміну очікуваних назв діагностики](../../patches/R2-harness-diagnostics.patch) після основного патча. Вона змінює чотири очікувані рядки тесту й жодного правила прийняття. Перевірено git apply --check. Повний тест engine-ddi не запускався.

[Інсталятор](https://github.com/vstus7395-afk/nagi-bc250-driver/actions/runs/49045757626) — x64 .NET Framework, тест у тимчасових папках Windows, невірний хеш, заміна, відкат, штучна помилка після копіювання. Запис у справжній DriverStore та запуск L2 на BC-250 не виконувались. Встановлений користувачем R1 не усунув чорне вікно. Матриця підтверджує, що валідний 0/48 проходить і на 39v5. Поки не встановлено, яка наступна операція на реальній машині зриває кадр.
