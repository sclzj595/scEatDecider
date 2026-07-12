#include "Poi.h"

namespace eatdecider {
namespace domain {

const std::string& Poi::id() const { return m_id; }
const std::string& Poi::name() const { return m_name; }
const std::string& Poi::address() const { return m_address; }
const std::string& Poi::category() const { return m_category; }
const std::string& Poi::imageUrl() const { return m_imageUrl; }
double Poi::distance() const { return m_distance; }
double Poi::rating() const { return m_rating; }
double Poi::avgPrice() const { return m_avgPrice; }
double Poi::lat() const { return m_lat; }
double Poi::lng() const { return m_lng; }

void Poi::setId(const std::string& id) { m_id = id; }
void Poi::setName(const std::string& name) { m_name = name; }
void Poi::setAddress(const std::string& address) { m_address = address; }
void Poi::setCategory(const std::string& category) { m_category = category; }
void Poi::setImageUrl(const std::string& imageUrl) { m_imageUrl = imageUrl; }
void Poi::setDistance(double distance) { m_distance = distance; }
void Poi::setRating(double rating) { m_rating = rating; }
void Poi::setAvgPrice(double avgPrice) { m_avgPrice = avgPrice; }
void Poi::setLat(double lat) { m_lat = lat; }
void Poi::setLng(double lng) { m_lng = lng; }

}
}