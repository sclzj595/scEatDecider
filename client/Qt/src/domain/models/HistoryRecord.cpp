#include "HistoryRecord.h"

namespace eatdecider {
namespace domain {

HistoryRecord::HistoryRecord(const QString& id, const QString& sessionId,
                             const QString& poiId, const QString& poiName,
                             const QString& category, const Location& location,
                             double rating, int distance, double pricePerPerson,
                             const QDateTime& chooseTime, FeedbackType feedback)
    : m_id(id), m_sessionId(sessionId), m_poiId(poiId), m_poiName(poiName),
      m_category(category), m_location(location), m_rating(rating),
      m_distance(distance), m_pricePerPerson(pricePerPerson),
      m_chooseTime(chooseTime), m_feedback(feedback)
{
}

QJsonObject HistoryRecord::toJson() const
{
    QJsonObject obj;
    obj["id"] = m_id;
    obj["sessionId"] = m_sessionId;
    obj["poiId"] = m_poiId;
    obj["poiName"] = m_poiName;
    obj["category"] = m_category;
    obj["rating"] = m_rating;
    obj["distance"] = m_distance;
    obj["pricePerPerson"] = m_pricePerPerson;
    obj["chooseTime"] = m_chooseTime.toString(Qt::ISODate);
    obj["feedback"] = static_cast<int>(m_feedback);
    obj["location"] = QJsonObject({
        {"lat", m_location.lat()},
        {"lng", m_location.lng()},
        {"address", m_location.address()}
    });
    return obj;
}

HistoryRecord HistoryRecord::fromJson(const QJsonObject& obj)
{
    HistoryRecord record;
    record.m_id = obj["id"].toString();
    record.m_sessionId = obj["sessionId"].toString();
    record.m_poiId = obj["poiId"].toString();
    record.m_poiName = obj["poiName"].toString();
    record.m_category = obj["poiCategory"].toString();
    record.m_rating = obj["rating"].toDouble();
    record.m_distance = obj["distance"].toDouble();
    record.m_pricePerPerson = obj["price"].toDouble() > 0 ? obj["price"].toDouble() : obj["pricePerPerson"].toDouble();
    record.m_chooseTime = QDateTime::fromString(obj["chooseTime"].toString(), Qt::ISODate);
    
    QString feedbackStr = obj["feedback"].toString();
    if (!feedbackStr.isEmpty()) {
        if (feedbackStr == "SATISFIED") record.m_feedback = FEEDBACK_SATISFIED;
        else if (feedbackStr == "NEUTRAL" || feedbackStr == "NORMAL") record.m_feedback = FEEDBACK_NORMAL;
        else if (feedbackStr == "UNSATISFIED" || feedbackStr == "DISSATISFIED") record.m_feedback = FEEDBACK_DISSATISFIED;
    } else {
        record.m_feedback = static_cast<FeedbackType>(obj["feedback"].toInt());
    }
    
    return record;
}

}
}