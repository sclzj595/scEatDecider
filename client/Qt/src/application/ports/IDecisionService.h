#ifndef IDecisionService_H
#define IDecisionService_H

#include <QVariantMap>
#include <string>
#include "../../domain/models/Location.h"
#include "../../domain/models/Filter.h"
#include "../../domain/models/Poi.h"

namespace eatdecider {
namespace application {

class IDecisionService {
public:
    virtual ~IDecisionService() = default;
    
    virtual QVariantMap createSession(const domain::Location& location, const domain::Filter& filter) = 0;
    virtual QVariantMap draw(const std::string& sessionId) = 0;
    virtual QVariantMap redraw(const std::string& sessionId) = 0;
    virtual QVariantMap finishSession(const std::string& sessionId) = 0;
    virtual QVariantMap cancelSession(const std::string& sessionId) = 0;
    virtual QVariantMap getPoolStatus(const std::string& sessionId) = 0;
    virtual bool saveHistoryRecord(const domain::Poi& poi) = 0;
};

}
}

#endif