#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

struct UserData {
    int id;
    std::string username;
    std::string email;
    std::string password_hash;
    std::string created_at;
    bool is_active;
};

int main(int argc, char *argv[]) {
    std::string file_path = "users.json";
    std::ifstream file(file_path);

    if (!file.is_open()) {
        std::cerr << "Cannot open user list: " << file_path << std::endl;
        return 1;
    }

    json j;
    file >> j; // Парсинг JSON из файла

    std::map<std::string, UserData> user_map;

    for (const auto& user : j["users"]) {
        std::string username = user["username"];
        
        UserData data;
        data.id = user["id"];
        data.email = user["email"];
        data.password_hash = user["password_hash"];
        data.created_at = user["created_at"];
        data.is_active = user["is_active"];

        user_map[username] = data;
    }

    // Пример поиска пользователя в map
    std::string search_name = "ivan_ivanov";
    if (user_map.find(search_name) != user_map.end()) {
        std::cout << "Пользователь найден! Email: " << user_map[search_name].email << std::endl;
    } else {
        std::cout << "Пользователь не найден." << std::endl;
    }

    return 0;
}