#include "FilterViewModel.h"

namespace eatdecider {
namespace application {

FilterViewModel::FilterViewModel(QObject* parent) : QObject(parent) {}

int FilterViewModel::distance() const {
    return m_filter.maxDistance();
}

int FilterViewModel::budget() const {
    return m_filter.maxBudget();
}

QString FilterViewModel::category() const {
    return m_filter.category();
}

void FilterViewModel::setDistance(int distance) {
    m_filter.setMaxDistance(distance);
    emit distanceChanged();
}

void FilterViewModel::setBudget(int budget) {
    m_filter.setMaxBudget(budget);
    emit budgetChanged();
}

void FilterViewModel::setCategory(const QString& category) {
    m_filter.setCategory(category);
    emit categoryChanged();
}

domain::Filter FilterViewModel::toFilter() const {
    return m_filter;
}

void FilterViewModel::reset() {
    m_filter.setMaxDistance(domain::Filter::DISTANCE_UNLIMITED);
    m_filter.setMaxBudget(domain::Filter::BUDGET_UNLIMITED);
    m_filter.setCategory("全部");
    emit distanceChanged();
    emit budgetChanged();
    emit categoryChanged();
}

}
}