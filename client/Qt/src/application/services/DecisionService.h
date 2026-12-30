#ifndef DECISIONSERVICE_H
#define DECISIONSERVICE_H

#include "IDecisionService.h"
#include "../../infrastructure/http/ApiClient.h"
#include "../../domain/engine/LotteryEngine.h"
#include <QMap>

namespace eatdecider {
namespace application {

class DecisionService : public IDecisionService {
public:
    DecisionService();
    ~DecisionService() override = default;
    
    void init(const QString& dbPath, const QString& apiBaseUrl);

    void createSession(const domain::Location& location, const domain::Filter& filter,
                       std::function<void(bool, const QString&, const domain::DecisionPool&)> callback) override;
    void draw(const QString& sessionId,
              std::function<void(bool, const domain::Poi&, const domain::DecisionPool&)> callback) override;
    void redraw(const QString& sessionId,
                std::function<void(bool, const domain::Poi&, const domain::DecisionPool&)> callback) override;
    void finish(const QString& sessionId, const QString& poiId,
                std::function<void(bool)> callback) override;
    void cancel(const QString& sessionId, std::function<void(bool)> callback) override;
    
    const QString& getSessionId() const override;
    void setSessionId(const QString& sessionId) override;

private:
    infrastructure::ApiClient* m_apiClient = nullptr;
    domain::LotteryEngine* m_lotteryEngine = nullptr;
    QMap<QString, domain::DecisionPool> m_pools;
    QString m_sessionId;
};

}
}

#endif