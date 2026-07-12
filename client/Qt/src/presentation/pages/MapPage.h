#ifndef MAP_PAGE_H
#define MAP_PAGE_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include "../../domain/models/Poi.h"

namespace eatdecider {
namespace presentation {

class MapPage : public QWidget {
    Q_OBJECT
public:
    explicit MapPage(QWidget* parent = nullptr);
    
    void setPoi(const domain::Poi& poi);

private slots:
    void onNavigate();
    void onShare();

private:
    domain::Poi m_poi;
    
    QLabel* m_titleLabel = nullptr;
    QLabel* m_poiInfoLabel = nullptr;
    QLabel* m_mapPlaceholder = nullptr;
    
    QPushButton* m_navigateButton = nullptr;
    QPushButton* m_shareButton = nullptr;
};

}
}

#endif