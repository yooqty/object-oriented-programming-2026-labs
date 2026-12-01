#include "config_reader.h"
#include "data_processor.h"
#include <iostream>

int main(int argc, char** argv) {
    std::string configPath = (argc > 1) ? argv[1] : "config.txt";

    std::vector<std::string> dataFiles = readConfig(configPath);
    if (dataFiles.empty()) {
        std::cerr << "Data file list is empty. Check " << configPath << '\n';
        return 1;
    }

    DataProcessor processor;
    processor.loadAll(dataFiles);
    processor.writeResult("result.txt");

    return 0;
}