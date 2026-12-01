#include "data_processor.h"
#include <fstream>
#include <iostream>

bool DataProcessor::loadFile(const std::string& path) {
    std::ifstream fin(path);
    if (!fin.is_open()) {
        std::cerr << "Cannot open data file: " << path << '\n';
        return false;
    }

    std::string line;
    size_t added = 0;
    while (std::getline(fin, line)) {
        VesselRecord r;
        if (parseRecord(line, r)) {
            vessels_[r.vesselId].insert(r);
            ++added;
        }
    }
    std::cout << "Loaded records from " << path << ": " << added << '\n';
    return true;
}

void DataProcessor::loadAll(const std::vector<std::string>& paths) {
    for (const auto& p : paths) {
        loadFile(p);
    }
    std::cout << "Total vessels: " << vessels_.size() << "\n\n";
}

void DataProcessor::writeResult(const std::string& outPath) const {
    std::ofstream fout(outPath);
    if (!fout.is_open()) {
        std::cerr << "Cannot open output file: " << outPath << '\n';
        return;
    }

    for (const auto& [id, records] : vessels_) {
        fout << id << '\n';
        // the set iterates in descending time order
        for (const auto& r : records) {
            fout << r << '\n';
        }
        fout << '\n';
    }
    fout.close();
    std::cout << "Result written to " << outPath << '\n';
}