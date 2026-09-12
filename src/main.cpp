#include <iostream>
#include <fstream>
#include <string>
#include <concepts>
#include <nlohmann/json.hpp>
#include "EmailMessage.hpp"

using json = nlohmann::json;

// концепт ConfigValue, который разрешает только базовые типы:
// либо целое число, либо число с плавающей точкой, либо строку.
template <typename T>
concept ConfigValue = std::integral<T> || std::floating_point<T> || std::same_as<T, std::string>;

// шаблонная функция проверки конфигурационных параметров
template <typename T>
requires ConfigValue<T>
void validate_and_print(const std::string& field_name, const T& value) {
	if constexpr (std::integral<T>) {
		// скомпилируется ТОЛЬКО для целых чисел (цепочка if-else)
		if (field_name == "port" && (value < 1024 || value > 65535)) {
			std::cerr << "  [WARNING] Port " << value << " is out of range!\n";
		}
		std::cout << "  " << field_name << ": " << value << " (Integer verified)\n";
	} else if constexpr (std::same_as<T, std::string>) {
		// Скомпилируется ТОЛЬКО для строк
		if (field_name == "host" && value.empty()) {
			std::cerr << "  [WARNING] Host IP cannot be empty!\n";
		}
		std::cout << "  " << field_name << ": " << value << " (String verified)\n";
	} else {
		// Скомпилируется для всего остального (например, floating_point)
		std::cout << "  " << field_name << ": " << value << " (Other type verified)\n";
	}
}

int main() {
	const std::string config_path = "config.json";
	std::ifstream config_file(config_path);

	if(!config_file.is_open()){
		std::cerr << "Error: failed to open config file at " << config_path;
		return 1;
	}

	try {
		json config = json::parse(config_file);

		std::string host = config.at("networking").at("host").get<std::string>();
		int port = config.at("networking").at("port").get<int>();
		int timeout = config.at("networking").at("timeout_seconds").get<int>();
		long long max_size = config.at("limits").at("max_message_size_bytes").get<long long>();

		std::cout << "[Mail Gateway] Config loaded successfully.\n";

		validate_and_print("host", host);
		validate_and_print("port", port);
		validate_and_print("timeout_Seconds", timeout);
		validate_and_print("max_message_size_bytes", max_size);

	} catch (const json::parse_error& e) {
		std::cerr << "JSON Parsing error: " << e.what() << std::endl;
		return 1;
	} catch (const json::out_of_range& e) {
		std::cerr << "Config missing required field: " << e.what() << std::endl;
		return 1;
	} catch (const std::exception& e) {
		std::cerr << "Unexpected error: " << e.what() << std::endl;
		return 1;
	}

	std::cout << "\n[Mail Gateway] Simulating incomint SMTP DATA stream...\n";
	std::string raw_email = 
		"From: sender@example.com\r\n"
		"To: receiver@example.com\r\n"
		"Subject: Hello from mailgw pet-project\r\n"
		"\r\n"
		"Hi team, this is the body of our email message.\n"
		"It is parsed zero-copy style using std::string_view!";

		EmailMessage msg = EmailParser::parse(raw_email);
		msg.dump();
	return 0;
}