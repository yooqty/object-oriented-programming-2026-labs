#include "vessel_record.h"
#include <sstream>

bool parseRecord(const std::string& line, VesselRecord& out) {
    if (line.empty()) return false;

    std::istringstream iss(line);
    VesselRecord tmp;
    if (!(iss >> tmp.recordNumber
              >> tmp.vesselId
              >> tmp.latitude
              >> tmp.longitude
              >> tmp.speed
              >> tmp.course
              >> tmp.age
              >> tmp.date
              >> tmp.time)) {
        return false;
    }
    out = tmp;
    return true;
}

std::ostream& operator<<(std::ostream& os, const VesselRecord& r) {
    os << r.recordNumber << '\t' << r.vesselId << '\t'
       << r.latitude << '\t' << r.longitude << '\t'
       << r.speed << '\t' << r.course << '\t' << r.age << '\t'
       << r.date << ' ' << r.time;
    return os;
}