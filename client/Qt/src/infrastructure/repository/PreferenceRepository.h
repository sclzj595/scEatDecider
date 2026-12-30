#ifndef PREFERENCEREPOSITORY_H
#define PREFERENCEREPOSITORY_H

#include <QString>

class SqliteManager;

namespace eatdecider {
namespace infrastructure {

struct PreferenceData
{
    QString userId;
    int defaultDistance = -1;
    int defaultBudget = -1;
    QString defaultCategory = "全部";
    QString theme = "dark";
    bool enableNotification = true;
    QString weightMapJson;
};

class PreferenceRepository
{
public:
    PreferenceRepository(SqliteManager* sqlite);
    ~PreferenceRepository() = default;

    bool save(const PreferenceData& data);
    PreferenceData findById(const QString& userId);
    bool exists(const QString& userId);

private:
    SqliteManager* m_sqlite;
};

}
}

#endif // PREFERENCEREPOSITORY_H