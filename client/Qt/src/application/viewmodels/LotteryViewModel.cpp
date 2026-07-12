#include "LotteryViewModel.h"
#include <chrono>
#include <ctime>
#include <sstream>

namespace eatdecider {
namespace application {

LotteryViewModel::LotteryViewModel(QObject* parent) : sc::BaseViewModel(parent) {}

void LotteryViewModel::setDecisionService(DecisionService* service) {
    m_decisionService = service;
}

QVariant LotteryViewModel::currentPoi() const {
    QVariantMap map;
    map["id"] = QString::fromStdString(m_currentPoi.id());
    map["name"] = QString::fromStdString(m_currentPoi.name());
    map["category"] = QString::fromStdString(m_currentPoi.category());
    map["address"] = QString::fromStdString(m_currentPoi.address());
    map["distance"] = m_currentPoi.distance();
    map["rating"] = m_currentPoi.rating();
    map["avgPrice"] = m_currentPoi.avgPrice();
    map["lat"] = m_currentPoi.lat();
    map["lng"] = m_currentPoi.lng();
    return map;
}

domain::Poi LotteryViewModel::getCurrentPoi() const {
    return m_currentPoi;
}

bool LotteryViewModel::isSpinning() const {
    return m_isSpinning;
}

int LotteryViewModel::remainingCount() const {
    return m_remainingCount;
}

int LotteryViewModel::poolTotal() const {
    return m_poolTotal;
}

QString LotteryViewModel::sessionId() const {
    return QString::fromStdString(m_sessionId);
}

void LotteryViewModel::startLottery(const QVariant& location, const QVariant& filter) {
    if (!m_decisionService) {
        emitError("Service not initialized");
        return;
    }
    
    QVariantMap locMap = location.toMap();
    domain::Location loc(locMap["lat"].toDouble(), locMap["lng"].toDouble());
    
    QVariantMap filterMap = filter.toMap();
    domain::Filter f;
    f.setDistance(static_cast<domain::Filter::DistanceRange>(filterMap["distance"].toInt()));
    f.setBudget(static_cast<domain::Filter::BudgetRange>(filterMap["budget"].toInt()));
    f.setCategory(filterMap["category"].toString().toStdString());
    
    m_isSpinning = true;
    emit isSpinningChanged();
    
    QVariantMap result = m_decisionService->createSession(loc, f);
    
    if (result.value("success").toBool()) {
        m_sessionId = result["data"].toMap()["sessionId"].toString().toStdString();
        m_poolTotal = result["data"].toMap()["total"].toInt();
        m_remainingCount = m_poolTotal;
        emit sessionIdChanged();
        emit poolTotalChanged();
        emit remainingCountChanged();
        
        draw();
    } else {
        m_isSpinning = false;
        emit isSpinningChanged();
        emitError(result.value("message", "Failed to create session").toString());
    }
}

void LotteryViewModel::draw() {
    if (!m_decisionService || m_sessionId.empty()) {
        emitError("Session not started");
        return;
    }
    
    m_isSpinning = true;
    emit isSpinningChanged();
    
    QVariantMap result = m_decisionService->draw(m_sessionId);
    
    if (result.value("success").toBool()) {
        QVariantMap poiMap = result["data"].toMap()["poi"].toMap();
        m_currentPoi.setId(poiMap["id"].toString().toStdString());
        m_currentPoi.setName(poiMap["name"].toString().toStdString());
        m_currentPoi.setCategory(poiMap["category"].toString().toStdString());
        m_currentPoi.setAddress(poiMap["address"].toString().toStdString());
        m_currentPoi.setDistance(poiMap["distance"].toDouble());
        m_currentPoi.setRating(poiMap["rating"].toDouble());
        m_currentPoi.setAvgPrice(poiMap["avgPrice"].toDouble());
        m_currentPoi.setLat(poiMap["lat"].toDouble());
        m_currentPoi.setLng(poiMap["lng"].toDouble());
        
        m_remainingCount = result["data"].toMap()["remaining"].toInt();
        m_decisionService->saveHistoryRecord(m_currentPoi);
        emit currentPoiChanged();
        emit remainingCountChanged();
    }
    
    m_isSpinning = false;
    emit isSpinningChanged();
}

void LotteryViewModel::redraw() {
    if (!m_decisionService || m_sessionId.empty()) {
        emitError("Session not started");
        return;
    }
    
    m_isSpinning = true;
    emit isSpinningChanged();
    
    QVariantMap result = m_decisionService->redraw(m_sessionId);
    
    if (result.value("success").toBool()) {
        QVariantMap poiMap = result["data"].toMap()["poi"].toMap();
        m_currentPoi.setId(poiMap["id"].toString().toStdString());
        m_currentPoi.setName(poiMap["name"].toString().toStdString());
        m_currentPoi.setCategory(poiMap["category"].toString().toStdString());
        m_currentPoi.setAddress(poiMap["address"].toString().toStdString());
        m_currentPoi.setDistance(poiMap["distance"].toDouble());
        m_currentPoi.setRating(poiMap["rating"].toDouble());
        m_currentPoi.setAvgPrice(poiMap["avgPrice"].toDouble());
        m_currentPoi.setLat(poiMap["lat"].toDouble());
        m_currentPoi.setLng(poiMap["lng"].toDouble());
        
        m_remainingCount = result["data"].toMap()["remaining"].toInt();
        emit currentPoiChanged();
        emit remainingCountChanged();
    }
    
    m_isSpinning = false;
    emit isSpinningChanged();
}

void LotteryViewModel::finish() {
    if (!m_decisionService || m_sessionId.empty()) {
        emitError("Session not started");
        return;
    }
    
    m_decisionService->finishSession(m_sessionId);
    emit lotteryFinished();
}

}
}