#ifndef HISTORYPAGE_H
#define HISTORYPAGE_H

#include <QWidget>
#include <QListWidget>
#include "../../application/viewmodels/HistoryViewModel.h"

namespace eatdecider {
namespace presentation {

class HistoryPage : public QWidget {
    Q_OBJECT
public:
    explicit HistoryPage(QWidget* parent = nullptr);
    ~HistoryPage() override = default;
    
    void setHistoryViewModel(application::HistoryViewModel* viewModel);

signals:
    void goBack();
    void submitFeedback(const QString& historyId, int feedbackType);
    void navigate(const QString& address);

private slots:
    void onLoadHistory();
    void onHistoryListChanged();
    void onItemDoubleClicked(QListWidgetItem* item);

private:
    QListWidget* m_historyList = nullptr;
    application::HistoryViewModel* m_viewModel = nullptr;
};

}
}

#endif