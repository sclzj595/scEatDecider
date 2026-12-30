#ifndef RESULTCARD_H
#define RESULTCARD_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include "../../domain/models/Poi.h"

namespace eatdecider {
namespace presentation {

class ResultCard : public QWidget {
    Q_OBJECT
public:
    explicit ResultCard(QWidget* parent = nullptr);
    ~ResultCard() override = default;
    
    void setPoi(const domain::Poi& poi);
    void showSpinning(bool spinning);

signals:
    void navigateClicked();
    void redrawClicked();
    void finishClicked();

private:
    QLabel* m_nameLabel = nullptr;
    QLabel* m_infoLabel = nullptr;
    QLabel* m_spinningLabel = nullptr;
    QPushButton* m_redrawButton = nullptr;
    QPushButton* m_navigateButton = nullptr;
    domain::Poi m_currentPoi;
};

}
}

#endif