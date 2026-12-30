#ifndef DECISIONPOOL_H
#define DECISIONPOOL_H

#include <QString>
#include <QList>
#include "Poi.h"

namespace eatdecider {
namespace domain {

class DecisionPool {
public:
    DecisionPool() = default;
    DecisionPool(const QString& sessionId, const QList<Poi>& pois);

    QString sessionId() const { return m_sessionId; }
    QList<Poi> remainingPois() const { return m_remainingPois; }
    QList<Poi> drawnPois() const { return m_drawnPois; }
    int remainingCount() const { return m_remainingPois.size(); }
    int totalCount() const { return m_totalCount; }

    void setSessionId(const QString& sessionId) { m_sessionId = sessionId; }
    void setPois(const QList<Poi>& pois);

    Poi draw();
    Poi redraw();
    bool isEmpty() const { return m_remainingPois.isEmpty(); }

private:
    QString m_sessionId;
    QList<Poi> m_remainingPois;
    QList<Poi> m_drawnPois;
    int m_totalCount = 0;
};

}
}

#endif