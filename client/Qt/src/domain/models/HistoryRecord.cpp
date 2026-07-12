#include "HistoryRecord.h"

namespace eatdecider {
namespace domain {

const std::string& HistoryRecord::id() const { return m_id; }
const std::string& HistoryRecord::poiId() const { return m_poiId; }
const std::string& HistoryRecord::poiName() const { return m_poiName; }
const std::string& HistoryRecord::poiCategory() const { return m_poiCategory; }
double HistoryRecord::poiDistance() const { return m_poiDistance; }
double HistoryRecord::poiRating() const { return m_poiRating; }
double HistoryRecord::poiAvgPrice() const { return m_poiAvgPrice; }
std::chrono::system_clock::time_point HistoryRecord::decisionTime() const { return m_decisionTime; }
HistoryRecord::FeedbackType HistoryRecord::feedback() const { return m_feedback; }

void HistoryRecord::setId(const std::string& id) { m_id = id; }
void HistoryRecord::setPoiId(const std::string& poiId) { m_poiId = poiId; }
void HistoryRecord::setPoiName(const std::string& poiName) { m_poiName = poiName; }
void HistoryRecord::setPoiCategory(const std::string& poiCategory) { m_poiCategory = poiCategory; }
void HistoryRecord::setPoiDistance(double distance) { m_poiDistance = distance; }
void HistoryRecord::setPoiRating(double rating) { m_poiRating = rating; }
void HistoryRecord::setPoiAvgPrice(double price) { m_poiAvgPrice = price; }
void HistoryRecord::setDecisionTime(const std::chrono::system_clock::time_point& time) { m_decisionTime = time; }
void HistoryRecord::setFeedback(FeedbackType feedback) { m_feedback = feedback; }

}
}