# Создаем исполняемый файл app_server
add_executable(imap-rly main.cpp)

# Связываем сервер с вашей библиотекой БД и библиотекой JSON
# CMake сам пробросит все нужные пути к заголовочным файлам (.hpp)
target_link_libraries(imap-rly PRIVATE common nlohmann_json::nlohmann_json)
