# Перенесення на NAGI 39v5

## Після R2

[Перевірка №40 та №41](fixes/12-window-present.md) охоплює BD-408, прямий шлях та BD-133. Порівняно початок WddmBuildGpuPresent у двох версіях. Не змінювати правила допуску в KMD на підставі загальної кількості відмов.

## Рішення R2

У [звіті з перенесення](R2/PORT.md) наведені історичні diff, аналіз маршрутизації, порівняння створення, відображення і звільнення. У R1 вважали штатний шлях достатнім. Після негативного тесту R1 перенесено реальний код BUILD27 та окремо перевірку з BUILD30. Скрипти для зміни реєстру залишаються в історичному дереві Git і не входять у R2. Інструкції з встановлення знаходяться у [README](../README.md).

## Вихідні дані першого порту

13.12.2026 за Києвом. Вихідна гілка overlay diagnostics/l2-allocation-stage-20261114 на 64ff9145. Робота в port/l2-39v5. GitHub [офіційний тег](https://github.com/D-Ogi/amdgpu-wddm/releases/tag/v0.7.216.117-tester.39v5) вказує на 06ed42694ed640df2e4ab6edec6438e5b79edc15. Маніфест приписує UMD коміту ab54109e112e3fdf9324350d72da383485952387. Git diff порожній для driver/umd/d3d12 та driver/contract між цими ревізіями.

## Відтворення попереднього коду

У чистій копії D-Ogi/amdgpu-wddm взяти ec5326029afdc7950a2068ed5eece46a965b4eed, який зазначено в Actions #36. Тег tester.37 має інший SHA 2c5c828d2eb9e9f0c40751838954606896ad5fc4 з тими ж двома каталогами. У локальній перевірці на тег успішно накладені через git apply --recount послідовно NAGI_GDI1_shared_open_fix.patch, BC250_L2_HANGDIAG.patch і BC250_ALLOCATION_DIAG_V2.patch. Разом 9 змінених і 2 нових файли. HEAP-LIFETIME є альтернативою, не четвертим кроком. Перший патч не накладається на 39v5 у resources.cpp.

## Поточний код

1. [Контракт 7307167cf](https://github.com/D-Ogi/amdgpu-wddm/commit/7307167cfaad6e5d185f647a3780f46c3e4c86b1) і [BD-408](https://github.com/D-Ogi/amdgpu-wddm/commit/651d2606e2fec28c77d957c5ae9d01fbb1c5dd78) є у tester.39–39v5. Відсутні у 37 і 38. Гілка bare обирається за PrivateDriverDataSize == 0, навіть коли вказівник не нульовий. Приклад автора 624×441, pitch 2560, 1136640 байтів. Нова підтримка B8G8R8X8 у 5292968fe. Приклад автора стосується HLK, перевірку L2 він не документує.
2. Для перемикання дисплея збережено зміни b36fd100d з tester.38 і перевірки DirectFlip. Контракт копій 672f0259b передує нашим змінам. Деталі у fixes/10-present.md і fixes/11-projector.md. Не змінено BIOS, 2 ГБ UMA, режим DWM, KMD чи дані клієнта.
3. Лише patches/L2-39v5.patch змінює UMD. Обидві гілки створення heap використовують параметри нового рушія. Втрату перевіряємо через hooks.is_device_lost, код kDriverDeviceRemoved = 0x88760870. Не підміняти ним звичайну нестачу пам’яті. У DDI збережені перехоплення внутрішніх виділень, пул та відкладене звільнення.
4. Реєстр читає [D3D9On12](https://github.com/microsoft/D3D9On12/blob/9543ac633c8c73b31f6a630869bc769b89dbdebc/include/9on12Registry.h#L35), а не NAGI. В [ImmediateContext.cpp](https://github.com/microsoft/D3D12TranslationLayer/blob/4b9c8f8a49c9b68df19be817d56f123d65704fd2/src/ImmediateContext.cpp#L172) є обмеження і окреме зростання для ring buffer. RollOverHeap повертає об’єкти до пулу з ID списку команд і забирає їх за completed fence. Не можна зменшувати замовлену місткість вже всередині UMD або раніше звільняти старий heap. Адаптивна політика потребує керування в translation layer і профілів використання. Поточна зміна конфігурації не підміняє системну бібліотеку. Підтверджена користувачем, не ізольована до L2.
5. 65536 замість 1000000 дає зменшення кількості на 93,4464%. За старою моделлю з накладними витратами 64262272 → 4456576 байтів, близько 4,25 МіБ і 93,07% економії на одній алокації. У новій версії vkd3d є кілька способів зберігання дескрипторів. Не переносити стару оцінку як вимір на новій системі.

## Залежності та відтворення

У гілці зберігається повний вихідний diff модифікації до незмінного upstream, інсталятор та рецепт .github/workflows/bd253-umd-x86.yml. Решта вихідного дерева доступна за фіксованим SHA. Приклад з батьківської теки репозиторію, де каталог overlay має ім’я nagi-bc250-driver.

```sh
git clone --branch v0.7.216.117-tester.39v5 --depth 1 https://github.com/D-Ogi/amdgpu-wddm.git upstream
git -C upstream rev-parse HEAD
git -C upstream apply --check ../nagi-bc250-driver/patches/L2-39v5.patch
git -C upstream apply ../nagi-bc250-driver/patches/L2-39v5.patch
git -C upstream diff --check
python3 nagi-bc250-driver/tools/test-descriptor-port.py upstream
```

Повторна збірка Windows через push зміни патча в port/l2-39v5. Workflow закріплює Mesa 86ed333e, Vulkan-Headers ee2ec5fd, заголовок engine ABI 1.13 з f76dbd77. Реальний код vkd3d 0e06d09cdebf59d84103c85821dd6a7ae4eaf223 дає той самий SHA256 заголовка 1dde1822603c1c7f31e32ed92a0f5e6dd645de43d6ead46ed3f206a40e79c0d9. Бінарні SHA файлів після пакування звіряти за manifest.json конкретного релізу, не за довідковими hash engine-abi.json. Після перебудови перевірити експорти, імпорти та оновити очікуваний хеш кандидата окремим комітом. Для пакування гілка port використовує оновлений bd253-installer-test.yml. Не запускати версію workflow з гілки 37 для нової DLL.
