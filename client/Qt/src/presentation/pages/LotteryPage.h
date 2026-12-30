#ifndef LOTTERYPAGE_H
#define LOTTERYPAGE_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include "../../application/viewmodels/LotteryViewModel.h"
#include "../widgets/ResultCard.h"

namespace eatdecider {
namespace presentation {

class LotteryPage : public QWidget {
    Q_OBJECT
public:
    explicit LotteryPage(QWidget* parent = nullptr);
    ~LotteryPage() override = default;
    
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
    
    QLabel* m_titleLabel = nullptr;
    QLabel* m_statusLabel = nullptr;
    QPushButton* m_finishButton = nullptr;
    ResultCard* m_resultCard = nullptr;
    application::LotteryViewModel* m_lotteryViewModel = nullptr;
};

}
}

#endif