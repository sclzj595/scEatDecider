#ifndef HISTORYREPOSITORY_H
#define HISTORYREPOSITORY_H

#include "../../domain/repository/IRepository.h"
#include "../../domain/models/HistoryRecord.h"

class SqliteManager;

namespace eatdecider {
namespace infrastructure {

class HistoryRepository : public IRepository<domain::HistoryRecord>
{
public:
    HistoryRepository(SqliteManager* sqlite);
    ~HistoryRepository() override = default;

    bool save(const domain::HistoryRecord& entity) override;
    bool remove(const QString& id) override;
    domain::HistoryRecord findById(const QString& id) override;
    QList<domain::HistoryRecord> findAll() override;

private:
    SqliteManager* m_sqlite;
};

}
}

#endif // HISTORYREPOSITORY_H