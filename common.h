#ifndef _COMMON_H_INCLUDED
#define _COMMON_H_INCLUDED

#include <string>
#include <map>

typedef std::map<std::string, std::string> CONFIGURATION;
std::string findConfigFile(const std::string& filename);
CONFIGURATION loadConfig();

#endif