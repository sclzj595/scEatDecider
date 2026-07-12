#include "MapPage.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>

namespace eatdecider {
namespace presentation {

MapPage::MapPage(QWidget* parent) : QWidget(parent) {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(16);
    mainLayout->setContentsMargins(16, 16, 16, 16);
    
    m_titleLabel = new QLabel("🗺️ 地图导航", this);
    m_titleLabel->setStyleSheet("font-size: 24px; font-weight: bold; color: white;");
    
    m_mapPlaceholder = new QLabel(this);
    m_mapPlaceholder->setStyleSheet(R"(
        QLabel {
            background-color: #1A1F2E;
            border-radius: 12px;
            border: 2px dashed rgba(255,255,255,0.2);
            min-height: 300px;
            display: flex;
            align-items: center;
            justify-content: center;
            color: rgba(255,255,255,0.4);
            font-size: 16px;
        }
    )");
    m_mapPlaceholder->setAlignment(Qt::AlignCenter);
    m_mapPlaceholder->setText("地图加载中...");
    
    m_poiInfoLabel = new QLabel(this);
    m_poiInfoLabel->setStyleSheet("font-size: 14px; color: rgba(255,255,255,0.8);");
    
    QWidget* buttonWidget = new QWidget(this);
    QHBoxLayout* buttonLayout = new QHBoxLayout(buttonWidget);
    buttonLayout->setSpacing(12);
    
    m_navigateButton = new QPushButton("🚀 开始导航", this);
    m_navigateButton->setStyleSheet(R"(
        QPushButton {
            padding: 14px 32px;
            border-radius: 12px;
            border: none;
            background-color: #FF6B35;
            color: white;
            font-size: 16px;
            font-weight: bold;
        }
        QPushButton:hover {
            background-color: #E55A2B;
        }
        QPushButton:pressed {
            background-color: #CC4A1F;
        }
    )");
    
    m_shareButton = new QPushButton("📤 分享位置", this);
    m_shareButton->setStyleSheet(R"(
        QPushButton {
            padding: 14px 32px;
            border-radius: 12px;
            border: 1px solid rgba(255,255,255,0.2);
            background-color: transparent;
            color: white;
            font-size: 16px;
        }
        QPushButton:hover {
            background-color: rgba(255,255,255,0.1);
        }
        QPushButton:pressed {
            background-color: rgba(255,255,255,0.2);
        }
    )");
    
    buttonLayout->addWidget(m_navigateButton);
    buttonLayout->addWidget(m_shareButton);
    
    mainLayout->addWidget(m_titleLabel);
    mainLayout->addWidget(m_mapPlaceholder);
    mainLayout->addWidget(m_poiInfoLabel);
    mainLayout->addStretch();
    mainLayout->addWidget(buttonWidget);
    
    connect(m_navigateButton, &QPushButton::clicked, this, &MapPage::onNavigate);
    connect(m_shareButton, &QPushButton::clicked, this, &MapPage::onShare);
}

void MapPage::setPoi(const domain::Poi& poi) {
    m_poi = poi;
    
    QString info = QString("%1\n📍 %2\n📏 %3m").arg(
        QString::fromStdString(poi.name()),
        QString::fromStdString(poi.address()),
        QString::number(static_cast<int>(poi.distance()))
    );
    m_poiInfoLabel->setText(info);
    
    m_mapPlaceholder->setText(QString("📍 %1\n\n纬度: %2\n经度: %3").arg(
        QString::fromStdString(poi.name()),
        QString::number(poi.lat()),
        QString::number(poi.lng())
    ));
}

void MapPage::onNavigate() {
    QMessageBox::information(this, "导航", QString("正在为您导航到：\n%1").arg(QString::fromStdString(m_poi.name())));
}

void MapPage::onShare() {
    QString shareText = QString("%1 - %2\n📍 %3").arg(
        QString::fromStdString(m_poi.name()),
        QString::fromStdString(m_poi.category()),
        QString::fromStdString(m_poi.address())
    );
    QMessageBox::information(this, "分享", QString("已复制到剪贴板：\n%1").arg(shareText));
}

}
}