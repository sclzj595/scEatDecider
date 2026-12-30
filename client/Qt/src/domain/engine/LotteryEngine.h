#ifndef LOTTERYENGINE_H
#define LOTTERYENGINE_H

#include <QList>
#include <random>
#include "../models/Poi.h"

namespace eatdecider {
namespace domain {

class LotteryEngine {
public:
    LotteryEngine();

    Poi draw(const QList<Poi>& candidates);
    void shuffle(QList<Poi>& list);

private:
    std::mt19937 m_randomEngine;
};

}
}

#endif