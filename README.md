# Engine_Simulation

Console app simulating internal combustion engine physics plus two performance tests (overheat time and max power). A single MSVC C++ project (Visual Studio 2022).

## Техническое задание

Постановка тестового задания описана в документе:
[`docs/Тестовое_задание_C_Forward_18_04_2023_3.pdf`](docs/Тестовое_задание_C_Forward_18_04_2023_3.pdf)

## Сборка и запуск

Требуется Microsoft Visual Studio 2022 (toolset v143). Проект не собирается через CMake/Make и является Windows-специфичным.

1. Откройте `Engine_Simulation.sln` в Visual Studio 2022.
2. Выберите конфигурацию `Debug|x64` (или `Release|x64`) — в текущих конфигурациях `Win32` отсутствует путь include и они могут не собраться.
3. Постройте решение (Build → Build Solution, или `Ctrl+Shift+B`).
4. Запустите программу (Run / `F5` для отладки или `Ctrl+F5` без отладки).

При запуске программа запросит температуру окружающей среды (от `-50` до `100 °C`) и выведет результаты обоих тестов.

Результаты сборки: `bin/<Platform>/<Configuration>/`, промежуточные файлы: `build/<Platform>/<Configuration>/` (оба каталога в `.gitignore`).
