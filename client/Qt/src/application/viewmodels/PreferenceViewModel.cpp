#include "PreferenceViewModel.h"
#include <QVariantMap>
#include <QVariantList>

namespace eatdecider {
namespace application {

PreferenceViewModel::PreferenceViewModel(QObject* parent) : QObject(parent) {}

void PreferenceViewModel::setPreferenceService(PreferenceService* service) {
    m_preferenceService = service;
}

void PreferenceViewModel::loadPreference(const QString& userId) {
    if (!m_preferenceService) {
        emit errorOccurred("Service not initialized");
        return;
    }
    
    m_preference = m_preferenceService->getPreference(userId.toStdString());
    m_isDirty = false;
    emit preferenceChanged();
    emit isDirtyChanged();
}

QVariant PreferenceViewModel::preference() const {
    QVariantMap map;
    map["id"] = QString::fromStdString(m_preference.id());
    map["userId"] = QString::fromStdString(m_preference.userId());
    map["favoriteCategory"] = QString::fromStdString(m_preference.favoriteCategory());
    map["preferredBudget"] = QString::fromStdString(m_preference.preferredBudget());
    map["maxDistance"] = m_preference.maxDistance();
    map["enableNotification"] = m_preference.enableNotification();
    map["notificationTime"] = QString::fromStdString(m_preference.notificationTime());
    
    return map;
}

bool PreferenceViewModel::isDirty() const {
    return m_isDirty;
}

void PreferenceViewModel::setFavoriteCategory(const QString& category) {
    m_preference.setFavoriteCategory(category.toStdString());
    m_isDirty = true;
    emit preferenceChanged();
    emit isDirtyChanged();
}

void PreferenceViewModel::setPreferredBudget(const QString& budget) {
    m_preference.setPreferredBudget(budget.toStdString());
    m_isDirty = true;
    emit preferenceChanged();
    emit isDirtyChanged();
}

void PreferenceViewModel::setMaxDistance(double distance) {
    m_preference.setMaxDistance(distance);
    m_isDirty = true;
    emit preferenceChanged();
    emit isDirtyChanged();
}

void PreferenceViewModel::setEnableNotification(bool enabled) {
    m_preference.setEnableNotification(enabled);
    m_isDirty = true;
    emit preferenceChanged();
    emit isDirtyChanged();
}

void PreferenceViewModel::setNotificationTime(const QString& time) {
    m_preference.setNotificationTime(time.toStdString());
    m_isDirty = true;
    emit preferenceChanged();
    emit isDirtyChanged();
}

bool PreferenceViewModel::save() {
    if (!m_preferenceService) {
        emit errorOccurred("Service not initialized");
        return false;
    }
    
    bool success = m_preferenceService->savePreference(m_preference);
    
    if (success) {
        m_isDirty = false;
        emit isDirtyChanged();
        emit savedSuccessfully();
    } else {
        emit errorOccurred("Failed to save preference");
    }
    
    return success;
}

}
}