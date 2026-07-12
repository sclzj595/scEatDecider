#include "DecisionSession.h"

namespace eatdecider {
namespace domain {

const std::string& DecisionSession::id() const { return m_id; }
const Location& DecisionSession::location() const { return m_location; }
const Filter& DecisionSession::filter() const { return m_filter; }
const DecisionPool& DecisionSession::pool() const { return m_pool; }
DecisionSession::Status DecisionSession::status() const { return m_status; }
std::chrono::system_clock::time_point DecisionSession::createdAt() const { return m_createdAt; }
std::chrono::system_clock::time_point DecisionSession::finishedAt() const { return m_finishedAt; }

void DecisionSession::setId(const std::string& id) { m_id = id; }
void DecisionSession::setLocation(const Location& location) { m_location = location; }
void DecisionSession::setFilter(const Filter& filter) { m_filter = filter; }
void DecisionSession::setPool(const DecisionPool& pool) { m_pool = pool; }
void DecisionSession::setStatus(Status status) { m_status = status; }
void DecisionSession::setCreatedAt(const std::chrono::system_clock::time_point& time) { m_createdAt = time; }
void DecisionSession::setFinishedAt(const std::chrono::system_clock::time_point& time) { m_finishedAt = time; }

}
}