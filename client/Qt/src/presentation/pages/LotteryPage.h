#ifndef LOTTERY_PAGE_H
#define LOTTERY_PAGE_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include "../../domain/models/Poi.h"
#include "../../application/viewmodels/LotteryViewModel.h"
#include "../widgets/ResultCard.h"

namespace eatdecider {
namespace presentation {

class LotteryPage : public QWidget {
    Q_OBJECT
public:
    explicit LotteryPage(QWidget* parent = nullptr);
    
    void setLotteryViewModel(application::LotteryViewModel* viewModel);

private slots:
    void onCurrentPoiChanged();
    void onIsSpinningChanged();
    void onRemainingCountChanged();
    void onPoolTotalChanged();
    void onRedraw();
    void onNavigate();
    void onFinish();

private:
    void updateUI();
    
    application::LotteryViewModel* m_lotteryViewModel = nullptr;
    
    QLabel* m_titleLabel = nullptr;
    QLabel* m_statusLabel = nullptr;
    ResultCard* m_resultCard = nullptr;
    QPushButton* m_finishButton = nullptr;
};

}
}

#endif