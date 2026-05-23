# Builder
FROM ubuntu:22.04 AS builder

ENV DEBIAN_FRONTEND=noninteractive

# Устанавливаем всё необходимое для компиляции
RUN apt-get update && apt-get install -y \
    g++ \
    cmake \
    make \
    wget \
    ca-certificates \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY CMakeLists.txt ./
COPY src/ ./src/
COPY tests/ ./tests/

# Конфигурируем И собираем проект
RUN mkdir build && cd build && cmake .. && cmake --build .

# Runtime
FROM ubuntu:22.04

RUN apt-get update && apt-get install -y \
    locales \
    && rm -rf /var/lib/apt/lists/* \
    && locale-gen ru_RU.UTF-8

ENV LANG=ru_RU.UTF-8
ENV LC_ALL=ru_RU.UTF-8

WORKDIR /app

# Копируем собранный бинарник из builder-образа
COPY --from=builder /app/build/SensorParser /app/SensorParser

# Копируем конфиг (он нужен при запуске)
COPY config.json /app/config.json

# Точка входа: бинарник, а файлы передаем через CMD или docker run
ENTRYPOINT ["/app/SensorParser"]