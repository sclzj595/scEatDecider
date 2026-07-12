#include "ResultCard.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QMovie>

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
    
    QLabel* nameLabel = new QLabel(this);
    nameLabel->setObjectName("nameLabel");
    nameLabel->setStyleSheet(R"(
        #nameLabel {
            font-size: 28px;
            font-weight: bold;
            color: #FF6B35;
            text-align: center;
        }
    )");
    
    QHBoxLayout* infoLayout = new QHBoxLayout();
    infoLayout->setSpacing(24);
    
    QLabel* categoryLabel = new QLabel(this);
    categoryLabel->setObjectName("categoryLabel");
    categoryLabel->setStyleSheet("color: rgba(255,255,255,0.7); font-size: 14px;");
    
    QLabel* distanceLabel = new QLabel(this);
    distanceLabel->setObjectName("distanceLabel");
    distanceLabel->setStyleSheet("color: rgba(255,255,255,0.7); font-size: 14px;");
    
    QLabel* ratingLabel = new QLabel(this);
    ratingLabel->setObjectName("ratingLabel");
    ratingLabel->setStyleSheet("color: rgba(255,255,255,0.7); font-size: 14px;");
    
    QLabel* priceLabel = new QLabel(this);
    priceLabel->setObjectName("priceLabel");
    priceLabel->setStyleSheet("color: rgba(255,255,255,0.7); font-size: 14px;");
    
    infoLayout->addWidget(categoryLabel);
    infoLayout->addWidget(distanceLabel);
    infoLayout->addWidget(ratingLabel);
    infoLayout->addWidget(priceLabel);
    
    contentLayout->addWidget(nameLabel);
    contentLayout->addLayout(infoLayout);
    mainLayout->addWidget(contentWidget);
    
    QWidget* buttonWidget = new QWidget(this);
    QHBoxLayout* buttonLayout = new QHBoxLayout(buttonWidget);
    buttonLayout->setSpacing(16);
    
    QPushButton* redrawButton = new QPushButton("🔄 换一家", this);
    redrawButton->setStyleSheet(R"(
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
    )");
    
    QPushButton* navigateButton = new QPushButton("📍 去这里", this);
    navigateButton->setStyleSheet(R"(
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
    )");
    
    buttonLayout->addStretch();
    buttonLayout->addWidget(redrawButton);
    buttonLayout->addWidget(navigateButton);
    buttonLayout->addStretch();
    
    mainLayout->addWidget(buttonWidget);
    
    connect(redrawButton, &QPushButton::clicked, this, &ResultCard::redrawClicked);
    connect(navigateButton, &QPushButton::clicked, this, &ResultCard::navigateClicked);
}

void ResultCard::setPoi(const domain::Poi& poi) {
    m_poi = poi;
    updateUI();
}

void ResultCard::showSpinning(bool show) {
    m_isSpinning = show;
    updateUI();
}

void ResultCard::updateUI() {
    QLabel* nameLabel = findChild<QLabel*>("nameLabel");
    QLabel* categoryLabel = findChild<QLabel*>("categoryLabel");
    QLabel* distanceLabel = findChild<QLabel*>("distanceLabel");
    QLabel* ratingLabel = findChild<QLabel*>("ratingLabel");
    QLabel* priceLabel = findChild<QLabel*>("priceLabel");
    
    if (m_isSpinning) {
        if (nameLabel) nameLabel->setText("🎲 正在抽取...");
        if (categoryLabel) categoryLabel->setText("");
        if (distanceLabel) distanceLabel->setText("");
        if (ratingLabel) ratingLabel->setText("");
        if (priceLabel) priceLabel->setText("");
    } else {
        if (nameLabel) nameLabel->setText(QString::fromStdString(m_poi.name()));
        if (categoryLabel) categoryLabel->setText("🍽️ " + QString::fromStdString(m_poi.category()));
        if (distanceLabel) distanceLabel->setText("📏 " + QString::number(m_poi.distance()) + "m");
        if (ratingLabel) ratingLabel->setText("⭐ " + QString::number(m_poi.rating()));
        if (priceLabel) priceLabel->setText("💰 ¥" + QString::number(m_poi.avgPrice()) + "/人");
    }
}

}
}