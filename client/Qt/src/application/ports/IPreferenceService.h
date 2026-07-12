#ifndef IPreferenceService_H
#define IPreferenceService_H

#include <string>
#include "../../domain/models/Preference.h"

namespace eatdecider {
namespace application {

class IPreferenceService {
public:
    virtual ~IPreferenceService() = default;
    
    virtual domain::Preference getPreference(const std::string& userId) = 0;
    virtual bool savePreference(const domain::Preference& preference) = 0;
    virtual bool deletePreference(const std::string& id) = 0;
    virtual domain::Preference createDefaultPreference(const std::string& userId) = 0;
};

}
}

#endif