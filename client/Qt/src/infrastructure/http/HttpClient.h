#ifndef HTTPCLIENT_H
#define HTTPCLIENT_H

#include <QObject>
#include <QString>
#include <QNetworkAccessManager>
#include <functional>

class HttpClient : public QObject
{
    Q_OBJECT
public:
    explicit HttpClient(QObject* parent = nullptr);
    ~HttpClient() override = default;

    void get(const QString& url, std::function<void(int, const QString&)> callback);
    void post(const QString& url, const QString& body, std::function<void(int, const QString&)> callback);
    void put(const QString& url, const QString& body, std::function<void(int, const QString&)> callback);
    void del(const QString& url, std::function<void(int, const QString&)> callback);

private:
    QNetworkAccessManager* m_manager;
};

#endif // HTTPCLIENT_H