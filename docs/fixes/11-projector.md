# Зависання після вимкнення проєктора DP → HDMI

## Гілка

D-Ogi/amdgpu-wddm tester.38, fix/t38-bd195-replug

## Коміти

b36fd100d, 8666accc7

## Файли

driver/kmd/dcn.c, driver/kmd/wddm.c, driver/shim/bc250_link_clock_scope.inc, driver/kmd/test/display_visibility_test.c

## Функції

DcnSetVisibility, Apply, DisableOwned

## Причина та зміни

Автор виправив повторне підключення адаптера DP/HDMI, очікування кадру при зупиненому OTG і відновлення без активного буфера.

## Перевірка

У коміті автора описані host-тести. Ланцюжок конкретного проєктора та відновлення L2 не перевірені.

## Ризик

Після відновлення дисплея гра все одно має відновити свій пристрій.

## Рішення для 39v5

У штатному KMD 39v5. Немає локальної зміни KMD.
