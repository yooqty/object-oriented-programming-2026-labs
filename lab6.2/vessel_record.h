#pragma once
#include <string>
#include <iostream>

struct VesselRecord {
    long long   recordNumber = 0;
    int         vesselId     = 0;
    double      latitude     = 0.0;
    double      longitude    = 0.0;
    int         speed        = 0; // knots * 10
    int         course       = 0; // degrees
    int         age          = 0; // data age in minutes
    std::string date;
    std::string time;

    int timeSeconds() const;

    bool operator<(const VesselRecord& other) const;
};

bool parseRecord(const std::string& line, VesselRecord& out);

std::ostream& operator<<(std::ostream& os, const VesselRecord& r);