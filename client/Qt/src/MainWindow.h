#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include "./presentation/navigation/NavigationManager.h"
#include "./presentation/pages/HomePage.h"
#include "./presentation/pages/HistoryPage.h"
#include "./presentation/dialogs/SettingsDialog.h"
#include "./presentation/widgets/NavigationBar.h"
#include "./application/services/DecisionService.h"
#include "./application/services/HistoryService.h"
#include "./application/services/PreferenceService.h"
#include "./application/viewmodels/LotteryViewModel.h"
#include "./application/viewmodels/HistoryViewModel.h"
#include "./application/viewmodels/PreferenceViewModel.h"
#include "./application/viewmodels/FilterViewModel.h"

namespace eatdecider {

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void onPageChanged(presentation::NavigationManager::Page page);

private:
    void initServices();
    void initViewModels();
    void initPages();
    
    presentation::NavigationManager* m_navigationManager = nullptr;
    QStackedWidget* m_stackedWidget = nullptr;
    presentation::NavigationBar* m_navigationBar = nullptr;
    presentation::HomePage* m_homePage = nullptr;
    presentation::HistoryPage* m_historyPage = nullptr;
    presentation::SettingsDialog* m_settingsDialog = nullptr;
    
    application::DecisionService* m_decisionService = nullptr;
    application::HistoryService* m_historyService = nullptr;
    application::PreferenceService* m_preferenceService = nullptr;
    
    application::LotteryViewModel* m_lotteryViewModel = nullptr;
    application::HistoryViewModel* m_historyViewModel = nullptr;
    application::PreferenceViewModel* m_preferenceViewModel = nullptr;
    application::FilterViewModel* m_filterViewModel = nullptr;
};

}

#endif