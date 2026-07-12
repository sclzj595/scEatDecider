#ifndef DOMAIN_PREFERENCE_H
#define DOMAIN_PREFERENCE_H

#include <string>
#include <unordered_map>

namespace eatdecider {
namespace domain {

class Preference {
public:
    Preference() = default;

    const std::string& id() const;
    const std::string& userId() const;
    const std::string& favoriteCategory() const;
    const std::string& preferredBudget() const;
    double maxDistance() const;
    bool enableNotification() const;
    const std::string& notificationTime() const;
    const std::unordered_map<std::string, double>& weightMap() const;

    void setId(const std::string& id);
    void setUserId(const std::string& userId);
    void setFavoriteCategory(const std::string& category);
    void setPreferredBudget(const std::string& budget);
    void setMaxDistance(double distance);
    void setEnableNotification(bool enabled);
    void setNotificationTime(const std::string& time);
    void adjustWeight(const std::string& category, double delta);
    double getWeight(const std::string& category) const;

private:
    std::string m_id;
    std::string m_userId;
    std::string m_favoriteCategory;
    std::string m_preferredBudget;
    double m_maxDistance = 1000.0;
    bool m_enableNotification = false;
    std::string m_notificationTime = "11:30";
    std::unordered_map<std::string, double> m_weightMap;
};

}
}

#endif