#=== стадия 1: сборка проекта ===
FROM ubuntu:24.04 AS builder

RUN apt-get update && apt-get install -y \
	build-essential \
	cmake \
	git \
	&& rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY CMakeLists.txt ./
COPY config.json ./
COPY src/ ./src/

RUN cmake -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build

#=== стадия 2: компактный образ для запуска и тестов
FROM ubuntu:24.04

WORKDIR /app

COPY --from=builder /app/build/bin/mgw .
COPY --from=builder /app/config.json .

CMD ["./mgw"]
