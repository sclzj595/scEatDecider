#ifndef HOME_PAGE_H
#define HOME_PAGE_H

#include <QWidget>
#include <QPushButton>
#include "../widgets/FilterPanel.h"
#include "../widgets/ResultCard.h"
#include "../../application/viewmodels/LotteryViewModel.h"
#include "../../application/viewmodels/FilterViewModel.h"

namespace eatdecider {
namespace presentation {

class HomePage : public QWidget {
    Q_OBJECT
public:
    explicit HomePage(QWidget* parent = nullptr);
    
    void setLotteryViewModel(application::LotteryViewModel* viewModel);
    void setFilterViewModel(application::FilterViewModel* viewModel);

private slots:
    void onStartLottery();
    void onRedraw();
    void onNavigate();
    void onCurrentPoiChanged();
    void onIsSpinningChanged();

private:
    application::LotteryViewModel* m_lotteryViewModel = nullptr;
    application::FilterViewModel* m_filterViewModel = nullptr;
    
    FilterPanel* m_filterPanel = nullptr;
    ResultCard* m_resultCard = nullptr;
    QPushButton* m_startButton = nullptr;
};

}
}

#endif