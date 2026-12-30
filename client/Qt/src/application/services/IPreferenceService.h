#ifndef IPREFERENCE_SERVICE_H
#define IPREFERENCE_SERVICE_H

#include "../../domain/models/Preference.h"
#include <functional>

namespace eatdecider {
namespace application {

class IPreferenceService {
public:
    virtual ~IPreferenceService() = default;
    
    virtual void getPreference(std::function<void(bool, const domain::Preference&)> callback) = 0;
    
    virtual void updatePreference(const domain::Preference& preference,
                                  std::function<void(bool)> callback) = 0;
    
    virtual void resetPreference(std::function<void(bool)> callback) = 0;
};

}
}

#endif