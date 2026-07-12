#include "HistoryPage.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QListWidgetItem>
#include <QMessageBox>
#include <chrono>
#include <ctime>
#include <sstream>
#include <iomanip>
#include "../../domain/models/HistoryRecord.h"

namespace eatdecider {
namespace presentation {

std::string formatTimePoint(const std::chrono::system_clock::time_point& tp) {
    auto timeT = std::chrono::system_clock::to_time_t(tp);
    std::tm tm = *std::localtime(&timeT);
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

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
        QString text = QString("%1 - %2\n🍽️ %3  📏 %4m  ⭐ %5  💰 ¥%6/人\n%7")
            .arg(QString::fromStdString(record.poiName()))
            .arg(QString::fromStdString(record.poiCategory()))
            .arg(QString::fromStdString(record.poiCategory()))
            .arg(static_cast<int>(record.poiDistance()))
            .arg(record.poiRating())
            .arg(static_cast<int>(record.poiAvgPrice()))
            .arg(QString::fromStdString(formatTimePoint(record.decisionTime())));
        
        QListWidgetItem* listItem = new QListWidgetItem(text);
        listItem->setData(Qt::UserRole, QString::fromStdString(record.id()));
        m_historyList->addItem(listItem);
    }
}

void HistoryPage::onItemDoubleClicked(QListWidgetItem* item) {
    QString recordId = item->data(Qt::UserRole).toString();
    QMessageBox::information(this, "历史记录", "记录ID: " + recordId);
}

}
}