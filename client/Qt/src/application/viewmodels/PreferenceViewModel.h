#ifndef PREFERENCE_VIEW_MODEL_H
#define PREFERENCE_VIEW_MODEL_H

#include <QObject>
#include <QString>
#include <QVariant>
#include "../../domain/models/Preference.h"
#include "../services/PreferenceService.h"

namespace eatdecider {
namespace application {

class PreferenceViewModel : public QObject {
    Q_OBJECT
    Q_PROPERTY(QVariant preference READ preference NOTIFY preferenceChanged)
    Q_PROPERTY(bool isDirty READ isDirty NOTIFY isDirtyChanged)
    
public:
    explicit PreferenceViewModel(QObject* parent = nullptr);
    explicit PreferenceViewModel(PreferenceService* service, QObject* parent = nullptr);
    
    void setPreferenceService(PreferenceService* service);
    void loadPreference(const QString& userId);
    
    QVariant preference() const;
    bool isDirty() const;
    
    Q_INVOKABLE void setFavoriteCategory(const QString& category);
    Q_INVOKABLE void setPreferredBudget(const QString& budget);
    Q_INVOKABLE void setMaxDistance(double distance);
    Q_INVOKABLE void setEnableNotification(bool enabled);
    Q_INVOKABLE void setNotificationTime(const QString& time);
    Q_INVOKABLE bool save();

signals:
    void preferenceChanged();
    void isDirtyChanged();
    void errorOccurred(const QString& message);
    void savedSuccessfully();

private:
    PreferenceService* m_preferenceService = nullptr;
    domain::Preference m_preference;
    bool m_isDirty = false;
};

}
}

#endif