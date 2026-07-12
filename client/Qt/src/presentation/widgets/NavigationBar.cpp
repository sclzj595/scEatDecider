#include "NavigationBar.h"
#include <QHBoxLayout>

namespace eatdecider {
namespace presentation {

NavigationBar::NavigationBar(QWidget* parent) : QWidget(parent) {
    QHBoxLayout* layout = new QHBoxLayout(this);
    layout->setSpacing(8);
    layout->setContentsMargins(16, 8, 16, 8);
    
    m_homeButton = new QPushButton("🏠 首页", this);
    m_historyButton = new QPushButton("📋 历史", this);
    m_settingsButton = new QPushButton("⚙️ 设置", this);
    
    m_homeButton->setStyleSheet(R"(
        QPushButton {
            padding: 8px 16px;
            border-radius: 8px;
            border: none;
            background-color: #1A1F2E;
            color: rgba(255,255,255,0.7);
            font-size: 14px;
        }
        QPushButton:hover {
            background-color: #252B3C;
            color: white;
        }
        QPushButton:pressed {
            background-color: #FF6B35;
            color: white;
        }
    )");
    
    m_historyButton->setStyleSheet(m_homeButton->styleSheet());
    m_settingsButton->setStyleSheet(m_homeButton->styleSheet());
    
    layout->addWidget(m_homeButton);
    layout->addWidget(m_historyButton);
    layout->addStretch();
    layout->addWidget(m_settingsButton);
    
    connect(m_homeButton, &QPushButton::clicked, this, &NavigationBar::onHomeClicked);
    connect(m_historyButton, &QPushButton::clicked, this, &NavigationBar::onHistoryClicked);
    connect(m_settingsButton, &QPushButton::clicked, this, &NavigationBar::onSettingsClicked);
}

void NavigationBar::setNavigationManager(NavigationManager* manager) {
    m_navigationManager = manager;
}

void NavigationBar::onHomeClicked() {
    if (m_navigationManager) {
        m_navigationManager->navigateTo(NavigationManager::PAGE_HOME);
    }
}

void NavigationBar::onHistoryClicked() {
    if (m_navigationManager) {
        m_navigationManager->navigateTo(NavigationManager::PAGE_HISTORY);
    }
}

void NavigationBar::onSettingsClicked() {
    if (m_navigationManager) {
        m_navigationManager->navigateTo(NavigationManager::PAGE_SETTINGS);
    }
}

void NavigationBar::setActiveTab(NavigationManager::Page page) {
    m_homeButton->setStyleSheet(R"(
        QPushButton {
            padding: 8px 16px;
            border-radius: 8px;
            border: none;
            background-color: #1A1F2E;
            color: rgba(255,255,255,0.7);
            font-size: 14px;
        }
        QPushButton:hover {
            background-color: #252B3C;
            color: white;
        }
        QPushButton:pressed {
            background-color: #FF6B35;
            color: white;
        }
    )");
    m_historyButton->setStyleSheet(m_homeButton->styleSheet());
    m_settingsButton->setStyleSheet(m_homeButton->styleSheet());
    
    switch(page) {
        case NavigationManager::PAGE_HOME:
            m_homeButton->setStyleSheet(R"(
                QPushButton {
                    padding: 8px 16px;
                    border-radius: 8px;
                    border: none;
                    background-color: #FF6B35;
                    color: white;
                    font-size: 14px;
                }
            )");
            break;
        case NavigationManager::PAGE_HISTORY:
            m_historyButton->setStyleSheet(R"(
                QPushButton {
                    padding: 8px 16px;
                    border-radius: 8px;
                    border: none;
                    background-color: #FF6B35;
                    color: white;
                    font-size: 14px;
                }
            )");
            break;
        case NavigationManager::PAGE_SETTINGS:
            m_settingsButton->setStyleSheet(R"(
                QPushButton {
                    padding: 8px 16px;
                    border-radius: 8px;
                    border: none;
                    background-color: #FF6B35;
                    color: white;
                    font-size: 14px;
                }
            )");
            break;
    }
}

}
}