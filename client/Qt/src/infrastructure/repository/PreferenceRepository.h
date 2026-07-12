#ifndef PREFERENCE_REPOSITORY_H
#define PREFERENCE_REPOSITORY_H

#include <QString>
#include <string>
#include "soul/base/base_repository.h"
#include "../../domain/models/Preference.h"

namespace eatdecider {
namespace infrastructure {

class PreferenceRepository : public sc::IRepository<domain::Preference> {
public:
    PreferenceRepository(const QString& dbPath);
    
    bool init();
    sc::Result<domain::Preference> findById(const std::string& id) override;
    sc::Result<std::vector<domain::Preference>> findAll() override;
    bool save(const domain::Preference& preference) override;
    bool remove(const std::string& id) override;
    
    domain::Preference findByUserId(const std::string& userId);

private:
    QString m_dbPath;
    
    domain::Preference mapToPreference(const QVariantMap& map);
    QVariantMap preferenceToMap(const domain::Preference& preference);
};

}
}

#endif