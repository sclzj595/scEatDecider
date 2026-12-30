#ifndef APPSETTINGS_H
#define APPSETTINGS_H

#include <QString>
#include <QSettings>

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

#endif // APPSETTINGS_H