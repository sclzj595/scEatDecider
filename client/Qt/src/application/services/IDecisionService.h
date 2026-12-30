#ifndef IDECISION_SERVICE_H
#define IDECISION_SERVICE_H

#include "../../domain/models/Location.h"
#include "../../domain/models/Filter.h"
#include "../../domain/models/Poi.h"
#include "../../domain/models/DecisionPool.h"
#include <functional>
#include <QString>

namespace eatdecider {
namespace application {

class IDecisionService {
public:
    virtual ~IDecisionService() = default;
    
    virtual void createSession(const domain::Location& location, const domain::Filter& filter,
                               std::function<void(bool, const QString&, const domain::DecisionPool&)> callback) = 0;
    
    virtual void draw(const QString& sessionId,
                      std::function<void(bool, const domain::Poi&, const domain::DecisionPool&)> callback) = 0;
    
    virtual void redraw(const QString& sessionId,
                        std::function<void(bool, const domain::Poi&, const domain::DecisionPool&)> callback) = 0;
    
    virtual void finish(const QString& sessionId, const QString& poiId,
                        std::function<void(bool)> callback) = 0;
    
    virtual void cancel(const QString& sessionId, std::function<void(bool)> callback) = 0;
    
    virtual const QString& getSessionId() const = 0;
    virtual void setSessionId(const QString& sessionId) = 0;
};

}
}

#endif