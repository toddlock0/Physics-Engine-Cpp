#include "Config.hpp"

#include <fstream>
#include <stdexcept>
#include <string>

namespace
{
std::string trim(const std::string& value)
{
    const std::size_t first = value.find_first_not_of(" \t\r\n");
    if (first == std::string::npos)
    {
        return {};
    }

    const std::size_t last = value.find_last_not_of(" \t\r\n");
    return value.substr(first, last - first + 1);
}
}

Config::Config(const std::string& path)
{
    std::ifstream file(path);
    if (!file)
    {
        throw std::runtime_error("Unable to open config file: " + path);
    }

    std::string line;
    while (std::getline(file, line))
    {
        line = trim(line);
        if (line.empty() || line == "{" || line == "}")
        {
            continue;
        }

        if (line.back() == ',')
        {
            line.pop_back();
        }

        const std::size_t separator = line.find(':');
        if (separator == std::string::npos)
        {
            throw std::runtime_error("Invalid config entry: " + line);
        }

        const std::string key = trim(line.substr(0, separator));
        const std::string value = trim(line.substr(separator + 1));
        if (key.size() < 2 || key.front() != '"' || key.back() != '"' || value.empty())
        {
            throw std::runtime_error("Invalid config entry: " + line);
        }

        values[key.substr(1, key.size() - 2)] = value;
    }
}

double Config::getNumber(const std::string& name) const
{
    const auto value = values.find(name);
    if (value == values.end())
    {
        throw std::runtime_error("Missing numeric config value: " + name);
    }

    try
    {
        std::size_t charactersRead = 0;
        const double result = std::stod(value->second, &charactersRead);
        if (charactersRead != value->second.size())
        {
            throw std::invalid_argument("trailing characters");
        }
        return result;
    }
    catch (const std::exception&)
    {
        throw std::runtime_error("Invalid numeric config value: " + name);
    }
}

int Config::getInteger(const std::string& name) const
{
    return static_cast<int>(getNumber(name));
}

bool Config::getBoolean(const std::string& name) const
{
    const auto value = values.find(name);
    if (value == values.end())
    {
        throw std::runtime_error("Missing boolean config value: " + name);
    }
    if (value->second == "true")
    {
        return true;
    }
    if (value->second == "false")
    {
        return false;
    }
    throw std::runtime_error("Invalid boolean config value: " + name);
}
