# Невідомий етап відмови 8007000E

## Гілка

diagnostics/l2-allocation-stage-20261114

## Коміти

8aebed3

## Файли

driver/umd/d3d12/{allocation-diag.h,allocation-diag-policy.h,hosted-dispatch.cpp}, engine-ddi/{context.cpp,ddi-modern-core.h,descriptors.cpp,resources.cpp}

## Функції

emitv, memory_snapshot, creation_status, create_heap, operation, complete_operation

## Причина та зміни

Розділити квоти по 64 події на хвилину на канал. Записувати сирий HRESULT до перетворення, MapGpuVirtualAddress, MakeResident, CreateAllocation2 і дані про адресний простір.

## Перевірка

Збірка 36. 73 попередні помилки CreateHeapAndResource не доводять ту саму причину, що й 44 помилки descriptor heap.

## Ризик

Дані VA і додаткова робота при відмові.

## Рішення для 39v5

Збережено патч для відтворення. У 39v5 перенесено тільки поведінку, див. 06.
