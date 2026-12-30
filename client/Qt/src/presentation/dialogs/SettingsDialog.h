#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QSpinBox>
#include <QCheckBox>
#include "../../domain/models/Preference.h"
#include "../../application/viewmodels/PreferenceViewModel.h"

namespace eatdecider {
namespace presentation {

class SettingsDialog : public QDialog
{
    Q_OBJECT
public:
    explicit SettingsDialog(QWidget* parent = nullptr);
    ~SettingsDialog() override = default;

    void setPreference(const domain::Preference& preference);
    void setPreferenceViewModel(application::PreferenceViewModel* viewModel);

private slots:
    void onSave();
    void onReset();
    void onPreferenceChanged();

private:
    application::PreferenceViewModel* m_viewModel = nullptr;
    QLineEdit* m_categoryEdit = nullptr;
    QSpinBox* m_distanceSpin = nullptr;
    QCheckBox* m_notificationCheck = nullptr;
};

}
}

#endif // SETTINGSDIALOG_H