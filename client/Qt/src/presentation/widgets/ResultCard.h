#ifndef RESULT_CARD_H
#define RESULT_CARD_H

#include <QWidget>
#include <QString>
#include "../../domain/models/Poi.h"

namespace eatdecider {
namespace presentation {

class ResultCard : public QWidget {
    Q_OBJECT
public:
    explicit ResultCard(QWidget* parent = nullptr);
    
    void setPoi(const domain::Poi& poi);
    void showSpinning(bool show);

signals:
    void redrawClicked();
    void navigateClicked();

private:
    void updateUI();
    
    domain::Poi m_poi;
    bool m_isSpinning = false;
};

}
}

#endif