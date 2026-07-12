#ifndef DOMAIN_DECISION_SESSION_H
#define DOMAIN_DECISION_SESSION_H

#include <string>
#include <chrono>
#include "Location.h"
#include "Filter.h"
#include "DecisionPool.h"

namespace eatdecider {
namespace domain {

class DecisionSession {
public:
    enum Status {
        STATUS_ACTIVE,
        STATUS_FINISHED,
        STATUS_CANCELLED
    };

    DecisionSession() = default;

    const std::string& id() const;
    const Location& location() const;
    const Filter& filter() const;
    const DecisionPool& pool() const;
    Status status() const;
    std::chrono::system_clock::time_point createdAt() const;
    std::chrono::system_clock::time_point finishedAt() const;

    void setId(const std::string& id);
    void setLocation(const Location& location);
    void setFilter(const Filter& filter);
    void setPool(const DecisionPool& pool);
    void setStatus(Status status);
    void setCreatedAt(const std::chrono::system_clock::time_point& time);
    void setFinishedAt(const std::chrono::system_clock::time_point& time);

private:
    std::string m_id;
    Location m_location;
    Filter m_filter;
    DecisionPool m_pool;
    Status m_status = STATUS_ACTIVE;
    std::chrono::system_clock::time_point m_createdAt;
    std::chrono::system_clock::time_point m_finishedAt;
};

}
}

#endif