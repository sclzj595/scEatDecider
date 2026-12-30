#include "Location.h"

namespace eatdecider {
namespace domain {

Location::Location(double lat, double lng, const QString& address)
    : m_lat(lat), m_lng(lng), m_address(address)
{
}

}
}