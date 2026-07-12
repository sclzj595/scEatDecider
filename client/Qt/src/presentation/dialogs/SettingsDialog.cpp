#include "SettingsDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QSpinBox>
#include <QCheckBox>
#include <QPushButton>

namespace eatdecider {
namespace presentation {

SettingsDialog::SettingsDialog(QWidget* parent) : QDialog(parent) {
    setWindowTitle("⚙️ 设置");
    setMinimumSize(400, 300);
    setStyleSheet("background-color: #0A0E17; color: white;");
    
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(16);
    mainLayout->setContentsMargins(24, 24, 24, 24);
    
    QLabel* titleLabel = new QLabel("偏好设置", this);
    titleLabel->setStyleSheet("font-size: 20px; font-weight: bold;");
    mainLayout->addWidget(titleLabel);
    
    QWidget* favoriteCategoryWidget = new QWidget(this);
    QHBoxLayout* categoryLayout = new QHBoxLayout(favoriteCategoryWidget);
    categoryLayout->setSpacing(12);
    
    QLabel* categoryLabel = new QLabel("偏好菜系:", this);
    categoryLabel->setStyleSheet("color: rgba(255,255,255,0.7);");
    
    QLineEdit* categoryEdit = new QLineEdit(this);
    categoryEdit->setStyleSheet(R"(
        QLineEdit {
            padding: 8px 12px;
            border-radius: 6px;
            border: 1px solid rgba(255,255,255,0.1);
            background-color: #1A1F2E;
            color: white;
        }
    )");
    
    categoryLayout->addWidget(categoryLabel);
    categoryLayout->addWidget(categoryEdit);
    mainLayout->addWidget(favoriteCategoryWidget);
    
    QWidget* distanceWidget = new QWidget(this);
    QHBoxLayout* distanceLayout = new QHBoxLayout(distanceWidget);
    distanceLayout->setSpacing(12);
    
    QLabel* distanceLabel = new QLabel("最大距离(米):", this);
    distanceLabel->setStyleSheet("color: rgba(255,255,255,0.7);");
    
    QSpinBox* distanceSpin = new QSpinBox(this);
    distanceSpin->setRange(100, 10000);
    distanceSpin->setSingleStep(100);
    distanceSpin->setStyleSheet(R"(
        QSpinBox {
            padding: 8px 12px;
            border-radius: 6px;
            border: 1px solid rgba(255,255,255,0.1);
            background-color: #1A1F2E;
            color: white;
        }
    )");
    
    distanceLayout->addWidget(distanceLabel);
    distanceLayout->addWidget(distanceSpin);
    mainLayout->addWidget(distanceWidget);
    
    QWidget* notificationWidget = new QWidget(this);
    QHBoxLayout* notificationLayout = new QHBoxLayout(notificationWidget);
    notificationLayout->setSpacing(12);
    
    QCheckBox* notificationCheck = new QCheckBox("启用用餐提醒", this);
    notificationCheck->setStyleSheet("color: rgba(255,255,255,0.7);");
    
    notificationLayout->addWidget(notificationCheck);
    mainLayout->addWidget(notificationWidget);
    
    QWidget* buttonWidget = new QWidget(this);
    QHBoxLayout* buttonLayout = new QHBoxLayout(buttonWidget);
    buttonLayout->setSpacing(12);
    
    QPushButton* saveButton = new QPushButton("保存", this);
    saveButton->setStyleSheet(R"(
        QPushButton {
            padding: 8px 24px;
            border-radius: 6px;
            border: none;
            background-color: #FF6B35;
            color: white;
        }
        QPushButton:hover {
            background-color: #E55A2B;
        }
    )");
    
    QPushButton* resetButton = new QPushButton("重置", this);
    resetButton->setStyleSheet(R"(
        QPushButton {
            padding: 8px 24px;
            border-radius: 6px;
            border: none;
            background-color: #252B3C;
            color: white;
        }
        QPushButton:hover {
            background-color: #2E3648;
        }
    )");
    
    buttonLayout->addStretch();
    buttonLayout->addWidget(resetButton);
    buttonLayout->addWidget(saveButton);
    mainLayout->addWidget(buttonWidget);
    
    connect(saveButton, &QPushButton::clicked, this, &SettingsDialog::onSave);
    connect(resetButton, &QPushButton::clicked, this, &SettingsDialog::onReset);
}

void SettingsDialog::setPreferenceViewModel(application::PreferenceViewModel* viewModel) {
    m_viewModel = viewModel;
    
    connect(m_viewModel, &application::PreferenceViewModel::preferenceChanged, 
            this, &SettingsDialog::onPreferenceChanged);
}

void SettingsDialog::onSave() {
    if (!m_viewModel) return;
    
    bool success = m_viewModel->save();
    if (success) {
        accept();
    }
}

void SettingsDialog::onReset() {
    if (!m_viewModel) return;
    reject();
}

void SettingsDialog::onPreferenceChanged() {
}

}
}