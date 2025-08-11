#pragma once
#include <string>

class SecretManager {
public:
    static bool storeHomeDir(const std::string& path);
    static bool getHomeDir(std::string& outPath);
    static bool deleteHomeDir();
};