#include "LotteryPage.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QLabel>
#include <QPushButton>

namespace eatdecider {
namespace presentation {

LotteryPage::LotteryPage(QWidget* parent) : QWidget(parent) {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(16);
    mainLayout->setContentsMargins(16, 16, 16, 16);
    
    m_titleLabel = new QLabel("🎲 抽奖结果", this);
    m_titleLabel->setStyleSheet("font-size: 24px; font-weight: bold; color: white; text-align: center;");
    
    m_resultCard = new ResultCard(this);
    
    m_statusLabel = new QLabel(this);
    m_statusLabel->setStyleSheet("font-size: 12px; color: rgba(255,255,255,0.4); text-align: center;");
    
    m_finishButton = new QPushButton("✅ 确认", this);
    m_finishButton->setStyleSheet(R"(
        QPushButton {
            padding: 12px 24px;
            border-radius: 12px;
            border: none;
            background-color: #FF6B35;
            color: white;
            font-size: 14px;
            font-weight: bold;
        }
        QPushButton:hover {
            background-color: #E55A2B;
        }
        QPushButton:pressed {
            background-color: #CC4A1F;
        }
    )");
    
    mainLayout->addWidget(m_titleLabel);
    mainLayout->addWidget(m_resultCard);
    mainLayout->addWidget(m_statusLabel);
    mainLayout->addStretch();
    mainLayout->addWidget(m_finishButton);
    
    connect(m_resultCard, &ResultCard::redrawClicked, this, &LotteryPage::onRedraw);
    connect(m_resultCard, &ResultCard::navigateClicked, this, &LotteryPage::onNavigate);
    connect(m_finishButton, &QPushButton::clicked, this, &LotteryPage::onFinish);
}

void LotteryPage::setLotteryViewModel(application::LotteryViewModel* viewModel) {
    m_lotteryViewModel = viewModel;
    
    connect(m_lotteryViewModel, &application::LotteryViewModel::currentPoiChanged, 
            this, &LotteryPage::onCurrentPoiChanged);
    connect(m_lotteryViewModel, &application::LotteryViewModel::isSpinningChanged, 
            this, &LotteryPage::onIsSpinningChanged);
    connect(m_lotteryViewModel, &application::LotteryViewModel::remainingCountChanged, 
            this, &LotteryPage::onRemainingCountChanged);
    connect(m_lotteryViewModel, &application::LotteryViewModel::poolTotalChanged, 
            this, &LotteryPage::onPoolTotalChanged);
}

void LotteryPage::onCurrentPoiChanged() {
    if (!m_lotteryViewModel) return;
    updateUI();
}

void LotteryPage::onIsSpinningChanged() {
    if (!m_lotteryViewModel) return;
    
    bool spinning = m_lotteryViewModel->isSpinning();
    m_resultCard->showSpinning(spinning);
    m_finishButton->setEnabled(!spinning);
}

void LotteryPage::onRemainingCountChanged() {
    if (!m_lotteryViewModel) return;
    updateUI();
}

void LotteryPage::onPoolTotalChanged() {
    if (!m_lotteryViewModel) return;
    updateUI();
}

void LotteryPage::updateUI() {
    if (!m_lotteryViewModel) return;
    
    domain::Poi poi = m_lotteryViewModel->getCurrentPoi();
    m_resultCard->setPoi(poi);
    
    m_statusLabel->setText(QString("剩余可选：%1 / %2").arg(
        m_lotteryViewModel->remainingCount()).arg(m_lotteryViewModel->poolTotal()));
}

void LotteryPage::onRedraw() {
    if (!m_lotteryViewModel) return;
    m_lotteryViewModel->redraw();
}

void LotteryPage::onNavigate() {
    QMessageBox::information(this, "导航", "正在打开地图导航...");
}

void LotteryPage::onFinish() {
    if (!m_lotteryViewModel) return;
    m_lotteryViewModel->finish();
    QMessageBox::information(this, "完成", "已确认选择，记录已保存");
}

}
}