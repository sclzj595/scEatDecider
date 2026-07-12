#ifndef DOMAIN_HISTORY_RECORD_H
#define DOMAIN_HISTORY_RECORD_H

#include <string>
#include <chrono>

namespace eatdecider {
namespace domain {

class HistoryRecord {
public:
    enum FeedbackType {
        FEEDBACK_NONE,
        FEEDBACK_LIKED,
        FEEDBACK_DISLIKED,
        FEEDBACK_NEUTRAL
    };

    HistoryRecord() = default;

    const std::string& id() const;
    const std::string& poiId() const;
    const std::string& poiName() const;
    const std::string& poiCategory() const;
    double poiDistance() const;
    double poiRating() const;
    double poiAvgPrice() const;
    std::chrono::system_clock::time_point decisionTime() const;
    FeedbackType feedback() const;

    void setId(const std::string& id);
    void setPoiId(const std::string& poiId);
    void setPoiName(const std::string& poiName);
    void setPoiCategory(const std::string& poiCategory);
    void setPoiDistance(double distance);
    void setPoiRating(double rating);
    void setPoiAvgPrice(double price);
    void setDecisionTime(const std::chrono::system_clock::time_point& time);
    void setFeedback(FeedbackType feedback);

private:
    std::string m_id;
    std::string m_poiId;
    std::string m_poiName;
    std::string m_poiCategory;
    double m_poiDistance = 0.0;
    double m_poiRating = 0.0;
    double m_poiAvgPrice = 0.0;
    std::chrono::system_clock::time_point m_decisionTime;
    FeedbackType m_feedback = FEEDBACK_NONE;
};

}
}

#endif