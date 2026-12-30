#include "HomePage.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QSpacerItem>
#include <QMessageBox>
#include "../../domain/models/Poi.h"

namespace eatdecider {
namespace presentation {

HomePage::HomePage(QWidget* parent) : QWidget(parent) {
    setStyleSheet("background-color: #0A0E17;");
    
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    
    QWidget* headerWidget = new QWidget(this);
    headerWidget->setStyleSheet("padding: 40px 16px 20px;");
    QVBoxLayout* headerLayout = new QVBoxLayout(headerWidget);
    headerLayout->setSpacing(8);
    
    QLabel* titleLabel = new QLabel("🍽️ 今天吃什么", this);
    titleLabel->setStyleSheet("font-size: 32px; font-weight: bold; color: white; text-align: center;");
    
    QLabel* subtitleLabel = new QLabel("让 AI 帮你决定，告别选择困难", this);
    subtitleLabel->setStyleSheet("font-size: 14px; color: rgba(255,255,255,0.5); text-align: center;");
    
    headerLayout->addWidget(titleLabel);
    headerLayout->addWidget(subtitleLabel);
    mainLayout->addWidget(headerWidget);
    
    m_filterPanel = new FilterPanel(this);
    mainLayout->addWidget(m_filterPanel);
    
    QWidget* contentWidget = new QWidget(this);
    contentWidget->setStyleSheet("padding: 20px 16px;");
    QVBoxLayout* contentLayout = new QVBoxLayout(contentWidget);
    contentLayout->setSpacing(24);
    
    QWidget* buttonWidget = new QWidget(this);
    QHBoxLayout* buttonLayout = new QHBoxLayout(buttonWidget);
    buttonLayout->setContentsMargins(0, 0, 0, 0);
    
    m_startButton = new QPushButton("🎲 开始抽奖", this);
    m_startButton->setStyleSheet(R"(
        QPushButton {
            padding: 16px 48px;
            border-radius: 24px;
            border: none;
            background-color: #FF6B35;
            color: white;
            font-size: 18px;
            font-weight: bold;
        }
        QPushButton:hover {
            background-color: #E55A2B;
        }
        QPushButton:pressed {
            background-color: #CC4A1F;
        }
        QPushButton:disabled {
            background-color: #4A5568;
            color: rgba(255,255,255,0.5);
        }
    )");
    
    buttonLayout->addStretch();
    buttonLayout->addWidget(m_startButton);
    buttonLayout->addStretch();
    
    contentLayout->addWidget(buttonWidget);
    
    m_resultCard = new ResultCard(this);
    contentLayout->addWidget(m_resultCard);
    
    mainLayout->addWidget(contentWidget);
    mainLayout->addStretch();
    
    connect(m_startButton, &QPushButton::clicked, this, &HomePage::onStartLottery);
    connect(m_resultCard, &ResultCard::redrawClicked, this, &HomePage::onRedraw);
    connect(m_resultCard, &ResultCard::navigateClicked, this, &HomePage::onNavigate);
}

void HomePage::setLotteryViewModel(application::LotteryViewModel* viewModel) {
    m_lotteryViewModel = viewModel;
    
    connect(m_lotteryViewModel, &application::LotteryViewModel::currentPoiChanged, 
            this, &HomePage::onCurrentPoiChanged);
    connect(m_lotteryViewModel, &application::LotteryViewModel::isSpinningChanged, 
            this, &HomePage::onIsSpinningChanged);
}

void HomePage::setFilterViewModel(application::FilterViewModel* viewModel) {
    m_filterViewModel = viewModel;
    m_filterPanel->setFilterViewModel(viewModel);
}

void HomePage::onStartLottery() {
    if (!m_lotteryViewModel) return;
    
    QVariantMap location;
    location["lat"] = 31.2304;
    location["lng"] = 121.4737;
    
    QVariantMap filter = m_filterPanel->getFilterData();
    
    m_lotteryViewModel->startLottery(location, filter);
}

void HomePage::onRedraw() {
    if (!m_lotteryViewModel) return;
    m_lotteryViewModel->redraw();
}

void HomePage::onNavigate() {
    QMessageBox::information(this, "导航", "正在打开地图导航...");
}

void HomePage::onCurrentPoiChanged() {
    if (!m_lotteryViewModel) return;
    
    domain::Poi poi = m_lotteryViewModel->getCurrentPoi();
    m_resultCard->setPoi(poi);
}

void HomePage::onIsSpinningChanged() {
    if (!m_lotteryViewModel) return;
    
    m_startButton->setEnabled(!m_lotteryViewModel->isSpinning());
    m_resultCard->showSpinning(m_lotteryViewModel->isSpinning());
}

}
}