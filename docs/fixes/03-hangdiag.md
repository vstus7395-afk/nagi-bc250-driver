# Немає пояснення зависань при Alt+Enter та згортанні

## Гілка

diagnostics/l2-mode-switch-20261112, diagnostics/l2-hangdiag-release-20261114

## Коміти

be3be2a, e366a89, 6274766, cb0bdb5

## Файли

driver/umd/d3d12/engine-ddi/{commands.cpp,context.cpp,internal.h,descriptors.cpp}

## Функції

close_list, reset_list, log_hangdiag, create_heap

## Причина та зміни

Фіксувати помилки Close та Reset, стан пулу і помилки створення heap. Окремий ліміт у Release для DebugView. ETW і WER є зовнішнім збором даних.

## Перевірка

Збірки 32 і 34 успішні. 44 невдалі виділення під час одного перемикання.

## Ризик

Зміна таймінгів, журнал може містити адреси.

## Рішення для 39v5

Архів BC250_L2_HANGDIAG.patch лише для tester.37. У робочій DLL 39v5 немає діагностичного потоку.
