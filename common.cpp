#include <iostream>
#include <fstream>
#include <filesystem>
#include <cstdlib> // для getenv
#include <algorithm>

#include "common.h"

namespace fs = std::filesystem;

#include <iostream>
#include <string>
#include <map>
#include <fstream>
#include <cstdlib>
#include <cctype>

typedef std::map<std::string, std::string> CONFIGURATION;

// Вспомогательная функция для удаления пробелов в начале и конце строки
std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

static bool read_password_from_home(std::string& password) {
    const char* home_dir = std::getenv("HOME");
    if (!home_dir) return false;
    
    std::ifstream pass_file(std::string(home_dir) + "/.mailpass");
    if (!pass_file.is_open()) return false;
    
    if (std::getline(pass_file, password)) {
        while (!password.empty() && (password.back() == '\n' || password.back() == '\r')) {
            password.pop_back();
        }
        return true;
    }
    return false;
}

CONFIGURATION loadConfig() {
    CONFIGURATION config;
    std::string fileName = "mailgw.conf";
    std::string finalPath = fileName;
    
    // 1. Проверяем файл в текущем каталоге
    std::ifstream file(finalPath);
    
    // 2. Если в текущем каталоге нет, ищем в домашнем каталоге (~/)
    if (!file.is_open()) {
        const char* home_dir = std::getenv("HOME");
        if (home_dir) {
            finalPath = std::string(home_dir) + "/" + fileName;
            file.open(finalPath);
        }
    }

    // Если файл успешно открыт (неважно где), парсим его
    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            line = trim(line);
            
            // Пропускаем пустые строки и комментарии (#)
            if (line.empty() || line[0] == '#') continue;

            size_t delim_pos = line.find('=');
            if (delim_pos != std::string::npos) {
                std::string key = trim(line.substr(0, delim_pos));
                std::string value = trim(line.substr(delim_pos + 1));
                
                if (!key.empty()) {
                    config[key] = value;
                }
            }
        }
        file.close();
        std::cout << "[INFO] Конфигурация успешно загружена из: " << finalPath << "\n";
    } else {
        std::cout << "[WARN] Конфигурационный файл не найден ни в текущем, ни в домашнем каталоге (" << finalPath << ").\n";
    }

    // 3. Заменяем значения переменными окружения, если они существуют
    for (auto& [key, value] : config) {
        const char* env_value = std::getenv(key.c_str());
        if (env_value) {
            value = std::string(env_value);
            std::cout << "[INFO] Значение для ключа '" << key << "' переопределено переменной окружения.\n";
        }
    }

    std::string passwd;
    if (read_password_from_home (passwd))
        config["CURLOPT_PASSWORD"] = passwd;

    return config;
}


