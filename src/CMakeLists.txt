add_executable(mgw main.cpp)

target_link_libraries(mgw PRIVATE nlohmann_json::nlohmann_json)
