#ifndef IDECISIONSERVICE_H
#define IDECISIONSERVICE_H

#include <QString>
#include <functional>
#include "Location.h"
#include "Filter.h"
#include "Poi.h"
#include "DecisionPool.h"

class IDecisionService
{
public:
    virtual ~IDecisionService() = default;

    virtual void createSession(const Location& location, const Filter& filter,
                               std::function<void(bool, const QString&, const DecisionPool&)> callback) = 0;
    virtual void draw(const QString& sessionId,
                      std::function<void(bool, const Poi&, const DecisionPool&)> callback) = 0;
    virtual void redraw(const QString& sessionId,
                        std::function<void(bool, const Poi&, const DecisionPool&)> callback) = 0;
    virtual void finishSession(const QString& sessionId, const QString& poiId,
                               std::function<void(bool)> callback) = 0;
    virtual void cancelSession(const QString& sessionId,
                               std::function<void(bool)> callback) = 0;
    virtual DecisionPool getPool(const QString& sessionId) = 0;
};

#endif // IDECISIONSERVICE_H