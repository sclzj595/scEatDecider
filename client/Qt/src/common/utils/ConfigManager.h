#ifndef CONFIGMANAGER_H
#define CONFIGMANAGER_H

#include <QString>
#include <QSettings>

class ConfigManager
{
public:
    static ConfigManager& instance();

    QString getBackendUrl() const;
    void setBackendUrl(const QString& url);

    QString getDbPath() const;
    void setDbPath(const QString& path);

    QString getUserId() const;
    void setUserId(const QString& userId);

private:
    ConfigManager();
    ~ConfigManager();

    QSettings m_settings;
};

#endif // CONFIGMANAGER_H