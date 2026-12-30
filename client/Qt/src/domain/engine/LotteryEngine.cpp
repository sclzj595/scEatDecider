#include "LotteryEngine.h"
#include <random>

namespace eatdecider {
namespace domain {

LotteryEngine::LotteryEngine() {
    std::random_device rd;
    m_randomEngine.seed(rd());
}

Poi LotteryEngine::draw(const QList<Poi>& candidates) {
    if (candidates.isEmpty()) {
        return Poi();
    }

    std::uniform_int_distribution<int> dist(0, candidates.size() - 1);
    return candidates.at(dist(m_randomEngine));
}

void LotteryEngine::shuffle(QList<Poi>& list) {
    std::shuffle(list.begin(), list.end(), m_randomEngine);
}

}
}