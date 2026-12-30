#include "DecisionService.h"
#include "../../common/utils/Logger.h"

namespace eatdecider {
namespace application {

DecisionService::DecisionService() {}

void DecisionService::init(const QString& dbPath, const QString& apiBaseUrl) {
    m_apiClient = new infrastructure::ApiClient(apiBaseUrl);
    m_lotteryEngine = new domain::LotteryEngine();
}

void DecisionService::createSession(const domain::Location& location, const domain::Filter& filter,
                                   std::function<void(bool, const QString&, const domain::DecisionPool&)> callback)
{
    m_apiClient->createSession(location, filter, [this, callback](bool success, const QString& sessionId, const QList<domain::Poi>& pois) {
        if (success) {
            domain::DecisionPool pool(sessionId, pois);
            m_pools[sessionId] = pool;
            LOG_INFO(QString("Created session %1 with %2 POIs").arg(sessionId).arg(pois.size()));
            callback(true, sessionId, pool);
        } else {
            LOG_ERROR("Failed to create session");
            callback(false, QString(), domain::DecisionPool());
        }
    });
}

void DecisionService::draw(const QString& sessionId,
                          std::function<void(bool, const domain::Poi&, const domain::DecisionPool&)> callback)
{
    if (!m_pools.contains(sessionId)) {
        LOG_ERROR(QString("Session %1 not found").arg(sessionId));
        callback(false, domain::Poi(), domain::DecisionPool());
        return;
    }

    domain::DecisionPool& pool = m_pools[sessionId];
    if (pool.isEmpty()) {
        LOG_WARN(QString("Pool %1 is empty").arg(sessionId));
        callback(false, domain::Poi(), pool);
        return;
    }

    domain::Poi selected = pool.draw();
    LOG_INFO(QString("Drew POI %1 from session %2").arg(selected.name()).arg(sessionId));
    callback(true, selected, pool);
}

void DecisionService::redraw(const QString& sessionId,
                            std::function<void(bool, const domain::Poi&, const domain::DecisionPool&)> callback)
{
    draw(sessionId, callback);
}

void DecisionService::finish(const QString& sessionId, const QString& poiId,
                            std::function<void(bool)> callback)
{
    m_apiClient->finishSession(sessionId, poiId, [this, sessionId, callback](bool success) {
        if (success) {
            m_pools.remove(sessionId);
            LOG_INFO(QString("Finished session %1").arg(sessionId));
        } else {
            LOG_ERROR(QString("Failed to finish session %1").arg(sessionId));
        }
        callback(success);
    });
}

void DecisionService::cancel(const QString& sessionId, std::function<void(bool)> callback)
{
    m_apiClient->cancelSession(sessionId, [this, sessionId, callback](bool success) {
        if (success) {
            m_pools.remove(sessionId);
            LOG_INFO(QString("Cancelled session %1").arg(sessionId));
        } else {
            LOG_ERROR(QString("Failed to cancel session %1").arg(sessionId));
        }
        callback(success);
    });
}

const QString& DecisionService::getSessionId() const {
    return m_sessionId;
}

void DecisionService::setSessionId(const QString& sessionId) {
    m_sessionId = sessionId;
}

}
}