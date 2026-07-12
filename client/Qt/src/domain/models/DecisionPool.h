#ifndef DOMAIN_DECISION_POOL_H
#define DOMAIN_DECISION_POOL_H

#include <vector>
#include <string>
#include <unordered_set>
#include "Poi.h"

namespace eatdecider {
namespace domain {

class DecisionPool {
public:
    DecisionPool() = default;

    void addCandidate(const Poi& poi);
    void addCandidates(const std::vector<Poi>& pois);
    Poi draw();
    bool isEmpty() const;
    int remainingCount() const;
    int totalCount() const;
    void reset();
    bool contains(const std::string& poiId) const;

private:
    std::vector<Poi> m_candidates;
    std::unordered_set<std::string> m_removedIds;
};

}
}

#endif