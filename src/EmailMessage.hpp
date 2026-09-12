#pragma once
#include <string_view>
#include <optional>
#include <unordered_map>
#include <iostream>

//структура, предстваляющая распарсенное email-сообщение
//хранит string_view, а следовательея валидна до тех пор,
//пока существует оригинальный буфер с телом сообщения

struct EmailMessage {
	std::unordered_map<std::string_view, std::string_view> headers;
	std::optional<std::string_view> subject;
	std::string_view body;

	void dump() const {
		std::cout << "[EmailMessage dump]:\n";
		for (const auto& [key, value] : headers) {
			std::cout << " Header -> " << key << ": " << value << "\n";
		}
		std::cout << " Subject: " << (subject ? *subject : "(No subject)") << "\n";
		std::cout << " Body size: " << body.size() << " bytes\n";
	}
};

//Простейший SMTP-парсер
class EmailParser {
public:
	static EmailMessage parse(std::string_view raw_data) {
		EmailMessage msg;
		std::string_view headers;

		size_t delimiter_len = 4;
		size_t body_postion = raw_data.find("\r\n\r\n");

		if (body_postion == std::string_view::npos) {
			body_postion = raw_data.find("\n\n");
			delimiter_len = 2;
		}

		if (body_postion == std::string_view::npos) {
			headers = raw_data;
		} else {
			headers = raw_data.substr(0, body_postion);
			msg.body = raw_data.substr(body_postion + delimiter_len);
		}

		size_t start = 0;
		while (start < headers.size()) {
			size_t end = headers.find('\n', start);
			if (end == std::string_view::npos)
				end = headers.size();

			std::string_view line = headers.substr(start, end - start);
			if (!line.empty() && line.back() == '\r')
				line.remove_suffix(1);
			
			size_t colon_pos = line.find(':');
			if(colon_pos != std::string_view::npos) {
				std::string_view key = line.substr(0, colon_pos);
				std::string_view value = line.substr(colon_pos + 1);

				while (!value.empty() && value.front() == ' ')
					value.remove_prefix(1);

				msg.headers[key] = value;

				if (key == "Subject" || key == "subject") {
					msg.subject = value;
				}
			}
			start = end + 1;
		}

		return msg;
	}
};