# SensorParser

Парсер телеметрии для извлечения метрик из текстовых файлов на основе правил из config.json. 
Программа собирает показания датчиков, находит их глобальные минимумы и максимумы (с учетом приведения единиц измерения) и выводит итоговый отчет в консоль.

Ошибки формата в файлах не прерывают работу парсера, а выводятся в stderr как предупреждения. Обработка файлов распараллелена для ускорения работы на больших объемах данных.

## Быстрый запуск (Copy-Paste инструкции)

### Для Windows (Командная строка cmd)
Откройте `cmd.exe`, скопируйте блок ниже целиком, вставьте в консоль и нажмите Enter:

```cmd
git clone https://github.com/Th3K3rn3l/Citadel.git
cd Citadel
mkdir build
cd build
cmake ..
cmake --build .
cd ..
python scripts/generate_data.py
build\Debug\SensorParser.exe data\file1.txt data\file2.txt
```

### Для Linux / macOS (Terminal)
Откройте терминал, скопируйте блок ниже целиком, вставьте и нажмите Enter:

```bash
git clone https://github.com/Th3K3rn3l/Citadel.git
cd Citadel
mkdir build && cd build
cmake ..
cmake --build .
cd ..
python3 scripts/generate_data.py
./build/SensorParser data/*.txt
```

---

## Запуск через Docker (Полный цикл с нуля)

Полный набор команд для клонирования проекта, генерации тестовых данных, сборки Docker-образа на базе Ubuntu и запуска парсера внутри контейнера.

### На Linux (с использованием sudo)
Скопируйте блок целиком, вставьте в терминал и нажмите Enter:

```bash
git clone https://github.com/Th3K3rn3l/Citadel.git
cd Citadel
python3 scripts/generate_data.py
sudo docker build -t sensor-parser . && sudo docker run --rm -v $(pwd)/data:/app/data sensor-parser /app/data/file1.txt /app/data/file2.txt
```

### На Windows / macOS (Docker Desktop)
Скопируйте блок целиком, вставьте в терминал (PowerShell / Git Bash) и нажмите Enter:

```bash
git clone https://github.com/Th3K3rn3l/Citadel.git
cd Citadel
python scripts/generate_data.py
docker build -t sensor-parser . && docker run --rm -v $(pwd)/data:/app/data sensor-parser /app/data/file1.txt /app/data/file2.txt
```

---

## Генерация тестовых данных (Отдельно)

В проекте есть вспомогательный скрипт на Python для создания тестовых логов, подходящих под текущий config.json:

```bash
python3 scripts/generate_data.py
```

## Запуск тестов

### Windows (cmd)
```cmd
cd build
Debug\SensorTests.exe
```

### Linux / macOS
```bash
cd build
./SensorTests
```