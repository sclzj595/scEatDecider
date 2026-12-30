#include "Filter.h"

namespace eatdecider {
namespace domain {

QJsonObject Filter::toJson() const {
    QJsonObject obj;
    obj["maxDistance"] = m_maxDistance;
    obj["maxBudget"] = m_maxBudget;
    obj["category"] = m_category;
    return obj;
}

Filter Filter::fromJson(const QJsonObject& obj) {
    Filter filter;
    filter.m_maxDistance = obj["maxDistance"].toInt();
    filter.m_maxBudget = obj["maxBudget"].toInt();
    filter.m_category = obj["category"].toString();
    return filter;
}

}
}