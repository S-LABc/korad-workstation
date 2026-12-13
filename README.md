<div align="center">

# Korad Workstation

**English** | **[Русский](#русский)**

*A lightweight, responsive desktop application for controlling Korad programmable lab power supplies and OEM clones, plotting real-time telemetry, and running automated voltage/current sequences.*

<br>

![Korad Workstation Screenshot](docs/screenshot.jpg)

</div>

---

## English

* The app code was written using AI.

### Features

* **Real-Time Control:** Set output voltage and current, toggle output (`OUTPUT`), monitor `CV`/`CC` modes, and manage hardware protections (`OVP`, `OCP`).
* **Non-Blocking Multi-Threaded Architecture:** Hardware polling and command execution run in a dedicated background thread with a command queue.
* **Auto Model Detection:** Parses `*IDN?` on connect to automatically adjust voltage and current limits for the connected power supply model.
* **Telemetry & Live Plotting (ImPlot):**
  * Real-time plotting of Voltage (`V`), Current (`A`), and Power (`W`) while output is enabled.
  * Interactive cursor tooltip and smart auto-scroll.
  * One-click export of recorded telemetry to `.csv`.
* **Sequence Generator:**
  * Build multi-step voltage/current/duration profiles with loop support.
  * Save and load profiles in `.csv` format via native-style file dialogs.

### Supported Devices

Communicates over the standard Korad ASCII serial protocol (`9600 baud, 8N1`) and supports:
* **Korad:** `KA3005P`, `KD3005P - checked`, `KA3010P`, `KA6003P`, `KA6005P`, etc.
* **OEM Clones:**
  * **Tenma** (`72-2535`, `72-2540`, `72-2545`, `72-2550`, `72-2685`, `72-2690`, `72-2930`, `72-2940`)
  * **Velleman** (`PS3005D`)
  * **RND Lab** (`320-KA3005P`, `320-KD3005P`)
  * **RS Pro** (`RS-3005P`, `RS-6005P`)

### Dependencies

All dependencies are automatically fetched and statically linked via `CMake FetchContent`:
* **[SDL2](https://github.com/libsdl-org/SDL)** (`v2.30.0`)
* **[Dear ImGui](https://github.com/ocornut/imgui)** (`v1.90.4`)
* **[ImPlot](https://github.com/epezent/implot)** (`v0.16`)
* **[ImGuiFileDialog](https://github.com/aiekick/ImGuiFileDialog)** (`v0.6.7`)
* **[serial](https://github.com/wjwwood/serial)**

### Build Instructions (Windows)

#### Prerequisites
* **C++17** compatible compiler
* **CMake 3.15+**
* **Git**

```bash
# 1. Clone the repository
git clone https://github.com/S-LABc/korad-workstation.git
cd KoradWorkstation

# 2. Configure CMake
cmake -B build -S .

# 3. Build Release binary
cmake --build build --config Release
```

The standalone executable (`Korad Workstation 1.0.0.exe`) will be automatically packaged into the `Release/` directory.

### Sequence Profile Format (`.csv`)

```csv
Voltage_V,Current_A,Duration_s
1.20,0.030,2.00
2.85,0.100,2.00
3.30,1.000,2.00
5.00,2.000,5.00
```

---

## Русский

* Код приложения был написан с использованием ИИ.

**[English](#english)** | **Русский**

### Возможности

* **Управление в реальном времени:** установка напряжения и тока, включение/выключение выхода (`OUTPUT`), индикация режимов стабилизации (`CV` / `CC`) и управление аппаратными защитами (`OVP`, `OCP`).
* **Асинхронная многопоточная архитектура:** опрос блока питания и отправка команд вынесены в фоновый поток с очередью задач.
* **Автоопределение модели:** автоматический разбор ответа `*IDN?` и настройка допустимых лимитов напряжения и тока под подключённый прибор.
* **Телеметрия и графики (ImPlot):**
  * Отрисовка графиков напряжения (`V`), тока (`A`) и мощности (`W`) в реальном времени (запись идёт только при активном выходе).
  * Интерактивный курсор с точными значениями и умный автоскролл.
  * Экспорт накопленной телеметрии в `.csv`.
* **Генератор последовательностей (Sequence Generator):**
  * Создание многошаговых профилей (напряжение, ток, длительность шага) с поддержкой зацикливания (`Loop`).
  * Сохранение и загрузка профилей в формат `.csv`.

### Поддерживаемые устройства

Программа работает по стандартному ASCII-протоколу Korad (`9600 бод, 8N1`) и поддерживает:
* **Korad:** `KA3005P`, `KD3005P - проверено`, `KA3010P`, `KA6003P`, `KA6005P` и др.
* **OEM-совместимые модели:**
  * **Tenma** (`72-2535`, `72-2540`, `72-2545`, `72-2550`, `72-2685`, `72-2690`, `72-2930`, `72-2940`)
  * **Velleman** (`PS3005D`)
  * **RND Lab** (`320-KA3005P`, `320-KD3005P`)
  * **RS Pro** (`RS-3005P`, `RS-6005P`)

### Зависимости

Все библиотеки автоматически загружаются и статически линкуются через `CMake FetchContent`:
* **[SDL2](https://github.com/libsdl-org/SDL)** (`v2.30.0`)
* **[Dear ImGui](https://github.com/ocornut/imgui)** (`v1.90.4`)
* **[ImPlot](https://github.com/epezent/implot)** (`v0.16`)
* **[ImGuiFileDialog](https://github.com/aiekick/ImGuiFileDialog)** (`v0.6.7`)
* **[serial](https://github.com/wjwwood/serial)**

### Сборка из исходников (Windows)

#### Требования
* Компилятор с поддержкой **C++17**
* **CMake 3.15+**
* **Git**

```bash
# 1. Клонируйте репозиторий
git clone https://github.com/S-LABc/korad-workstation.git
cd KoradWorkstation

# 2. Сгенерируйте проект CMake
cmake -B build -S .

# 3. Соберите Release-версию
cmake --build build --config Release
```

Готовый исполняемый файл (`Korad Workstation 1.0.0.exe`) со статически слинкованными библиотеками будет автоматически скопирован в папку `Release/`.

### Формат файлов профилей (`.csv`)

```csv
Voltage_V,Current_A,Duration_s
1.20,0.030,2.00
2.85,0.100,2.00
3.30,1.000,2.00
5.00,2.000,5.00
```

---

## License / Лицензия

Distributed under the **MIT** License. See `LICENSE` for more information.
