#ifndef IPOI_PROVIDER_H
#define IPOI_PROVIDER_H

#include <vector>
#include <string>
#include "../../domain/models/Poi.h"
#include "../../domain/models/Location.h"
#include "../../domain/models/Filter.h"

namespace eatdecider {
namespace infrastructure {

class IPoiProvider {
public:
    virtual ~IPoiProvider() = default;
    
    virtual std::vector<domain::Poi> searchPois(const domain::Location& location, const domain::Filter& filter) = 0;
    virtual domain::Poi getPoiById(const std::string& poiId) = 0;
    virtual std::string getName() const = 0;
    virtual bool isAvailable() const = 0;
};

}
}

#endif