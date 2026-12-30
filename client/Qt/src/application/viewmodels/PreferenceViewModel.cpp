#include "PreferenceViewModel.h"
#include <QVariantMap>

namespace eatdecider {
namespace application {

PreferenceViewModel::PreferenceViewModel(QObject* parent) : QObject(parent) {}

PreferenceViewModel::PreferenceViewModel(PreferenceService* service, QObject* parent) 
    : QObject(parent), m_preferenceService(service) {}

void PreferenceViewModel::setPreferenceService(PreferenceService* service) {
    m_preferenceService = service;
}

void PreferenceViewModel::loadPreference(const QString& userId) {
    Q_UNUSED(userId);
    
    if (!m_preferenceService) {
        emit errorOccurred("Service not initialized");
        return;
    }
    
    m_preferenceService->getPreference([this](bool success, const domain::Preference& pref) {
        if (success) {
            m_preference = pref;
            m_isDirty = false;
            emit preferenceChanged();
            emit isDirtyChanged();
        } else {
            emit errorOccurred("Failed to load preference");
        }
    });
}

QVariant PreferenceViewModel::preference() const {
    QVariantMap map;
    map["userId"] = QString::fromStdString(m_preference.userId());
    map["defaultDistance"] = static_cast<int>(m_preference.maxDistance());
    map["defaultBudget"] = QString::fromStdString(m_preference.preferredBudget());
    map["defaultCategory"] = QString::fromStdString(m_preference.favoriteCategory());
    map["theme"] = "dark";
    map["enableNotification"] = m_preference.enableNotification();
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
    
    bool result = false;
    m_preferenceService->updatePreference(m_preference, [&result](bool success) {
        result = success;
    });
    
    if (result) {
        m_isDirty = false;
        emit isDirtyChanged();
        emit savedSuccessfully();
    }
    
    return result;
}

}
}