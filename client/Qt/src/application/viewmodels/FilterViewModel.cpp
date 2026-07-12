#include "FilterViewModel.h"

namespace eatdecider {
namespace application {

FilterViewModel::FilterViewModel(QObject* parent) : QObject(parent) {}

int FilterViewModel::distance() const {
    return static_cast<int>(m_filter.distance());
}

int FilterViewModel::budget() const {
    return static_cast<int>(m_filter.budget());
}

QString FilterViewModel::category() const {
    return QString::fromStdString(m_filter.category());
}

void FilterViewModel::setDistance(int distance) {
    m_filter.setDistance(static_cast<domain::Filter::DistanceRange>(distance));
    emit distanceChanged();
}

void FilterViewModel::setBudget(int budget) {
    m_filter.setBudget(static_cast<domain::Filter::BudgetRange>(budget));
    emit budgetChanged();
}

void FilterViewModel::setCategory(const QString& category) {
    m_filter.setCategory(category.toStdString());
    emit categoryChanged();
}

domain::Filter FilterViewModel::toFilter() const {
    return m_filter;
}

void FilterViewModel::reset() {
    m_filter.setDistance(domain::Filter::DISTANCE_1KM);
    m_filter.setBudget(domain::Filter::BUDGET_UNLIMITED);
    m_filter.setCategory("");
    emit distanceChanged();
    emit budgetChanged();
    emit categoryChanged();
}

}
}