#ifndef LOTTERY_VIEW_MODEL_H
#define LOTTERY_VIEW_MODEL_H

#include <QString>
#include <QVariant>
#include <string>
#include "../../domain/models/Poi.h"
#include "../../domain/models/Location.h"
#include "../../domain/models/Filter.h"
#include "../../domain/models/DecisionPool.h"
#include "../services/DecisionService.h"
#include "soul/base/base_view_model.h"

namespace eatdecider {
namespace application {

class LotteryViewModel : public sc::BaseViewModel {
    Q_OBJECT
    Q_PROPERTY(QVariant currentPoi READ currentPoi NOTIFY currentPoiChanged)
    Q_PROPERTY(bool isSpinning READ isSpinning NOTIFY isSpinningChanged)
    Q_PROPERTY(int remainingCount READ remainingCount NOTIFY remainingCountChanged)
    Q_PROPERTY(int poolTotal READ poolTotal NOTIFY poolTotalChanged)
    Q_PROPERTY(QString sessionId READ sessionId NOTIFY sessionIdChanged)
    
public:
    explicit LotteryViewModel(QObject* parent = nullptr);
    explicit LotteryViewModel(DecisionService* service, QObject* parent = nullptr);
    
    void setDecisionService(DecisionService* service);
    
    QVariant currentPoi() const;
    bool isSpinning() const;
    int remainingCount() const;
    int poolTotal() const;
    QString sessionId() const;
    
    domain::Poi getCurrentPoi() const;
    
    Q_INVOKABLE void startLottery(const QVariant& location, const QVariant& filter);
    Q_INVOKABLE void draw();
    Q_INVOKABLE void redraw();
    Q_INVOKABLE void finish();

signals:
    void currentPoiChanged();
    void isSpinningChanged();
    void remainingCountChanged();
    void poolTotalChanged();
    void sessionIdChanged();
    void lotteryFinished();

private:
    DecisionService* m_decisionService = nullptr;
    domain::Poi m_currentPoi;
    bool m_isSpinning = false;
    int m_remainingCount = 0;
    int m_poolTotal = 0;
    std::string m_sessionId;
};

}
}

#endif