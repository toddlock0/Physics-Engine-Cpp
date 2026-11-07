#pragma once

#include <string>
#include <unordered_map>

class Config
{
public:
    explicit Config(const std::string& path);

    double getNumber(const std::string& name) const;
    int getInteger(const std::string& name) const;
    bool getBoolean(const std::string& name) const;

private:
    std::unordered_map<std::string, std::string> values;
};
