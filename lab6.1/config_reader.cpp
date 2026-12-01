#include "config_reader.h"
#include <fstream>
#include <iostream>

std::vector<std::string> readConfig(const std::string& configPath) {
    std::vector<std::string> paths;
    std::ifstream fin(configPath);
    if (!fin.is_open()) {
        std::cerr << "Cannot open config file: " << configPath << '\n';
        return paths;
    }

    std::string line;
    while (std::getline(fin, line)) {
        while (!line.empty() && (line.back() == '\r' || line.back() == ' '))
            line.pop_back();
        size_t start = line.find_first_not_of(" \t");
        if (start == std::string::npos) continue; // skip empty lines
        paths.push_back(line.substr(start));
    }
    return paths;
}