#ifndef APICLIENT_H
#define APICLIENT_H

#include <QString>
#include <QObject>
#include <functional>
#include "HttpClient.h"
#include "../../domain/models/Location.h"
#include "../../domain/models/Filter.h"
#include "../../domain/models/Poi.h"
#include "../../domain/models/DecisionPool.h"
#include "../../domain/models/HistoryRecord.h"
#include "../../domain/models/Preference.h"

namespace eatdecider {
namespace infrastructure {

class ApiClient : public QObject {
    Q_OBJECT
public:
    explicit ApiClient(const QString& baseUrl, QObject* parent = nullptr);
    ~ApiClient() override = default;

    void createSession(const domain::Location& location, const domain::Filter& filter,
                       std::function<void(bool, const QString&, const QList<domain::Poi>&)> callback);
    void draw(const QString& sessionId, std::function<void(bool, const domain::Poi&)> callback);
    void redraw(const QString& sessionId, std::function<void(bool, const domain::Poi&)> callback);
    void finishSession(const QString& sessionId, const QString& poiId,
                       std::function<void(bool)> callback);
    void cancelSession(const QString& sessionId, std::function<void(bool)> callback);
    void getPool(const QString& sessionId, std::function<void(bool, const domain::DecisionPool&)> callback);
    void getHistory(std::function<void(bool, const QList<domain::HistoryRecord>&)> callback);
    void submitFeedback(const QString& historyId, domain::HistoryRecord::FeedbackType feedback,
                        std::function<void(bool)> callback);
    void getPreference(std::function<void(bool, const QJsonObject&)> callback);
    void updatePreference(const domain::Preference& preference, std::function<void(bool)> callback);

private:
    QString buildUrl(const QString& path);
    QString m_baseUrl;
    HttpClient* m_httpClient = nullptr;
};

}
}

#endif