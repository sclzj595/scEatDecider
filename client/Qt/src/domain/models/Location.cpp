#include "Location.h"
#include <sstream>

namespace eatdecider {
namespace domain {

Location::Location(double lat, double lng, const std::string& name)
    : m_lat(lat), m_lng(lng), m_name(name) {}

double Location::lat() const { return m_lat; }
double Location::lng() const { return m_lng; }
const std::string& Location::name() const { return m_name; }

void Location::setLat(double lat) { m_lat = lat; }
void Location::setLng(double lng) { m_lng = lng; }
void Location::setName(const std::string& name) { m_name = name; }

bool Location::isValid() const {
    return m_lat >= -90 && m_lat <= 90 && m_lng >= -180 && m_lng <= 180;
}

std::string Location::toString() const {
    std::ostringstream oss;
    oss << m_lat << ", " << m_lng;
    return oss.str();
}

}
}