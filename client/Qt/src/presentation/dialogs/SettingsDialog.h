#ifndef SETTINGS_DIALOG_H
#define SETTINGS_DIALOG_H

#include <QDialog>
#include "../../application/viewmodels/PreferenceViewModel.h"

namespace eatdecider {
namespace presentation {

class SettingsDialog : public QDialog {
    Q_OBJECT
public:
    explicit SettingsDialog(QWidget* parent = nullptr);
    
    void setPreferenceViewModel(application::PreferenceViewModel* viewModel);

private slots:
    void onSave();
    void onReset();
    void onPreferenceChanged();

private:
    application::PreferenceViewModel* m_viewModel = nullptr;
};

}
}

#endif