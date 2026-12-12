# Чорне або біле вікно зі звуком

## Гілка

try/d3d9on12-bare-allocation

## Коміти

5576462, dc75c1c, 5417962

## Файли

driver/contract/bc250_shared_surface.h, driver/contract/test/shared-surface-test.cpp, driver/umd/d3d12/engine-ddi/resources.cpp

## Функції

Bc250SharedSurfaceDecodeBareAllocation, open_shared_surface, open_heap_and_resource

## Причина та зміни

Попередній декодер вимагав пару LB7A + E26R. За нульового розміру запису ресурсу прийняти 32 байти LB7A або 48 з GDI1. Перевіряти magic, версію, тип текстури, розміри, формат і pitch. Залишити звичайні пари на строгому шляху.

## Перевірка

Користувач підтвердив роботу у вікні. Автор окремо відтворив відмову record length з 8007000E у HLK schbillboard.

## Ризик

Надто широкий допуск підмінив би формат або довжину буфера.

## Рішення для 39v5

Використано штатні 7307167cf і 651d2606e від tester.39. Нова функція Bc250SharedSurfaceDecodeBareWhy повертає причину відмови.
