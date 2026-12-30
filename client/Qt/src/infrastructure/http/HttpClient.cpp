#include "HttpClient.h"
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>

HttpClient::HttpClient(QObject* parent)
    : QObject(parent), m_manager(new QNetworkAccessManager(this))
{
}

void HttpClient::get(const QString& url, std::function<void(int, const QString&)> callback)
{
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    
    QNetworkReply* reply = m_manager->get(request);
    connect(reply, &QNetworkReply::finished, this, [reply, callback]() {
        int statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        QString data = QString::fromUtf8(reply->readAll());
        callback(statusCode, data);
        reply->deleteLater();
    });
}

void HttpClient::post(const QString& url, const QString& body, std::function<void(int, const QString&)> callback)
{
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    
    QNetworkReply* reply = m_manager->post(request, body.toUtf8());
    connect(reply, &QNetworkReply::finished, this, [reply, callback]() {
        int statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        QString data = QString::fromUtf8(reply->readAll());
        callback(statusCode, data);
        reply->deleteLater();
    });
}

void HttpClient::put(const QString& url, const QString& body, std::function<void(int, const QString&)> callback)
{
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    
    QNetworkReply* reply = m_manager->put(request, body.toUtf8());
    connect(reply, &QNetworkReply::finished, this, [reply, callback]() {
        int statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        QString data = QString::fromUtf8(reply->readAll());
        callback(statusCode, data);
        reply->deleteLater();
    });
}

void HttpClient::del(const QString& url, std::function<void(int, const QString&)> callback)
{
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    
    QNetworkReply* reply = m_manager->deleteResource(request);
    connect(reply, &QNetworkReply::finished, this, [reply, callback]() {
        int statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        QString data = QString::fromUtf8(reply->readAll());
        callback(statusCode, data);
        reply->deleteLater();
    });
}