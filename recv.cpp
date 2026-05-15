#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>

#include <curl/curl.h>

#include "common.h"

// Универсальная функция обратного вызова
size_t write_callback(char* ptr, size_t size, size_t nmemb, void* userdata) {
    size_t total_size = size * nmemb;
    
    if (userdata != nullptr) {
        // Если указатель задан, приводим его к ofstream* и пишем в файл
        std::ofstream* file = static_cast<std::ofstream*>(userdata);
        file->write(ptr, total_size);
    } else {
        // Если указатель NULL, выводим данные в консоль
        std::cout.write(ptr, total_size);
    }
    
    return total_size;
}

int main(int argc, char* argv[]) {
    std::string password;
    CONFIGURATION config = loadConfig();

    if(config.empty()) {
        std::cerr << "Configuration not found" << std::endl;
        return 1;
    }    

    std::string uid = "";
    std::string filename = "";
    std::ofstream out_file;
    void* userdata_ptr = nullptr;

    // Разбор аргументов командной строки
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "-o" && i + 1 < argc) {
            filename = argv[++i]; // Берем следующий аргумент как имя файла
        } else {
            uid = arg; // Любой другой аргумент считаем за UID писем
        }
    }

    // Если задана опция -o, открываем файл и настраиваем указатель контекста
    if (!filename.empty()) {
        out_file.open(filename, std::ios::binary);
        if (!out_file.is_open()) {
            std::cerr << "Ошибка: Не удалось открыть файл для записи: " << filename << std::endl;
            return 1;
        }
        userdata_ptr = &out_file; // Передаем адрес объекта файла
    }    

    CURL* curl = curl_easy_init();
    if (!curl) return 1;

    std::string base_url = config["CURLOPT_URL_RECV"]+"/INBOX";
    std::string target_url;

    curl_easy_setopt(curl, CURLOPT_USERNAME, config["CURLOPT_USERNAME"].c_str());
    curl_easy_setopt(curl, CURLOPT_PASSWORD, config["CURLOPT_PASSWORD"].c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, userdata_ptr);

    if (!uid.empty()) {
        // Скачивание конкретного письма по UID через секцию TEXT
        target_url = base_url + "/;UID=" + uid + ";section=TEXT";
        curl_easy_setopt(curl, CURLOPT_URL, target_url.c_str());
    } else {
        // Запрос списка всех UID
        std::cout << "[INFO] CURLOPT_URL: " << base_url << "\n";
        curl_easy_setopt(curl, CURLOPT_URL, base_url.c_str());
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "UID SEARCH ALL");
    }

    CURLcode res = curl_easy_perform(curl);

    if (res != CURLE_OK) {
        std::cerr << "\nОшибка выполнения запроса: " << curl_easy_strerror(res) << std::endl;
    }

    if (out_file.is_open()) {
        out_file.close();
    }    
    curl_easy_cleanup(curl);

    return 0;
}
