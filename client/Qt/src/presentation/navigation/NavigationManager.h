#ifndef NAVIGATIONMANAGER_H
#define NAVIGATIONMANAGER_H

#include <QObject>
#include <QStackedWidget>

namespace eatdecider {
namespace presentation {

class NavigationManager : public QObject {
    Q_OBJECT
public:
    enum Page {
        PAGE_HOME,
        PAGE_HISTORY,
        PAGE_SETTINGS
    };
    
    explicit NavigationManager(QStackedWidget* stackedWidget, QObject* parent = nullptr);
    ~NavigationManager() override = default;
    
    Page currentPage() const;
    void navigateTo(Page page);
    
    void navigateToHome();
    void navigateToHistory();
    void navigateToSettings();

signals:
    void pageChanged(Page page);

private:
    QStackedWidget* m_stackedWidget = nullptr;
    Page m_currentPage = PAGE_HOME;
};

}
}

#endif