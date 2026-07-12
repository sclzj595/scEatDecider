#ifndef DOMAIN_POI_H
#define DOMAIN_POI_H

#include <string>

namespace eatdecider {
namespace domain {

class Poi {
public:
    Poi() = default;

    const std::string& id() const;
    const std::string& name() const;
    const std::string& address() const;
    const std::string& category() const;
    const std::string& imageUrl() const;
    double distance() const;
    double rating() const;
    double avgPrice() const;
    double lat() const;
    double lng() const;

    void setId(const std::string& id);
    void setName(const std::string& name);
    void setAddress(const std::string& address);
    void setCategory(const std::string& category);
    void setImageUrl(const std::string& imageUrl);
    void setDistance(double distance);
    void setRating(double rating);
    void setAvgPrice(double avgPrice);
    void setLat(double lat);
    void setLng(double lng);

private:
    std::string m_id;
    std::string m_name;
    std::string m_address;
    std::string m_category;
    std::string m_imageUrl;
    double m_distance = 0.0;
    double m_rating = 0.0;
    double m_avgPrice = 0.0;
    double m_lat = 0.0;
    double m_lng = 0.0;
};

}
}

#endif