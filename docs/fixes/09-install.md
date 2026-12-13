# Ризик втрати оригінальної DLL під час оновлення

## Гілка

fix/shared-resize-layout-20261111, diagnostics/l2-allocation-stage-20261114

## Коміти

100d1d6, 5095fec, fda2861, 64ff914

## Файли

tools/install-bd253-test-umd.ps1, tools/test-bd253-installer.ps1

## Функції

Install-Bd253File, Restore-Bd253File, Copy-Bd253File

## Причина та зміни

Визначити єдиний шлях через UserModeDriverNameWow, перевірити SHA256, зберегти зовнішню копію, копіювати один файл з перевіркою та спробою відновлення при помилці.

## Перевірка

У старому CI 64ff914 пройшов тест захищених тимчасових файлів.

## Ризик

Блокування завантаженої DLL, конфлікт із перевіркою цілісності пакета.

## Рішення для 39v5 R2

port/l2-39v5, 7ee845f250dc9099f203d8d1dc6a6e6ee4159209. tools/r2/Setup.cs та admin.manifest. Target, Peers, Change, Copy, FindBackup, Inspect. Верифікований запис однієї DLL у DriverStore після вибору 1. Дві окремі дії відкату 2 та 3. Перевірка у тимчасовому каталозі Windows пройшла. [Інструкція та ризики](../../README.md).
