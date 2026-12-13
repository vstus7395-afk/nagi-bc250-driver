# Зависання під час зміни висоти вікна

## Гілка

fix/shared-resize-layout-20261111

## Коміти

d75c94b, 90dbaa0, 76a75c9

## Файли

driver/contract/bc250_shared_surface.h, driver/contract/test/shared-surface-test.cpp, driver/umd/d3d12/engine-ddi/resources.cpp

## Функції

Bc250SharedSurfaceLayoutFits, open_shared_surface

## Причина та зміни

Коли KMD виділяє повні сторінки, логічний розмір менший за доступний. Приклад тесту 5632 × 836 = 4708352 байти, після округлення 4710400. Перевірити рівність pitch і межу backing, журналювати відмову.

## Перевірка

Після resize-збірки стало стабільніше. Пізніше був рідкісний завис. Причину всіх зависань не доведено.

## Ризик

Округлення запису з явно заданим ресурсом може помилково дозволити вихід за межу.

## Рішення для 39v5 R2

У 651d2606e округлювалися лише bare. У 20560d513da266cad4dea146593910d25dd422a8 на port/l2-39v5 перевірка з 76a75c9c5aebc352d363bd92469fa934cfeddc98 охоплює також звичайний E26R/LB7A. Зіставлено з CreateAllocation у wddm.c, рядок 7163. Для тесту в engine-ddi/tests/test-shared-open.cpp збільшено ширину short_rows. [Результати](../R2/PORT.md).
