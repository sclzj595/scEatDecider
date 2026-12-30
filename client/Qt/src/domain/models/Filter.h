#ifndef FILTER_H
#define FILTER_H

#include <QString>
#include <QJsonObject>

namespace eatdecider {
namespace domain {

class Filter {
public:
    enum DistanceRange {
        DISTANCE_UNLIMITED = -1,
        DISTANCE_500M = 500,
        DISTANCE_1KM = 1000,
        DISTANCE_2KM = 2000,
        DISTANCE_5KM = 5000
    };

    enum BudgetRange {
        BUDGET_UNLIMITED = -1,
        BUDGET_50 = 50,
        BUDGET_100 = 100,
        BUDGET_200 = 200
    };

    Filter() = default;

    int maxDistance() const { return m_maxDistance; }
    int maxBudget() const { return m_maxBudget; }
    QString category() const { return m_category; }

    void setMaxDistance(int distance) { m_maxDistance = distance; }
    void setMaxBudget(int budget) { m_maxBudget = budget; }
    void setCategory(const QString& category) { m_category = category; }

    QJsonObject toJson() const;
    static Filter fromJson(const QJsonObject& obj);

private:
    int m_maxDistance = DISTANCE_UNLIMITED;
    int m_maxBudget = BUDGET_UNLIMITED;
    QString m_category = "全部";
};

}
}

#endif