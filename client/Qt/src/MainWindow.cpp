#include "MainWindow.h"
#include "./infrastructure/repository/HistoryRepository.h"
#include "./infrastructure/repository/PreferenceRepository.h"
#include "./common/constants/AppConstants.h"
#include <QVBoxLayout>
#include <QCoreApplication>

namespace eatdecider {

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("EatDecider - 今天吃什么");
    setMinimumSize(400, 600);
    setStyleSheet("background-color: #0A0E17;");
    
    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    
    m_stackedWidget = new QStackedWidget(this);
    mainLayout->addWidget(m_stackedWidget);
    
    m_navigationBar = new presentation::NavigationBar(this);
    mainLayout->addWidget(m_navigationBar);
    
    initServices();
    initViewModels();
    initPages();
    
    m_navigationManager = new presentation::NavigationManager(m_stackedWidget);
    
    connect(m_navigationBar, &presentation::NavigationBar::homeClicked, 
            m_navigationManager, &presentation::NavigationManager::navigateToHome);
    connect(m_navigationBar, &presentation::NavigationBar::historyClicked, 
            m_navigationManager, &presentation::NavigationManager::navigateToHistory);
    connect(m_navigationBar, &presentation::NavigationBar::settingsClicked, 
            this, [this]() {
        m_settingsDialog = new presentation::SettingsDialog(this);
        m_settingsDialog->setPreferenceViewModel(m_preferenceViewModel);
        m_settingsDialog->exec();
        delete m_settingsDialog;
        m_settingsDialog = nullptr;
    });
    
    connect(m_navigationManager, &presentation::NavigationManager::pageChanged, 
            this, &MainWindow::onPageChanged);
    
    m_navigationManager->navigateToHome();
}

MainWindow::~MainWindow() {
    delete m_lotteryViewModel;
    delete m_historyViewModel;
    delete m_preferenceViewModel;
    delete m_filterViewModel;
    
    delete m_decisionService;
    delete m_historyService;
    delete m_preferenceService;
    
    delete m_navigationManager;
}

void MainWindow::initServices() {
    QString dbPath = QString("%1/%2").arg(QCoreApplication::applicationDirPath()).arg(common::AppConstants::DB_NAME);
    
    m_decisionService = new application::DecisionService();
    m_decisionService->init(dbPath, common::AppConstants::API_BASE_URL);
    
    m_historyService = new application::HistoryService();
    m_historyService->init(dbPath);
    
    m_preferenceService = new application::PreferenceService();
    m_preferenceService->init(dbPath);
}

void MainWindow::initViewModels() {
    m_lotteryViewModel = new application::LotteryViewModel(m_decisionService);
    m_historyViewModel = new application::HistoryViewModel(m_historyService);
    m_preferenceViewModel = new application::PreferenceViewModel(m_preferenceService);
    m_filterViewModel = new application::FilterViewModel();
}

void MainWindow::initPages() {
    m_homePage = new presentation::HomePage(this);
    m_homePage->setLotteryViewModel(m_lotteryViewModel);
    m_homePage->setFilterViewModel(m_filterViewModel);
    
    m_historyPage = new presentation::HistoryPage(this);
    m_historyPage->setHistoryViewModel(m_historyViewModel);
    
    m_stackedWidget->addWidget(m_homePage);
    m_stackedWidget->addWidget(m_historyPage);
}

void MainWindow::onPageChanged(presentation::NavigationManager::Page page) {
    m_navigationBar->setActiveTab(page);
}

}
