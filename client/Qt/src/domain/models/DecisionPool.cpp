#include "DecisionPool.h"
#include <random>
#include <stdexcept>

namespace eatdecider {
namespace domain {

void DecisionPool::addCandidate(const Poi& poi) {
    if (m_removedIds.find(poi.id()) == m_removedIds.end()) {
        m_candidates.push_back(poi);
    }
}

void DecisionPool::addCandidates(const std::vector<Poi>& pois) {
    for (const auto& poi : pois) {
        addCandidate(poi);
    }
}

Poi DecisionPool::draw() {
    if (isEmpty()) {
        throw std::runtime_error("Decision pool is empty");
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, static_cast<int>(m_candidates.size()) - 1);

    int index = dist(gen);
    Poi result = m_candidates[index];
    m_candidates.erase(m_candidates.begin() + index);
    m_removedIds.insert(result.id());
    return result;
}

bool DecisionPool::isEmpty() const {
    return m_candidates.empty();
}

int DecisionPool::remainingCount() const {
    return static_cast<int>(m_candidates.size());
}

int DecisionPool::totalCount() const {
    return static_cast<int>(m_candidates.size()) + static_cast<int>(m_removedIds.size());
}

void DecisionPool::reset() {
    m_candidates.clear();
    m_removedIds.clear();
}

bool DecisionPool::contains(const std::string& poiId) const {
    return m_removedIds.find(poiId) == m_removedIds.end();
}

}
}