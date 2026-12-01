#pragma once
#include "vessel_record.h"
#include <vector>
#include <set>
#include <map>
#include <string>

// longitude boundary between the sea of japan and the pacific ocean
constexpr double SEA_BORDER_LONGITUDE = 140.96385;

class DataProcessor {
public:
    bool loadFile(const std::string& path);

    void loadAll(const std::vector<std::string>& paths);

    void analyze() const;

    size_t recordCount() const { return records_.size(); }

private:
    std::vector<VesselRecord> records_;
};