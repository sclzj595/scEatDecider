#ifndef POI_H
#define POI_H

#include <QString>
#include <QJsonObject>
#include "Location.h"

namespace eatdecider {
namespace domain {

class Poi {
public:
    Poi() = default;
    Poi(const QString& id, const QString& name, const QString& category,
        double rating, int distance, double pricePerPerson,
        const Location& location);

    QString id() const { return m_id; }
    QString name() const { return m_name; }
    QString category() const { return m_category; }
    double rating() const { return m_rating; }
    double distance() const { return m_distance; }
    double pricePerPerson() const { return m_pricePerPerson; }
    Location location() const { return m_location; }

    void setId(const QString& id) { m_id = id; }
    void setName(const QString& name) { m_name = name; }
    void setCategory(const QString& category) { m_category = category; }
    void setRating(double rating) { m_rating = rating; }
    void setDistance(double distance) { m_distance = distance; }
    void setPricePerPerson(double price) { m_pricePerPerson = price; }
    void setLocation(const Location& location) { m_location = location; }

    QJsonObject toJson() const;
    static Poi fromJson(const QJsonObject& obj);

    bool isValid() const { return !m_id.isEmpty() && !m_name.isEmpty(); }

    bool operator==(const Poi& other) const {
        return m_id == other.m_id;
    }

private:
    QString m_id;
    QString m_name;
    QString m_category;
    double m_rating = 0;
    int m_distance = 0;
    double m_pricePerPerson = 0;
    Location m_location;
};

}
}

#endif