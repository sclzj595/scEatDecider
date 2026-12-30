#ifndef LOCATION_H
#define LOCATION_H

#include <QString>

namespace eatdecider {
namespace domain {

class Location {
public:
    Location() = default;
    Location(double lat, double lng, const QString& address = QString());

    double lat() const { return m_lat; }
    double lng() const { return m_lng; }
    QString address() const { return m_address; }

    void setLat(double lat) { m_lat = lat; }
    void setLng(double lng) { m_lng = lng; }
    void setAddress(const QString& address) { m_address = address; }

    bool isValid() const { return m_lat != 0 && m_lng != 0; }

private:
    double m_lat = 0;
    double m_lng = 0;
    QString m_address;
};

}
}

#endif