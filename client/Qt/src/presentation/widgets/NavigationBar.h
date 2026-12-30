#ifndef NAVIGATIONBAR_H
#define NAVIGATIONBAR_H

#include <QWidget>
#include <QPushButton>
#include "../navigation/NavigationManager.h"

namespace eatdecider {
namespace presentation {

class NavigationBar : public QWidget {
    Q_OBJECT
public:
    explicit NavigationBar(QWidget* parent = nullptr);
    ~NavigationBar() override = default;
    
    void setNavigationManager(NavigationManager* manager);
    void setActiveTab(NavigationManager::Page page);
    
private slots:
    void onHomeClicked();
    void onHistoryClicked();
    void onSettingsClicked();

private:
    QPushButton* m_homeButton = nullptr;
    QPushButton* m_historyButton = nullptr;
    QPushButton* m_settingsButton = nullptr;
    NavigationManager* m_navigationManager = nullptr;
};

}
}

#endif