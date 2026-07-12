#include "PreferenceService.h"
#include "soul/core/uuid.h"

namespace eatdecider {
namespace application {

PreferenceService::PreferenceService(QObject* parent) : QObject(parent) {}

void PreferenceService::init(const QString& dbPath) {
    m_preferenceRepository = new infrastructure::PreferenceRepository(dbPath);
    m_preferenceRepository->init();
}

domain::Preference PreferenceService::getPreference(const std::string& userId) {
    if (!m_preferenceRepository) return createDefaultPreference(userId);
    return m_preferenceRepository->findByUserId(userId);
}

bool PreferenceService::savePreference(const domain::Preference& preference) {
    if (!m_preferenceRepository) return false;
    return m_preferenceRepository->save(preference);
}

bool PreferenceService::deletePreference(const std::string& id) {
    if (!m_preferenceRepository) return false;
    return m_preferenceRepository->remove(id);
}

domain::Preference PreferenceService::createDefaultPreference(const std::string& userId) {
    domain::Preference pref;
    pref.setId(sc::Uuid::generate());
    pref.setUserId(userId);
    pref.setFavoriteCategory("");
    pref.setPreferredBudget("");
    pref.setMaxDistance(2000);
    pref.setEnableNotification(false);
    pref.setNotificationTime("11:30");
    return pref;
}

}
}