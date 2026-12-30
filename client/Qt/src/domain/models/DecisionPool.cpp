#include "DecisionPool.h"
#include "../engine/LotteryEngine.h"

namespace eatdecider {
namespace domain {

DecisionPool::DecisionPool(const QString& sessionId, const QList<Poi>& pois)
    : m_sessionId(sessionId), m_remainingPois(pois), m_totalCount(pois.size())
{
}

void DecisionPool::setPois(const QList<Poi>& pois) {
    m_remainingPois = pois;
    m_drawnPois.clear();
    m_totalCount = pois.size();
}

Poi DecisionPool::draw() {
    if (m_remainingPois.isEmpty()) {
        return Poi();
    }

    LotteryEngine engine;
    Poi selected = engine.draw(m_remainingPois);
    m_remainingPois.removeOne(selected);
    m_drawnPois.append(selected);
    return selected;
}

Poi DecisionPool::redraw() {
    return draw();
}

}
}