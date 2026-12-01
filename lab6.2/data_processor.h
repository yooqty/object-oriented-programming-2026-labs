#pragma once
#include "vessel_record.h"
#include <map>
#include <set>
#include <string>
#include <vector>

using VesselMap = std::map<int, std::set<VesselRecord>>;

class DataProcessor {
public:
    bool loadFile(const std::string& path);

    void loadAll(const std::vector<std::string>& paths);

    void writeResult(const std::string& outPath) const;

    size_t vesselCount() const { return vessels_.size(); }

private:
    VesselMap vessels_;
};