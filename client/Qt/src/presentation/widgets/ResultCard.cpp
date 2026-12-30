#include "ResultCard.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>

namespace eatdecider {
namespace presentation {

ResultCard::ResultCard(QWidget* parent) : QWidget(parent) {
    setStyleSheet(R"(
        background-color: #1A1F2E;
        border-radius: 12px;
        padding: 24px;
        border: 1px solid rgba(255,255,255,0.08);
    )");
    
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(16);
    
    QLabel* titleLabel = new QLabel("🎲 今天吃什么？", this);
    titleLabel->setStyleSheet("font-size: 18px; font-weight: bold; color: rgba(255,255,255,0.7);");
    mainLayout->addWidget(titleLabel);
    
    QWidget* contentWidget = new QWidget(this);
    QVBoxLayout* contentLayout = new QVBoxLayout(contentWidget);
    contentLayout->setSpacing(8);
    
    m_nameLabel = new QLabel(this);
    m_nameLabel->setStyleSheet(R"(
        font-size: 28px;
        font-weight: bold;
        color: #FF6B35;
        text-align: center;
    )");
    
    m_infoLabel = new QLabel(this);
    m_infoLabel->setStyleSheet("color: rgba(255,255,255,0.7); font-size: 14px; text-align: center;");
    
    contentLayout->addWidget(m_nameLabel);
    contentLayout->addWidget(m_infoLabel);
    mainLayout->addWidget(contentWidget);
    
    QWidget* buttonWidget = new QWidget(this);
    QHBoxLayout* buttonLayout = new QHBoxLayout(buttonWidget);
    buttonLayout->setSpacing(16);
    
    m_redrawButton = new QPushButton("🔄 换一家", this);
    m_redrawButton->setStyleSheet(R"(
        QPushButton {
            padding: 10px 24px;
            border-radius: 8px;
            border: none;
            background-color: #252B3C;
            color: white;
            font-size: 14px;
        }
        QPushButton:hover {
            background-color: #2E3648;
        }
        QPushButton:pressed {
            background-color: #1A1F2E;
        }
        QPushButton:disabled {
            background-color: #1A1F2E;
            color: rgba(255,255,255,0.3);
        }
    )");
    m_redrawButton->setEnabled(false);
    
    m_navigateButton = new QPushButton("📍 去这里", this);
    m_navigateButton->setStyleSheet(R"(
        QPushButton {
            padding: 10px 24px;
            border-radius: 8px;
            border: none;
            background-color: #FF6B35;
            color: white;
            font-size: 14px;
        }
        QPushButton:hover {
            background-color: #E55A2B;
        }
        QPushButton:pressed {
            background-color: #CC4A1F;
        }
        QPushButton:disabled {
            background-color: #4A5568;
            color: rgba(255,255,255,0.3);
        }
    )");
    m_navigateButton->setEnabled(false);
    
    buttonLayout->addStretch();
    buttonLayout->addWidget(m_redrawButton);
    buttonLayout->addWidget(m_navigateButton);
    buttonLayout->addStretch();
    
    mainLayout->addWidget(buttonWidget);
    
    connect(m_redrawButton, &QPushButton::clicked, this, &ResultCard::redrawClicked);
    connect(m_navigateButton, &QPushButton::clicked, this, &ResultCard::navigateClicked);
    
    m_nameLabel->setText("点击开始抽奖");
    m_infoLabel->setText("");
}

void ResultCard::setPoi(const domain::Poi& poi) {
    m_currentPoi = poi;
    
    m_nameLabel->setText(poi.name());
    
    QString distanceStr = QString::number(poi.distance(), 'f', 0);
    QString ratingStr = QString::number(poi.rating(), 'f', 1);
    QString priceStr = QString::number(static_cast<int>(poi.pricePerPerson()));
    
    m_infoLabel->setText(QString("🍽️ %1  📏 %2m  ⭐ %3  💰 ¥%4/人")
        .arg(poi.category())
        .arg(distanceStr)
        .arg(ratingStr)
        .arg(priceStr));
    
    m_redrawButton->setEnabled(true);
    m_navigateButton->setEnabled(true);
}

void ResultCard::showSpinning(bool spinning) {
    if (spinning) {
        m_nameLabel->setText("🎲 正在抽取...");
        m_infoLabel->setText("");
        m_redrawButton->setEnabled(false);
        m_navigateButton->setEnabled(false);
    } else if (!m_currentPoi.name().isEmpty()) {
        setPoi(m_currentPoi);
    } else {
        m_nameLabel->setText("点击开始抽奖");
        m_infoLabel->setText("");
        m_redrawButton->setEnabled(false);
        m_navigateButton->setEnabled(false);
    }
}

}
}