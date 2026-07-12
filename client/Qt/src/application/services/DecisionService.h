#ifndef DECISION_SERVICE_H
#define DECISION_SERVICE_H

#include <QObject>
#include <QString>
#include <QVariantMap>
#include <string>
#include "../../domain/models/Location.h"
#include "../../domain/models/Filter.h"
#include "../../domain/models/Poi.h"
#include "../../infrastructure/repository/HistoryRepository.h"
#include "../ports/IDecisionService.h"
#include "soul/network/http_client.h"

namespace eatdecider {
namespace application {

class DecisionService : public QObject, public IDecisionService {
    Q_OBJECT
public:
    explicit DecisionService(QObject* parent = nullptr);
    
    void init(const QString& dbPath, const QString& serverUrl);
    
    QVariantMap createSession(const domain::Location& location, const domain::Filter& filter) override;
    QVariantMap draw(const std::string& sessionId) override;
    QVariantMap redraw(const std::string& sessionId) override;
    QVariantMap finishSession(const std::string& sessionId) override;
    QVariantMap cancelSession(const std::string& sessionId) override;
    QVariantMap getPoolStatus(const std::string& sessionId) override;
    bool saveHistoryRecord(const domain::Poi& poi) override;

private:
    sc::HttpClient m_httpClient;
    QString m_baseUrl;
    infrastructure::HistoryRepository* m_historyRepository = nullptr;
    
    QVariantMap sendRequest(const QString& path, sc::HttpMethod method, 
                           const QVariantMap& data = QVariantMap());
};

}
}

#endif