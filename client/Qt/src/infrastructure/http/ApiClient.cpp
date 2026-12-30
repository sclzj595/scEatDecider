#include "ApiClient.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>
#include "../../domain/models/Preference.h"

namespace eatdecider {
namespace infrastructure {

ApiClient::ApiClient(const QString& baseUrl, QObject* parent)
    : QObject(parent), m_baseUrl(baseUrl)
{
    m_httpClient = new HttpClient(this);
}

QString ApiClient::buildUrl(const QString& path)
{
    return m_baseUrl + path;
}

void ApiClient::createSession(const domain::Location& location, const domain::Filter& filter,
                              std::function<void(bool, const QString&, const QList<domain::Poi>&)> callback)
{
    QJsonObject obj;
    obj["location"] = QJsonObject({
        {"lat", location.lat()},
        {"lng", location.lng()},
        {"address", location.address()}
    });
    obj["filter"] = QJsonObject({
        {"maxDistance", filter.maxDistance()},
        {"maxBudget", filter.maxBudget()},
        {"category", filter.category()}
    });
    
    QJsonDocument doc(obj);
    QString body = QString::fromUtf8(doc.toJson());
    
    m_httpClient->post(buildUrl("/api/v1/session"), body, [callback](int status, const QString& data) {
        if (status == 200) {
            QJsonDocument doc = QJsonDocument::fromJson(data.toUtf8());
            QJsonObject obj = doc.object();
            
            if (obj["code"].toInt() == 0) {
                QJsonObject dataObj = obj["data"].toObject();
                QString sessionId = dataObj["sessionId"].toString();
                
                QList<domain::Poi> pois;
                QJsonArray poisArray = dataObj["pois"].toArray();
                for (const QJsonValue& val : poisArray) {
                    pois.append(domain::Poi::fromJson(val.toObject()));
                }
                
                callback(true, sessionId, pois);
            } else {
                callback(false, QString(), QList<domain::Poi>());
            }
        } else {
            callback(false, QString(), QList<domain::Poi>());
        }
    });
}

void ApiClient::draw(const QString& sessionId, std::function<void(bool, const domain::Poi&)> callback)
{
    m_httpClient->post(buildUrl("/api/v1/session/" + sessionId + "/draw"), "{}", [callback](int status, const QString& data) {
        if (status == 200) {
            QJsonDocument doc = QJsonDocument::fromJson(data.toUtf8());
            QJsonObject obj = doc.object();
            if (obj["code"].toInt() == 0) {
                QJsonObject dataObj = obj["data"].toObject();
                domain::Poi poi = domain::Poi::fromJson(dataObj["poi"].toObject());
                callback(true, poi);
            } else {
                callback(false, domain::Poi());
            }
        } else {
            callback(false, domain::Poi());
        }
    });
}

void ApiClient::redraw(const QString& sessionId, std::function<void(bool, const domain::Poi&)> callback)
{
    m_httpClient->post(buildUrl("/api/v1/session/" + sessionId + "/redraw"), "{}", [callback](int status, const QString& data) {
        if (status == 200) {
            QJsonDocument doc = QJsonDocument::fromJson(data.toUtf8());
            QJsonObject obj = doc.object();
            if (obj["code"].toInt() == 0) {
                QJsonObject dataObj = obj["data"].toObject();
                domain::Poi poi = domain::Poi::fromJson(dataObj["poi"].toObject());
                callback(true, poi);
            } else {
                callback(false, domain::Poi());
            }
        } else {
            callback(false, domain::Poi());
        }
    });
}

void ApiClient::finishSession(const QString& sessionId, const QString& poiId,
                              std::function<void(bool)> callback)
{
    QJsonObject obj;
    obj["poiId"] = poiId;
    QJsonDocument doc(obj);
    QString body = QString::fromUtf8(doc.toJson());
    
    m_httpClient->post(buildUrl("/api/v1/session/" + sessionId + "/finish"), body, [callback](int status, const QString&) {
        callback(status == 200);
    });
}

void ApiClient::cancelSession(const QString& sessionId, std::function<void(bool)> callback)
{
    m_httpClient->del(buildUrl("/api/v1/session/" + sessionId), [callback](int status, const QString&) {
        callback(status == 200);
    });
}

void ApiClient::getPool(const QString& sessionId, std::function<void(bool, const domain::DecisionPool&)> callback)
{
    m_httpClient->get(buildUrl("/api/v1/session/" + sessionId + "/pool"), [callback](int status, const QString& data) {
        if (status == 200) {
            QJsonDocument doc = QJsonDocument::fromJson(data.toUtf8());
            QJsonObject obj = doc.object();
            if (obj["code"].toInt() == 0) {
                QJsonObject dataObj = obj["data"].toObject();
                QString sessionId = dataObj["sessionId"].toString();
                
                QList<domain::Poi> pois;
                QJsonArray poisArray = dataObj["remainingPois"].toArray();
                for (const QJsonValue& val : poisArray) {
                    pois.append(domain::Poi::fromJson(val.toObject()));
                }
                
                domain::DecisionPool pool(sessionId, pois);
                callback(true, pool);
            } else {
                callback(false, domain::DecisionPool());
            }
        } else {
            callback(false, domain::DecisionPool());
        }
    });
}

void ApiClient::getHistory(std::function<void(bool, const QList<domain::HistoryRecord>&)> callback)
{
    m_httpClient->get(buildUrl("/api/v1/history"), [callback](int status, const QString& data) {
        if (status == 200) {
            QJsonDocument doc = QJsonDocument::fromJson(data.toUtf8());
            QJsonObject obj = doc.object();
            if (obj["code"].toInt() == 0) {
                QJsonArray array = obj["data"].toArray();
                
                QList<domain::HistoryRecord> records;
                for (const QJsonValue& val : array) {
                    records.append(domain::HistoryRecord::fromJson(val.toObject()));
                }
                
                callback(true, records);
            } else {
                callback(false, QList<domain::HistoryRecord>());
            }
        } else {
            callback(false, QList<domain::HistoryRecord>());
        }
    });
}

void ApiClient::submitFeedback(const QString& historyId, domain::HistoryRecord::FeedbackType feedback,
                               std::function<void(bool)> callback)
{
    QJsonObject obj;
    obj["historyId"] = historyId;
    obj["feedback"] = static_cast<int>(feedback);
    QJsonDocument doc(obj);
    QString body = QString::fromUtf8(doc.toJson());
    
    m_httpClient->post(buildUrl("/api/v1/history/feedback"), body, [callback](int status, const QString&) {
        callback(status == 200);
    });
}

void ApiClient::getPreference(std::function<void(bool, const QJsonObject&)> callback)
{
    m_httpClient->get(buildUrl("/api/v1/preference"), [callback](int status, const QString& data) {
        if (status == 200) {
            QJsonDocument doc = QJsonDocument::fromJson(data.toUtf8());
            QJsonObject obj = doc.object();
            if (obj["code"].toInt() == 0) {
                callback(true, obj["data"].toObject());
            } else {
                callback(false, QJsonObject());
            }
        } else {
            callback(false, QJsonObject());
        }
    });
}

void ApiClient::updatePreference(const domain::Preference& preference, std::function<void(bool)> callback)
{
    QJsonObject obj;
    obj["maxDistance"] = preference.maxDistance();
    obj["preferredBudget"] = QString::fromStdString(preference.preferredBudget());
    obj["favoriteCategory"] = QString::fromStdString(preference.favoriteCategory());
    QJsonDocument doc(obj);
    QString body = QString::fromUtf8(doc.toJson());
    
    m_httpClient->put(buildUrl("/api/v1/preference"), body, [callback](int status, const QString&) {
        callback(status == 200);
    });
}

}
}