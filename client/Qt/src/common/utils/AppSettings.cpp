#include "AppSettings.h"
#include "../constants/AppConstants.h"
#include <QStandardPaths>
#include <QDir>

namespace eatdecider {
namespace common {

AppSettings::AppSettings() 
    : m_settings(AppConstants::ORGANIZATION_NAME, AppConstants::APP_NAME) {}

QString AppSettings::userId() const {
    return m_settings.value(AppConstants::SETTINGS_KEY_USER_ID, "").toString();
}

void AppSettings::setUserId(const QString& userId) {
    m_settings.setValue(AppConstants::SETTINGS_KEY_USER_ID, userId);
}

QString AppSettings::serverUrl() const {
    return m_settings.value(AppConstants::SETTINGS_KEY_SERVER_URL, 
                           AppConstants::API_BASE_URL).toString();
}

void AppSettings::setServerUrl(const QString& url) {
    m_settings.setValue(AppConstants::SETTINGS_KEY_SERVER_URL, url);
}

bool AppSettings::notificationEnabled() const {
    return m_settings.value(AppConstants::SETTINGS_KEY_NOTIFICATION_ENABLED, false).toBool();
}

void AppSettings::setNotificationEnabled(bool enabled) {
    m_settings.setValue(AppConstants::SETTINGS_KEY_NOTIFICATION_ENABLED, enabled);
}

QString AppSettings::notificationTime() const {
    return m_settings.value(AppConstants::SETTINGS_KEY_NOTIFICATION_TIME, "11:30").toString();
}

void AppSettings::setNotificationTime(const QString& time) {
    m_settings.setValue(AppConstants::SETTINGS_KEY_NOTIFICATION_TIME, time);
}

QString AppSettings::databasePath() const {
    QString appDataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(appDataPath);
    return appDataPath + "/" + AppConstants::DB_NAME;
}

}
}