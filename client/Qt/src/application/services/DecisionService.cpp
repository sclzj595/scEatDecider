#include "DecisionService.h"
#include "../../common/constants/AppConstants.h"
#include "soul/core/uuid.h"
#include <chrono>
#include <QJsonDocument>
#include <QJsonObject>

namespace eatdecider {
namespace application {

using namespace eatdecider::common;

DecisionService::DecisionService(QObject* parent) : QObject(parent) {
    m_httpClient.setTimeout(AppConstants::HTTP_TIMEOUT_MS);
    m_httpClient.setRetryPolicy(sc::RetryPolicy(AppConstants::HTTP_RETRY_COUNT));
}

void DecisionService::init(const QString& dbPath, const QString& serverUrl) {
    m_baseUrl = serverUrl;
    m_historyRepository = new infrastructure::HistoryRepository(dbPath);
    m_historyRepository->init();
}

QVariantMap DecisionService::createSession(const domain::Location& location, const domain::Filter& filter) {
    QVariantMap data;
    data["lat"] = location.lat();
    data["lng"] = location.lng();
    data["distance"] = static_cast<int>(filter.distance());
    data["budget"] = static_cast<int>(filter.budget());
    data["category"] = QString::fromStdString(filter.category());
    return sendRequest("/session", sc::HttpMethod::Post, data);
}

QVariantMap DecisionService::draw(const std::string& sessionId) {
    return sendRequest(QString("/session/%1/draw").arg(QString::fromStdString(sessionId)), sc::HttpMethod::Post);
}

QVariantMap DecisionService::redraw(const std::string& sessionId) {
    return sendRequest(QString("/session/%1/redraw").arg(QString::fromStdString(sessionId)), sc::HttpMethod::Post);
}

QVariantMap DecisionService::finishSession(const std::string& sessionId) {
    return sendRequest(QString("/session/%1/finish").arg(QString::fromStdString(sessionId)), sc::HttpMethod::Post);
}

QVariantMap DecisionService::cancelSession(const std::string& sessionId) {
    return sendRequest(QString("/session/%1").arg(QString::fromStdString(sessionId)), sc::HttpMethod::Delete);
}

QVariantMap DecisionService::getPoolStatus(const std::string& sessionId) {
    return sendRequest(QString("/session/%1/pool").arg(QString::fromStdString(sessionId)), sc::HttpMethod::Get);
}

bool DecisionService::saveHistoryRecord(const domain::Poi& poi) {
    if (!m_historyRepository) return false;
    
    domain::HistoryRecord record;
    record.setId(sc::Uuid::generate());
    record.setPoiId(poi.id());
    record.setPoiName(poi.name());
    record.setPoiCategory(poi.category());
    record.setPoiDistance(poi.distance());
    record.setPoiRating(poi.rating());
    record.setPoiAvgPrice(poi.avgPrice());
    record.setDecisionTime(std::chrono::system_clock::now());
    record.setFeedback(domain::HistoryRecord::FEEDBACK_NONE);
    
    return m_historyRepository->save(record);
}

QVariantMap DecisionService::sendRequest(const QString& path, sc::HttpMethod method, 
                                       const QVariantMap& data) {
    QString urlStr = m_baseUrl + AppConstants::API_VERSION + path;
    
    sc::HttpRequest request(method, QUrl(urlStr));
    request.addHeader("Content-Type", "application/json");
    request.addHeader("Accept", "application/json");
    request.addHeader("X-Client", "Qt");
    
    if (!data.isEmpty()) {
        QJsonDocument doc = QJsonDocument::fromVariant(data);
        request.setBody(doc.toJson(QJsonDocument::Compact));
    }
    
    auto result = m_httpClient.send(request);
    if (result.isOk()) {
        auto response = result.unwrap();
        QJsonDocument doc = QJsonDocument::fromJson(response.body());
        return doc.toVariant().toMap();
    }
    
    QVariantMap error;
    error["success"] = false;
    error["message"] = "Request failed";
    return error;
}

}
}