# Кріти через нестачу пам’яті, особливо при зміні режиму

## Гілка

experiment/l2-small-descriptor-heaps → port/l2-39v5

## Коміти

1afcac3c37cd12811df4321626e75e610a6e90f3

## Файли

tools/set-bc250-heap-limit.ps1, tools/test-bc250-heap-limit.ps1, INSTALL.cmd, ROLLBACK.cmd

## Функції

Get-HeapLimitState, Set-HeapLimit, Write-HeapLimitState, Restore-HeapLimit

## Причина та зміни

HKLM Registry32, Software\Microsoft\Direct3D\Direct3D9on12, DWORD MaxSRVHeapSize = 65536. Запис тільки після копії, перевірка читанням, відновлення попереднього значення або відсутності. Для 39v5 свій каталог копій.

## Перевірка

13.12.2026 власник підтвердив повне припинення цих крітів після 65536 на попередній системі. Немає контрольованого A/B на 39v5.

## Ризик

Усі нові 32-бітні D3D9On12 процеси. Можливі частіші rollover. Ліміт не гарантує зменшення загальної пам’яті.

## Рішення для 39v5 R2

Значення вже встановлене користувачем. R2 не торкається параметра. Драйвер зберігає замовлену місткість кожного descriptor heap. Попередні скрипти не включені в ZIP.
