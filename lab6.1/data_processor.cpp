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
            records_.push_back(r);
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
    std::cout << "Total records: " << records_.size() << "\n\n";
}

void DataProcessor::analyze() const {
    std::set<int> japanSeaOnly;
    std::set<int> pacificOnly;
    std::set<int> crossed;

    struct Presence {
        bool inJapan   = false;
        bool inPacific = false;
    };
    std::map<int, Presence> presence;

    for (const auto& r : records_) {
        Presence& p = presence[r.vesselId];
        if (r.longitude < SEA_BORDER_LONGITUDE)
            p.inJapan = true;
        else
            p.inPacific = true;
    }

    for (const auto& [id, p] : presence) {
        if (p.inJapan && p.inPacific)
            crossed.insert(id);
        else if (p.inJapan)
            japanSeaOnly.insert(id);
        else if (p.inPacific)
            pacificOnly.insert(id);
    }

    auto printSet = [](const char* title, const std::set<int>& s) {
        std::cout << title << " (" << s.size() << " vessels):\n";
        for (int id : s) std::cout << "  " << id;
        std::cout << "\n\n";
    };

    printSet("Only in the Sea of Japan", japanSeaOnly);
    printSet("Only in the Pacific Ocean", pacificOnly);
    printSet("Crossed between the seas", crossed);
}