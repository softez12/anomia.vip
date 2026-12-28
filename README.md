# anomea.vip

Локальный билд чита для CS2: меню в стиле референсного скриншота
(Miscellaneous / Movement / Matchmaking), рендер через DX11 Present-хук + Dear ImGui.

**Использование: только локальная игра / офлайн и запись видео.
Не для официальных серверов.**

## Меню

- Открытие/закрытие — **INSERT**.
- Окно тянется за пустую часть верхней панели.
- Вкладки (иконки сверху): прицел — Aimbot, глаз — Visuals, шестерёнка —
  Misc (страница как на скриншоте, открыта по умолчанию), ползунки —
  Anti-aim + Grenade, звезда — Configs.
- Бинды: клик по `[ ]` справа от пункта, затем нажать клавишу.
  `ESC` — отмена, `DEL` — сброс.
- Цвета (`Log damage dealt/taken` и др.): клик по цветной плашке открывает палитру.
- Конфиги: вкладка Configs (звезда) — Save/Load profile, Reset to defaults.
  Профили лежат рядом с игрой в папке `neverlose\*.cfg`, при старте грузится `default`.

Пункты **Blockbot**, **Clan tag spammer**, **Log weapon purchases** на странице
Misc подсвечены серым и недоступны — как в референсе.

## Сборка (Windows)

Нужны Visual Studio 2022 (MSVC x64) и CMake:

```bat
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

Результат: `build\anomia.dll`. ImGui 1.91.8 уже в репозитории (`third_party/imgui`),
сеть при сборке не нужна.

CI: при пуше собирается GitHub Actions workflow `build-dll`, DLL можно скачать
артефактом `anomia-dll` со страницы прогона.
