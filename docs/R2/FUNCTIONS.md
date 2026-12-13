# Порівняння функцій BUILD36 та R2

Файл driver/umd/d3d12/engine-ddi/resources.cpp. Номери перших рядків та префікси SHA256 тіл функцій з декларацією, коментарями та LF до останньої дужки включно. Позначка -2 означає друге перевантаження. За однакового коду зовнішня функція рушія може виконуватися по-іншому.

|Функція|36|R2|Текст|SHA 36|SHA R2|
|---|---|---|---|---|---|
|linear_surface_shape|339|404|відмінність|145f37d616b1d9ca|2d42822bb616b128|
|query_linear_surface|390|455|збіг|6b172c4ce2f1c629|6b172c4ce2f1c629|
|query_linear_surface-2|427|493|відмінність|f3bc6facbf711deb|3515fdfde42a261b|
|place_linear_at|433|499|збіг|2dffdd0e3619e67f|2dffdd0e3619e67f|
|place_linear|466|532|збіг|ea778060f240bd59|ea778060f240bd59|
|engine_heap_from_memory|523|723|збіг|aee7b1fbcc2e8897|aee7b1fbcc2e8897|
|construct_resource|537|744|відмінність|8a9f8054d190b330|dde7d8357a86403e|
|create_heap_and_resource|557|766|відмінність|88656a1fab6f6964|c3034ebb6a247045|
|create_heap_and_resource_slot|847|1270|відмінність|da072263339cef9f|acb1e59a3cf07637|
|calc_opened_heap_and_resource|912|1336|збіг|68cef0d544d0233a|68cef0d544d0233a|
|opened_desc|936|1360|відмінність|ecf0fccbf64cb31e|8b82f4ece3d99bcb|
|open_shared_surface|958|1391|відмінність|3ec5b05b56c8ee81|746fbe83cc0aacae|
|open_heap_and_resource|1101|2035|відмінність|010ebd8ad27a09f9|e5c03a76752e6e7c|
|destroy_heap_and_resource|1139|2110|відмінність|932a823b60f99592|1d0b4d721dfe31cb|
|linear_allocation_info|1245|2236|збіг|7764d6006d2d00f5|7764d6006d2d00f5|
|adopt_memory|2485|4418|збіг|cc467264e9aa60b8|cc467264e9aa60b8|
|linear_surface_allocation|2523|4456|збіг|6b33a51a1bb3375d|6b33a51a1bb3375d|
|present_allocation|2537|4470|збіг|eb647150cdcbada0|eb647150cdcbada0|
|present_destination_allocation|2541|4474|збіг|22a9979987329817|22a9979987329817|
|make_present_copy|2572|4505|збіг|31550997c6c2f40b|31550997c6c2f40b|
|make_present_copy_either|2684|4617|збіг|7c3a2e7c292dff57|7c3a2e7c292dff57|
|release_present_copy|2718|4651|збіг|8a0489bc1acae567|8a0489bc1acae567|
|present_copy_allocation|2744|4677|збіг|00d5a22eb6f81ddf|00d5a22eb6f81ddf|
|present_copy_list_mark|2899|4832|збіг|aba99aa8b12bb0b6|aba99aa8b12bb0b6|
|present_copy_slots|2910|4843|збіг|5b384b2d562eb859|5b384b2d562eb859|
|present_copy_surface_format|2927|4860|збіг|6277e82cbf8efb45|6277e82cbf8efb45|
|present_destination_format|2938|4871|збіг|a6a85d4c6dd02481|a6a85d4c6dd02481|
|backing_release|2441|4374|збіг|c0422a8f9ecca68a|c0422a8f9ecca68a|

[Порівняння змінених тіл](function-comparison.txt). Це фрагменти для читання, не патч.
