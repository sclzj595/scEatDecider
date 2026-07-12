#ifndef HISTORY_PAGE_H
#define HISTORY_PAGE_H

#include <QWidget>
#include <QListWidget>
#include "../../application/viewmodels/HistoryViewModel.h"

namespace eatdecider {
namespace presentation {

class HistoryPage : public QWidget {
    Q_OBJECT
public:
    explicit HistoryPage(QWidget* parent = nullptr);
    
    void setHistoryViewModel(application::HistoryViewModel* viewModel);

private slots:
    void onLoadHistory();
    void onHistoryListChanged();
    void onItemDoubleClicked(QListWidgetItem* item);

private:
    application::HistoryViewModel* m_viewModel = nullptr;
    QListWidget* m_historyList = nullptr;
};

}
}

#endif