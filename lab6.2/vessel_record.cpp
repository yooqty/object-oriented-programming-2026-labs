#include "vessel_record.h"
#include <sstream>
#include <iomanip>
#include <ctime>

int VesselRecord::timeSeconds() const {
    // format "DD.MM.YYYY HH:MM"
    std::tm tm{};
    std::istringstream ss(date + " " + time);
    ss >> std::get_time(&tm, "%d.%m.%Y %H:%M");
    if (ss.fail()) return 0;
    tm.tm_isdst = -1;
    return static_cast<int>(std::mktime(&tm));
}

bool VesselRecord::operator<(const VesselRecord& other) const {
    // descending time order
    return timeSeconds() > other.timeSeconds();
}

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
    os << r.latitude << '\t' << r.longitude << '\t'
       << r.speed << '\t' << r.course << '\t'
       << r.date << ' ' << r.time;
    return os;
}