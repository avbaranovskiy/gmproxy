# Создаем статическую библиотеку libmy_database.a (или .lib на Windows)
add_library(common STATIC common.cpp common.h)

# Указываем, что текущая папка содержит заголовочные файлы для этой библиотеки
target_include_directories(common PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Если вашей библиотеке тоже нужен JSON для работы, связываем её с сабмодулем
target_link_libraries(common PRIVATE nlohmann_json::nlohmann_json)
