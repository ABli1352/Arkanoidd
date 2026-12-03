# Neon Arkanoid

Arkanoid (Breakout) на C++17 и SFML 3. Окно 800×600. Внешних файлов нет:
шрифт, графика и звуки создаются кодом.

## Управление

| Действие | Клавиши |
|---|---|
| Движение платформы | A / D, стрелки влево / вправо |
| Запуск шара | Space, W, стрелка вверх, левая кнопка мыши |
| Пауза | P или Esc |
| Перезапуск | R |
| Меню | мышь или W/S, стрелки, Enter |

## Правила

- 3 жизни, 6 уровней. С каждым уровнем шар быстрее, а платформа уже.
- Шар ускоряется по мере разрушения кирпичей.
- Кирпичи с точками требуют 2–3 удара, стальные неразрушимы.
- Очки: 50 × прочность кирпича × комбо (до X5). Комбо сбрасывается при касании платформы.
- Бонусы за пройденный уровень и за оставшиеся жизни при победе.
- Сложность EASY / NORMAL / HARD выбирается в Settings.
- Лучший результат и настройки хранятся до закрытия игры.

## Структура проекта

```
Arkanoid/
├── CMakeLists.txt
├── README.md
├── build_windows.bat
├── .gitignore
├── .github/workflows/build.yml   сборка .exe на серверах GitHub
├── src/
│   ├── main.cpp
│   ├── core/     Game (цикл, стек экранов), Config, Settings, MathUtils
│   ├── game/     World, Ball, Paddle, Brick, Level, Collision, ScoreKeeper, Difficulty, GameEvent
│   ├── gfx/      Neon (свечение), VectorFont, Background, Effects
│   ├── audio/    SoundSynth (генерация звуков), AudioManager
│   ├── ui/       Button, Menu
│   └── states/   Menu, Settings, Play, Pause, End
└── tests/        LogicTests.cpp
```

## Архитектура

- `World` содержит только правила и физику и ничего не знает о графике и звуке.
  Он сообщает о происходящем через `GameEvent`, а `PlayState` превращает события в эффекты и звуки.
- Каждый экран — наследник `State`. Пауза и экран результата рисуются поверх игры.
- Физика считается с фиксированным шагом 1/120 с, движение сглаживается интерполяцией.
  Шар перемещается подшагами не длиннее 3 px и поэтому не проскакивает сквозь объекты.

## Запуск

Архив содержит исходный код, а не готовый .exe.

### Без установки программ: сборка на GitHub (Windows)

1. Создайте репозиторий на github.com и загрузите в него содержимое папки `Arkanoid`
   (вместе со скрытой папкой `.github`).
2. Откройте вкладку Actions и дождитесь окончания «Build Neon Arkanoid».
3. Скачайте артефакт `NeonArkanoid-Windows`, распакуйте и запустите `NeonArkanoid.exe`.

### На компьютере, где уже есть компилятор C++, CMake 3.28+ и Git

Windows: двойной щелчок по `build_windows.bat`.

Любая система:

```
cmake -S . -B build
cmake --build build --config Release
```

SFML 3.0.2 CMake получит сам (при первой сборке нужен интернет).
На Linux для сборки SFML нужны системные dev-пакеты X11, OpenGL, udev и FreeType.

### Тесты

```
cmake -S . -B build -DARKANOID_BUILD_TESTS=ON
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```
