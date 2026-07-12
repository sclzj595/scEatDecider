#include "Filter.h"

namespace eatdecider {
namespace domain {

Filter::DistanceRange Filter::distance() const { return m_distance; }
Filter::BudgetRange Filter::budget() const { return m_budget; }
const std::string& Filter::category() const { return m_category; }

void Filter::setDistance(DistanceRange distance) { m_distance = distance; }
void Filter::setBudget(BudgetRange budget) { m_budget = budget; }
void Filter::setCategory(const std::string& category) { m_category = category; }

double Filter::maxDistanceInMeters() const {
    switch (m_distance) {
    case DISTANCE_500M: return 500.0;
    case DISTANCE_1KM: return 1000.0;
    case DISTANCE_2KM: return 2000.0;
    case DISTANCE_5KM: return 5000.0;
    default: return 999999.0;
    }
}

std::string Filter::budgetLabel() const {
    switch (m_budget) {
    case BUDGET_LOW: return "低";
    case BUDGET_MEDIUM: return "中";
    case BUDGET_HIGH: return "高";
    default: return "不限";
    }
}

}
}