#include "PreferenceService.h"
#include "../../common/utils/Logger.h"
#include "../../infrastructure/repository/SqliteManager.h"

namespace eatdecider {
namespace application {

PreferenceService::PreferenceService() {}

void PreferenceService::init(const QString& dbPath) {
    m_apiClient = new infrastructure::ApiClient("");
    
    auto* sqlite = new SqliteManager();
    sqlite->init(dbPath);
    m_repository = new infrastructure::PreferenceRepository(sqlite);
}

void PreferenceService::getPreference(std::function<void(bool, const domain::Preference&)> callback)
{
    auto data = m_repository->findById("default_user");
    
    domain::Preference pref;
    pref.setId("default_user");
    pref.setUserId("default_user");
    pref.setFavoriteCategory(data.defaultCategory.toStdString());
    if (data.defaultBudget >= 0) {
        pref.setPreferredBudget(std::to_string(data.defaultBudget));
    }
    if (data.defaultDistance >= 0) {
        pref.setMaxDistance(static_cast<double>(data.defaultDistance));
    }
    pref.setEnableNotification(data.enableNotification);
    
    callback(true, pref);
}

void PreferenceService::updatePreference(const domain::Preference& preference,
                                        std::function<void(bool)> callback)
{
    infrastructure::PreferenceData data;
    data.userId = QString::fromStdString(preference.userId());
    data.defaultCategory = QString::fromStdString(preference.favoriteCategory());
    
    bool success = m_repository->save(data);
    if (success) {
        m_apiClient->updatePreference(preference, [callback](bool apiSuccess) {
            callback(apiSuccess);
        });
    } else {
        callback(false);
    }
}

void PreferenceService::resetPreference(std::function<void(bool)> callback) {
    infrastructure::PreferenceData data;
    data.userId = "default_user";
    
    bool success = m_repository->save(data);
    callback(success);
}

}
}