#include <iostream>
#include <fstream>
#include <filesystem>
#include <cstdlib> // для getenv
#include <algorithm>

#include "common.h"

namespace fs = std::filesystem;

std::string findConfigFile(const std::string& filename) {
    fs::path currentPath = fs::current_path() / filename;
    if (fs::exists(currentPath)) {
        return fs::absolute(currentPath).string();
    }

    const char* homeDir = std::getenv("HOME");
    if (homeDir != nullptr) {
        fs::path homePath = fs::path(homeDir) / filename;
        if (fs::exists(homePath)) {
            return fs::absolute(homePath).string();
        }
    }
    return "";
}

CONFIGURATION loadConfig() {
    CONFIGURATION config;
    const std::string configPath = findConfigFile("gmproxy.conf");

    if(configPath.empty())
        return config;

    std::ifstream file(configPath);
    
    if (!file.is_open()) 
        return config;

    std::string line;
    while (std::getline(file, line)) {
        line.erase(0, line.find_first_not_of(" \t\r\n"));
        line.erase(line.find_last_not_of(" \t\r\n") + 1);

        if (line.empty() || line[0] == '#') continue;

        size_t delimiterPos = line.find('=');
        if (delimiterPos != std::string::npos) {
            std::string key = line.substr(0, delimiterPos);
            std::string value = line.substr(delimiterPos + 1);

            // Очистка ключа и значения от пробелов вокруг '='
            key.erase(key.find_last_not_of(" \t") + 1);
            value.erase(0, value.find_first_not_of(" \t"));

            config[key] = value;
        }
    }

    return config;
}


