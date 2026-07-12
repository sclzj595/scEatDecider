#ifndef APP_CONSTANTS_H
#define APP_CONSTANTS_H

#include <QString>

namespace eatdecider {
namespace common {

class AppConstants {
public:
    static const QString APP_NAME;
    static const QString APP_VERSION;
    static const QString ORGANIZATION_NAME;
    
    static const QString API_BASE_URL;
    static const QString API_VERSION;
    
    static const QString DB_NAME;
    static const QString DB_TABLE_HISTORY;
    static const QString DB_TABLE_PREFERENCE;
    
    static const QString SETTINGS_KEY_USER_ID;
    static const QString SETTINGS_KEY_SERVER_URL;
    static const QString SETTINGS_KEY_NOTIFICATION_ENABLED;
    static const QString SETTINGS_KEY_NOTIFICATION_TIME;
    
    static const int HTTP_TIMEOUT_MS;
    static const int HTTP_RETRY_COUNT;
    
    static const QStringList CATEGORIES;
};

}
}

#endif