#ifndef APPCONSTANTS_H
#define APPCONSTANTS_H

#include <QString>
#include <QStringList>

namespace eatdecider {
namespace common {

struct AppConstants {
    static const QString APP_NAME;
    static const QString APP_VERSION;
    static const QString ORGANIZATION_NAME;
    
    static const QString API_BASE_URL;
    static const QString API_VERSION;
    static const QString API_BASE_PATH;
    
    static const QString ENDPOINT_SESSION;
    static const QString ENDPOINT_HISTORY;
    static const QString ENDPOINT_PREFERENCE;
    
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
    
    static const QString CATEGORY_ALL;
    static const QString CATEGORY_SICHUAN;
    static const QString CATEGORY_GUANGDONG;
    static const QString CATEGORY_JAPANESE;
    static const QString CATEGORY_WESTERN;
    
    static const QString THEME_DARK;
    static const QString THEME_LIGHT;
    
    static const QString HOTKEY_GLOBAL;
    static const QString HOTKEY_HISTORY;
    static const QString HOTKEY_SETTINGS;
    static const QString HOTKEY_EXIT;
    
    static const QString NOTIFICATION_LUNCH;
    static const QString NOTIFICATION_DINNER;
};

}
}

#endif // APPCONSTANTS_H