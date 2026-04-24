#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <curl/curl.h>
#include "common.h"

void readFile(const std::string& filename, std::map<std::string, std::string>& attributes, std::string& content) {
    std::ifstream file(filename);
    if (!file.is_open()) 
        return;

    std::string line;
    bool readingContent = false;

    while (std::getline(file, line)) {
        if (!readingContent && line.empty()) {
            readingContent = true;
            continue;
        }

        if (!readingContent) {
            size_t delimiterPos = line.find(':');
            if (delimiterPos != std::string::npos) {
                std::string key = line.substr(0, delimiterPos);
                std::string value = line.substr(delimiterPos + 1);
                
                // (Опционально) Удаление пробелов в начале значения
                if (!value.empty() && value[0] == ' ') value.erase(0, 1);
                attributes[key] = value;
            }
        } else {
            content += line + "\n";
        }
    }
}

int main(int argc, char *argv[]) {
    CURL *curl;
    CURLcode res = CURLE_OK;
    curl_mime *mime;
    curl_mimepart *part;
    struct curl_slist *recipients = NULL;
    struct curl_slist *headers = NULL;
    char  *gmproxy_password = getenv("GMPROXY_PASSWORD"),
          *gmproxy_user = getenv("GMPROXY_USER"),
          *gmproxy_url = getenv("GMPROXY_URL");
    CONFIGURATION config = loadConfig();
    std::map<std::string, std::string> msg_header;
    std::string msg_body;
    std::vector<std::string> files(argv + 1, argv + argc);

    if(config.empty()) {
        std::cerr << "Configuration file not found" << std::endl;
        return 1;
    }

    if(files.empty()) {
        std::cerr << "No input files specified" << std::endl;
        return 1;
    }

    if (config["CURLOPT_PASSWORD"].empty() && gmproxy_password != NULL)
        config["CURLOPT_PASSWORD"] = std::string(gmproxy_password);

    if (config["CURLOPT_USER"].empty() && gmproxy_user != NULL)
        config["CURLOPT_USER"] = std::string(gmproxy_user);

    if (config["CURLOPT_URL"].empty() && gmproxy_url != NULL)
        config["CURLOPT_URL"] = std::string(gmproxy_url);

    curl = curl_easy_init();
    if(!curl) {
        std::cerr << "CURL initialization error " << std::endl;
        return 1;
    }

    curl_easy_setopt(curl, CURLOPT_USERNAME, config["CURLOPT_USERNAME"].c_str());
    curl_easy_setopt(curl, CURLOPT_PASSWORD, config["CURLOPT_PASSWORD"].c_str());
    curl_easy_setopt(curl, CURLOPT_URL,      config["CURLOPT_URL"].c_str());
    curl_easy_setopt(curl, CURLOPT_USE_SSL, (long)CURLUSESSL_ALL);

    mime = curl_mime_init(curl);

    for(std::vector<std::string>::iterator it=files.begin(); it!=files.end(); it++) {
        if(it == files.begin()) {
            readFile(*it, msg_header, msg_body);
            
            if(msg_header["TO"].empty()) {
                std::cerr << "Recipient(s) not specified" << std::endl;
                curl_easy_cleanup(curl);
                return 1;
            }
            part = curl_mime_addpart(mime);
            curl_mime_data(part, msg_body.c_str(), CURL_ZERO_TERMINATED);
            curl_mime_type(part, "text/plain");
        } else {
            part = curl_mime_addpart(mime);
            curl_mime_filedata(part, (*it).c_str());
            curl_mime_encoder(part, "base64");
        }
    }

    recipients = curl_slist_append(recipients, msg_header["TO"].c_str());
    curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);
    curl_easy_setopt(curl, CURLOPT_MAIL_FROM, config["CURLOPT_USERNAME"].c_str());

    headers = curl_slist_append(headers, (std::string("Subject: ") + msg_header["SUBJ"]).c_str());
    headers = curl_slist_append(headers, (std::string("To: ") + msg_header["TO"]).c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

    curl_easy_setopt(curl, CURLOPT_MIMEPOST, mime);    

    res = curl_easy_perform(curl);

    if(res != CURLE_OK)
        std::cerr << "Send error: " << curl_easy_strerror(res) << std::endl;
    else
        std::cout << "Send successfully" << std::endl;

    curl_slist_free_all(recipients);
    curl_easy_cleanup(curl);

    return (res != CURLE_OK) ? 1 : 0;
}
