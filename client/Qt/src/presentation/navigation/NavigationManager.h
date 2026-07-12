#ifndef NAVIGATION_MANAGER_H
#define NAVIGATION_MANAGER_H

#include <QObject>
#include <QString>
#include <QStackedWidget>

namespace eatdecider {
namespace presentation {

class NavigationManager : public QObject {
    Q_OBJECT
public:
    enum Page {
        PAGE_HOME,
        PAGE_LOTTERY,
        PAGE_HISTORY,
        PAGE_SETTINGS
    };
    
    explicit NavigationManager(QStackedWidget* stackedWidget, QObject* parent = nullptr);
    
    Page currentPage() const;
    
    void navigateTo(Page page);
    
    void navigateToHome();
    void navigateToHistory();
    void navigateToSettings();

signals:
    void pageChanged(Page page);

private:
    Page m_currentPage = PAGE_HOME;
    QStackedWidget* m_stackedWidget = nullptr;
};

}
}

#endif