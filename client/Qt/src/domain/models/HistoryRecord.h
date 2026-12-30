#ifndef HISTORYRECORD_H
#define HISTORYRECORD_H

#include <QString>
#include <QDateTime>
#include <QJsonObject>
#include "Location.h"

namespace eatdecider {
namespace domain {

class HistoryRecord {
public:
    enum FeedbackType {
        FEEDBACK_NONE = 0,
        FEEDBACK_SATISFIED = 1,
        FEEDBACK_NORMAL = 2,
        FEEDBACK_DISSATISFIED = 3
    };

    HistoryRecord() = default;
    HistoryRecord(const QString& id, const QString& sessionId,
                  const QString& poiId, const QString& poiName,
                  const QString& category, const Location& location,
                  double rating, int distance, double pricePerPerson,
                  const QDateTime& chooseTime, FeedbackType feedback = FEEDBACK_NONE);

    QString id() const { return m_id; }
    QString sessionId() const { return m_sessionId; }
    QString poiId() const { return m_poiId; }
    QString poiName() const { return m_poiName; }
    QString category() const { return m_category; }
    Location location() const { return m_location; }
    double rating() const { return m_rating; }
    double distance() const { return m_distance; }
    double pricePerPerson() const { return m_pricePerPerson; }
    QDateTime chooseTime() const { return m_chooseTime; }
    FeedbackType feedback() const { return m_feedback; }

    void setId(const QString& id) { m_id = id; }
    void setFeedback(FeedbackType feedback) { m_feedback = feedback; }

    QJsonObject toJson() const;
    static HistoryRecord fromJson(const QJsonObject& obj);

private:
    QString m_id;
    QString m_sessionId;
    QString m_poiId;
    QString m_poiName;
    QString m_category;
    Location m_location;
    double m_rating = 0;
    int m_distance = 0;
    double m_pricePerPerson = 0;
    QDateTime m_chooseTime;
    FeedbackType m_feedback = FEEDBACK_NONE;
};

}
}

#endif