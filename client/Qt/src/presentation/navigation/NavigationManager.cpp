#include "NavigationManager.h"

namespace eatdecider {
namespace presentation {

NavigationManager::NavigationManager(QStackedWidget* stackedWidget, QObject* parent) 
    : QObject(parent), m_stackedWidget(stackedWidget) {}

NavigationManager::Page NavigationManager::currentPage() const {
    return m_currentPage;
}

void NavigationManager::navigateTo(Page page) {
    if (m_currentPage != page) {
        m_currentPage = page;
        if (m_stackedWidget) {
            switch(page) {
                case PAGE_HOME:
                    m_stackedWidget->setCurrentIndex(0);
                    break;
                case PAGE_HISTORY:
                    m_stackedWidget->setCurrentIndex(1);
                    break;
                default:
                    break;
            }
        }
        emit pageChanged(page);
    }
}

void NavigationManager::navigateToHome() {
    navigateTo(PAGE_HOME);
}

void NavigationManager::navigateToHistory() {
    navigateTo(PAGE_HISTORY);
}

void NavigationManager::navigateToSettings() {
    navigateTo(PAGE_SETTINGS);
}

}
}