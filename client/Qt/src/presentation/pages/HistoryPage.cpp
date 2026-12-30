#include "HistoryPage.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QListWidgetItem>
#include <QMessageBox>
#include "../../domain/models/HistoryRecord.h"

namespace eatdecider {
namespace presentation {

HistoryPage::HistoryPage(QWidget* parent) : QWidget(parent) {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(16);
    mainLayout->setContentsMargins(16, 16, 16, 16);
    
    QLabel* titleLabel = new QLabel("📋 历史记录", this);
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold; color: white;");
    mainLayout->addWidget(titleLabel);
    
    m_historyList = new QListWidget(this);
    m_historyList->setStyleSheet(R"(
        QListWidget {
            background-color: #1A1F2E;
            border-radius: 8px;
            border: 1px solid rgba(255,255,255,0.08);
            color: white;
        }
        QListWidget::item {
            padding: 12px;
            border-bottom: 1px solid rgba(255,255,255,0.08);
        }
        QListWidget::item:hover {
            background-color: #252B3C;
        }
        QListWidget::item:selected {
            background-color: #FF6B35;
        }
    )");
    
    mainLayout->addWidget(m_historyList);
    
    connect(m_historyList, &QListWidget::itemDoubleClicked, this, &HistoryPage::onItemDoubleClicked);
    
    onLoadHistory();
}

void HistoryPage::setHistoryViewModel(application::HistoryViewModel* viewModel) {
    m_viewModel = viewModel;
    
    connect(m_viewModel, &application::HistoryViewModel::historyListChanged, 
            this, &HistoryPage::onHistoryListChanged);
}

void HistoryPage::onLoadHistory() {
    if (!m_viewModel) return;
    m_viewModel->loadHistory();
}

void HistoryPage::onHistoryListChanged() {
    if (!m_viewModel) return;
    
    m_historyList->clear();
    
    auto historyRecords = m_viewModel->getHistoryRecords();
    for (const auto& record : historyRecords) {
        QString text = QString("%1\n🍽️ %2  📏 %3m  ⭐ %4  💰 ¥%5/人\n%6")
            .arg(record.poiName())
            .arg(record.category())
            .arg(record.distance())
            .arg(record.rating())
            .arg(static_cast<int>(record.pricePerPerson()))
            .arg(record.chooseTime().toString("yyyy-MM-dd HH:mm:ss"));
        
        QListWidgetItem* listItem = new QListWidgetItem(text);
        listItem->setData(Qt::UserRole, record.id());
        m_historyList->addItem(listItem);
    }
}

void HistoryPage::onItemDoubleClicked(QListWidgetItem* item) {
    QString recordId = item->data(Qt::UserRole).toString();
    QMessageBox::information(this, "历史记录", "记录ID: " + recordId);
}

}
}