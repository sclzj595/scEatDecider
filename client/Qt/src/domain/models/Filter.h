#ifndef DOMAIN_FILTER_H
#define DOMAIN_FILTER_H

#include <string>

namespace eatdecider {
namespace domain {

class Filter {
public:
    enum DistanceRange {
        DISTANCE_500M,
        DISTANCE_1KM,
        DISTANCE_2KM,
        DISTANCE_5KM,
        DISTANCE_UNLIMITED
    };

    enum BudgetRange {
        BUDGET_LOW,
        BUDGET_MEDIUM,
        BUDGET_HIGH,
        BUDGET_UNLIMITED
    };

    Filter() = default;

    DistanceRange distance() const;
    BudgetRange budget() const;
    const std::string& category() const;

    void setDistance(DistanceRange distance);
    void setBudget(BudgetRange budget);
    void setCategory(const std::string& category);

    double maxDistanceInMeters() const;
    std::string budgetLabel() const;

private:
    DistanceRange m_distance = DISTANCE_1KM;
    BudgetRange m_budget = BUDGET_UNLIMITED;
    std::string m_category;
};

}
}

#endif