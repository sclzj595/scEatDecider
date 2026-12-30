#include "LotteryViewModel.h"

namespace eatdecider {
namespace application {

LotteryViewModel::LotteryViewModel(QObject* parent) : sc::BaseViewModel(parent) {}

LotteryViewModel::LotteryViewModel(DecisionService* service, QObject* parent) 
    : sc::BaseViewModel(parent), m_decisionService(service) {}

void LotteryViewModel::setDecisionService(DecisionService* service) {
    m_decisionService = service;
}

QVariant LotteryViewModel::currentPoi() const {
    QVariantMap map;
    map["id"] = m_currentPoi.id();
    map["name"] = m_currentPoi.name();
    map["category"] = m_currentPoi.category();
    map["distance"] = m_currentPoi.distance();
    map["rating"] = m_currentPoi.rating();
    map["pricePerPerson"] = m_currentPoi.pricePerPerson();
    map["lat"] = m_currentPoi.location().lat();
    map["lng"] = m_currentPoi.location().lng();
    map["address"] = m_currentPoi.location().address();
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
    domain::Location loc(locMap["lat"].toDouble(), locMap["lng"].toDouble(), locMap["address"].toString());
    
    QVariantMap filterMap = filter.toMap();
    domain::Filter f;
    f.setMaxDistance(filterMap["maxDistance"].toInt());
    f.setMaxBudget(filterMap["maxBudget"].toInt());
    f.setCategory(filterMap["category"].toString());
    
    m_isSpinning = true;
    emit isSpinningChanged();
    
    m_decisionService->createSession(loc, f, [this](bool success, const QString& sessionId, const domain::DecisionPool& pool) {
        if (success) {
            m_sessionId = sessionId.toStdString();
            m_poolTotal = pool.totalCount();
            m_remainingCount = pool.remainingCount();
            emit sessionIdChanged();
            emit poolTotalChanged();
            emit remainingCountChanged();
            
            draw();
        } else {
            m_isSpinning = false;
            emit isSpinningChanged();
            emitError("Failed to create session");
        }
    });
}

void LotteryViewModel::draw() {
    if (!m_decisionService || m_sessionId.empty()) {
        emitError("Session not started");
        return;
    }
    
    m_isSpinning = true;
    emit isSpinningChanged();
    
    m_decisionService->draw(QString::fromStdString(m_sessionId), [this](bool success, const domain::Poi& poi, const domain::DecisionPool& pool) {
        if (success) {
            m_currentPoi = poi;
            m_remainingCount = pool.remainingCount();
            emit currentPoiChanged();
            emit remainingCountChanged();
        }
        
        m_isSpinning = false;
        emit isSpinningChanged();
    });
}

void LotteryViewModel::redraw() {
    if (!m_decisionService || m_sessionId.empty()) {
        emitError("Session not started");
        return;
    }
    
    m_isSpinning = true;
    emit isSpinningChanged();
    
    m_decisionService->redraw(QString::fromStdString(m_sessionId), [this](bool success, const domain::Poi& poi, const domain::DecisionPool& pool) {
        if (success) {
            m_currentPoi = poi;
            m_remainingCount = pool.remainingCount();
            emit currentPoiChanged();
            emit remainingCountChanged();
        }
        
        m_isSpinning = false;
        emit isSpinningChanged();
    });
}

void LotteryViewModel::finish() {
    if (!m_decisionService || m_sessionId.empty()) {
        emitError("Session not started");
        return;
    }
    
    m_decisionService->finish(QString::fromStdString(m_sessionId), m_currentPoi.id(), [this](bool success) {
        if (success) {
            emit lotteryFinished();
        } else {
            emitError("Failed to finish session");
        }
    });
}

}
}