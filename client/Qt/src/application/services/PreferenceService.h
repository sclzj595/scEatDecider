#ifndef PREFERENCESERVICE_H
#define PREFERENCESERVICE_H

#include "IPreferenceService.h"
#include "../../infrastructure/http/ApiClient.h"
#include "../../infrastructure/repository/PreferenceRepository.h"

namespace eatdecider {
namespace application {

class PreferenceService : public IPreferenceService {
public:
    PreferenceService();
    ~PreferenceService() override = default;
    
    void init(const QString& dbPath);

    void getPreference(std::function<void(bool, const domain::Preference&)> callback) override;
    void updatePreference(const domain::Preference& preference,
                          std::function<void(bool)> callback) override;
    void resetPreference(std::function<void(bool)> callback) override;

private:
    infrastructure::ApiClient* m_apiClient = nullptr;
    infrastructure::PreferenceRepository* m_repository = nullptr;
};

}
}

#endif