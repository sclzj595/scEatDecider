#ifndef HOMEPAGE_H
#define HOMEPAGE_H

#include <QWidget>
#include <QPushButton>
#include "../../application/viewmodels/LotteryViewModel.h"
#include "../../application/viewmodels/FilterViewModel.h"
#include "../widgets/FilterPanel.h"
#include "../widgets/ResultCard.h"

namespace eatdecider {
namespace presentation {

class HomePage : public QWidget {
    Q_OBJECT
public:
    explicit HomePage(QWidget* parent = nullptr);
    ~HomePage() override = default;
    
    void setLotteryViewModel(application::LotteryViewModel* viewModel);
    void setFilterViewModel(application::FilterViewModel* viewModel);

signals:
    void startLottery();
    void openHistory();
    void openSettings();

private slots:
    void onStartLottery();
    void onRedraw();
    void onNavigate();
    void onCurrentPoiChanged();
    void onIsSpinningChanged();

private:
    QPushButton* m_startButton = nullptr;
    FilterPanel* m_filterPanel = nullptr;
    ResultCard* m_resultCard = nullptr;
    application::LotteryViewModel* m_lotteryViewModel = nullptr;
    application::FilterViewModel* m_filterViewModel = nullptr;
};

}
}

#endif