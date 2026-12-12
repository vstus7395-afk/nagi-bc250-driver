# Згортання, перемикання режиму, закриття іншого вікна, артефакти

## Гілка

D-Ogi/amdgpu-wddm v0.7.216.117-tester.39v5

## Коміти

672f0259b, 06ed42694, 19737b316, 2a899cc77

## Файли

driver/umd/d3d12/present-copy-sync.h, engine-ddi/resources.cpp, driver/umd/router/front-direct-flip.h

## Функції

present_copy_choose, present_copy_reuse, present_copy_allocation, bc250_direct_flip_reason

## Причина та зміни

Штатний пул перевіряє fence, повертає Reuse або Grow, при перевищенні ліміту Budget, при UINT64_MAX Removed. DirectFlip проходить окремий допуск композитора.

## Перевірка

У наших патчах не знайдено зміни власника present context, copy fences чи DirectFlip. Причину взаємного падіння не встановлено.

## Ризик

Раннє повторне використання до завершення копії може пошкодити кадр.

## Рішення для 39v5

Без змін. Не вимикати синхронізацію та не форсувати DirectFlip чи DWM.
