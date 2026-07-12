#ifndef DOMAIN_LOCATION_H
#define DOMAIN_LOCATION_H

#include <string>

namespace eatdecider {
namespace domain {

class Location {
public:
    Location() = default;
    Location(double lat, double lng, const std::string& name = "");

    double lat() const;
    double lng() const;
    const std::string& name() const;

    void setLat(double lat);
    void setLng(double lng);
    void setName(const std::string& name);

    bool isValid() const;
    std::string toString() const;

private:
    double m_lat = 0.0;
    double m_lng = 0.0;
    std::string m_name;
};

}
}

#endif