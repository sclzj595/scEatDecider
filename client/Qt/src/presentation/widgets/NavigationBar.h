#ifndef NAVIGATION_BAR_H
#define NAVIGATION_BAR_H

#include <QWidget>
#include <QPushButton>
#include "../navigation/NavigationManager.h"

namespace eatdecider {
namespace presentation {

class NavigationBar : public QWidget {
    Q_OBJECT
public:
    explicit NavigationBar(QWidget* parent = nullptr);
    
    void setNavigationManager(NavigationManager* manager);
    void setActiveTab(NavigationManager::Page page);

signals:
    void homeClicked();
    void historyClicked();
    void settingsClicked();

private slots:
    void onHomeClicked();
    void onHistoryClicked();
    void onSettingsClicked();

private:
    NavigationManager* m_navigationManager = nullptr;
    QPushButton* m_homeButton = nullptr;
    QPushButton* m_historyButton = nullptr;
    QPushButton* m_settingsButton = nullptr;
};

}
}

#endif