#ifndef PREFERENCE_SERVICE_H
#define PREFERENCE_SERVICE_H

#include <QObject>
#include <string>
#include "../../domain/models/Preference.h"
#include "../../infrastructure/repository/PreferenceRepository.h"
#include "../ports/IPreferenceService.h"

namespace eatdecider {
namespace application {

class PreferenceService : public QObject, public IPreferenceService {
    Q_OBJECT
public:
    explicit PreferenceService(QObject* parent = nullptr);
    
    void init(const QString& dbPath);
    
    domain::Preference getPreference(const std::string& userId) override;
    bool savePreference(const domain::Preference& preference) override;
    bool deletePreference(const std::string& id) override;
    domain::Preference createDefaultPreference(const std::string& userId) override;

private:
    infrastructure::PreferenceRepository* m_preferenceRepository = nullptr;
};

}
}

#endif