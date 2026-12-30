#include "NavigationBar.h"
#include <QHBoxLayout>

namespace eatdecider {
namespace presentation {

NavigationBar::NavigationBar(QWidget* parent) : QWidget(parent) {
    setStyleSheet("background-color: #0A0E17; border-top: 1px solid rgba(255,255,255,0.08);");
    
    QHBoxLayout* layout = new QHBoxLayout(this);
    layout->setSpacing(0);
    layout->setContentsMargins(0, 0, 0, 0);
    
    m_homeButton = new QPushButton("🏠 首页", this);
    m_homeButton->setObjectName("homeButton");
    m_historyButton = new QPushButton("📋 历史", this);
    m_historyButton->setObjectName("historyButton");
    m_settingsButton = new QPushButton("⚙️", this);
    m_settingsButton->setObjectName("settingsButton");
    
    QString inactiveStyle = R"(
        QPushButton {
            flex: 1;
            padding: 12px 8px;
            border: none;
            background-color: transparent;
            color: rgba(255,255,255,0.5);
            font-size: 14px;
            border-bottom: 2px solid transparent;
        }
        QPushButton:hover {
            color: rgba(255,255,255,0.8);
            background-color: rgba(255,255,255,0.05);
        }
    )";
    
    QString activeStyle = R"(
        QPushButton {
            flex: 1;
            padding: 12px 8px;
            border: none;
            background-color: transparent;
            color: #FF6B35;
            font-size: 14px;
            font-weight: bold;
            border-bottom: 2px solid #FF6B35;
        }
    )";
    
    m_homeButton->setStyleSheet(activeStyle);
    m_historyButton->setStyleSheet(inactiveStyle);
    m_settingsButton->setStyleSheet(R"(
        QPushButton {
            padding: 12px 16px;
            border: none;
            background-color: transparent;
            color: rgba(255,255,255,0.5);
            font-size: 16px;
        }
        QPushButton:hover {
            color: rgba(255,255,255,0.8);
        }
    )");
    
    layout->addWidget(m_homeButton);
    layout->addWidget(m_historyButton);
    layout->addStretch();
    layout->addWidget(m_settingsButton);
    
    connect(m_homeButton, &QPushButton::clicked, this, &NavigationBar::onHomeClicked);
    connect(m_historyButton, &QPushButton::clicked, this, &NavigationBar::onHistoryClicked);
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
}

void NavigationBar::setActiveTab(NavigationManager::Page page) {
    QString inactiveStyle = R"(
        QPushButton {
            flex: 1;
            padding: 12px 8px;
            border: none;
            background-color: transparent;
            color: rgba(255,255,255,0.5);
            font-size: 14px;
            border-bottom: 2px solid transparent;
        }
        QPushButton:hover {
            color: rgba(255,255,255,0.8);
            background-color: rgba(255,255,255,0.05);
        }
    )";
    
    QString activeStyle = R"(
        QPushButton {
            flex: 1;
            padding: 12px 8px;
            border: none;
            background-color: transparent;
            color: #FF6B35;
            font-size: 14px;
            font-weight: bold;
            border-bottom: 2px solid #FF6B35;
        }
    )";
    
    m_homeButton->setStyleSheet(inactiveStyle);
    m_historyButton->setStyleSheet(inactiveStyle);
    
    switch(page) {
        case NavigationManager::PAGE_HOME:
            m_homeButton->setStyleSheet(activeStyle);
            break;
        case NavigationManager::PAGE_HISTORY:
            m_historyButton->setStyleSheet(activeStyle);
            break;
        case NavigationManager::PAGE_SETTINGS:
            break;
    }
}

}
}