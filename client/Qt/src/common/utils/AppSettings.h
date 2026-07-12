#ifndef APP_SETTINGS_H
#define APP_SETTINGS_H

#include <QSettings>
#include <QString>

namespace eatdecider {
namespace common {

class AppSettings {
public:
    AppSettings();
    
    QString userId() const;
    void setUserId(const QString& userId);
    
    QString serverUrl() const;
    void setServerUrl(const QString& url);
    
    bool notificationEnabled() const;
    void setNotificationEnabled(bool enabled);
    
    QString notificationTime() const;
    void setNotificationTime(const QString& time);
    
    QString databasePath() const;

private:
    QSettings m_settings;
};

}
}

#endif