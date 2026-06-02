cmake_minimum_required(VERSION 3.14)
project(MultiAppProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. Подключаем внешние зависимости (сабмодули)
add_subdirectory(third_party/json)

# 2. Подключаем ваши внутренние статические библиотеки
add_subdirectory(libs/common)

# 3. Подключаем ваши конечные программы
add_subdirectory(apps/imap-rly)
add_subdirectory(apps/smtp-fwd)
