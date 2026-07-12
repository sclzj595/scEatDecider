#include "Preference.h"

namespace eatdecider {
namespace domain {

const std::string& Preference::id() const { return m_id; }
const std::string& Preference::userId() const { return m_userId; }
const std::string& Preference::favoriteCategory() const { return m_favoriteCategory; }
const std::string& Preference::preferredBudget() const { return m_preferredBudget; }
double Preference::maxDistance() const { return m_maxDistance; }
bool Preference::enableNotification() const { return m_enableNotification; }
const std::string& Preference::notificationTime() const { return m_notificationTime; }
const std::unordered_map<std::string, double>& Preference::weightMap() const { return m_weightMap; }

void Preference::setId(const std::string& id) { m_id = id; }
void Preference::setUserId(const std::string& userId) { m_userId = userId; }
void Preference::setFavoriteCategory(const std::string& category) { m_favoriteCategory = category; }
void Preference::setPreferredBudget(const std::string& budget) { m_preferredBudget = budget; }
void Preference::setMaxDistance(double distance) { m_maxDistance = distance; }
void Preference::setEnableNotification(bool enabled) { m_enableNotification = enabled; }
void Preference::setNotificationTime(const std::string& time) { m_notificationTime = time; }

void Preference::adjustWeight(const std::string& category, double delta) {
    m_weightMap[category] += delta;
}

double Preference::getWeight(const std::string& category) const {
    auto it = m_weightMap.find(category);
    return it != m_weightMap.end() ? it->second : 0.0;
}

}
}