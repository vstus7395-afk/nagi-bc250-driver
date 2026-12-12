# Підозра на накопичення descriptor heaps

## Гілка

diagnostics/l2-heap-lifetime-20261114

## Коміти

3fa2e30, e364282, d85cead

## Файли

driver/umd/d3d12/engine-ddi/descriptors.cpp, patches/HEAP-LIFETIME-37-only.patch

## Функції

is_large_shader_heap, create_heap, destroy_heap

## Причина та зміни

Атомарні made, freed, live, peak для shader-visible CBV/SRV/UAV від 16384 записів. Лічильник DDI-об’єктів не вимірює фізичну пам’ять.

## Перевірка

Збірка 35 успішна. Монотонне зростання live не встановлено.

## Ризик

Примусове звільнення до завершення GPU небезпечне.

## Рішення для 39v5

Бічна гілка. Для відтворення замінює HANGDIAG на базі resize, не накладати поверх ALLOCDIAG. У 39v5 destroy_heap зберігає drain_all, release_engine, poison.
