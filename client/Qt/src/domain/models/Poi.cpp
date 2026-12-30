#include "Poi.h"

namespace eatdecider {
namespace domain {

Poi::Poi(const QString& id, const QString& name, const QString& category,
         double rating, int distance, double pricePerPerson,
         const Location& location)
    : m_id(id), m_name(name), m_category(category),
      m_rating(rating), m_distance(distance),
      m_pricePerPerson(pricePerPerson), m_location(location)
{
}

QJsonObject Poi::toJson() const {
    QJsonObject obj;
    obj["id"] = m_id;
    obj["name"] = m_name;
    obj["category"] = m_category;
    obj["rating"] = m_rating;
    obj["distance"] = m_distance;
    obj["pricePerPerson"] = m_pricePerPerson;
    obj["location"] = QJsonObject({
        {"lat", m_location.lat()},
        {"lng", m_location.lng()},
        {"address", m_location.address()}
    });
    return obj;
}

Poi Poi::fromJson(const QJsonObject& obj) {
    Poi poi;
    poi.m_id = obj["id"].toString();
    poi.m_name = obj["name"].toString();
    poi.m_category = obj["category"].toString();
    poi.m_rating = obj["rating"].toDouble();
    poi.m_distance = obj["distance"].toDouble();
    poi.m_pricePerPerson = obj["price"].toDouble() > 0 ? obj["price"].toDouble() : obj["pricePerPerson"].toDouble();
    
    QJsonObject locObj = obj["location"].toObject();
    poi.m_location.setLat(locObj["lat"].toDouble());
    poi.m_location.setLng(locObj["lng"].toDouble());
    poi.m_location.setAddress(locObj["address"].toString());
    
    return poi;
}

}
}