#ifndef FILTER_VIEW_MODEL_H
#define FILTER_VIEW_MODEL_H

#include <QObject>
#include <QString>
#include "../../domain/models/Filter.h"

namespace eatdecider {
namespace application {

class FilterViewModel : public QObject {
    Q_OBJECT
    Q_PROPERTY(int distance READ distance WRITE setDistance NOTIFY distanceChanged)
    Q_PROPERTY(int budget READ budget WRITE setBudget NOTIFY budgetChanged)
    Q_PROPERTY(QString category READ category WRITE setCategory NOTIFY categoryChanged)
    
public:
    explicit FilterViewModel(QObject* parent = nullptr);
    
    int distance() const;
    int budget() const;
    QString category() const;
    
    void setDistance(int distance);
    void setBudget(int budget);
    void setCategory(const QString& category);
    
    domain::Filter toFilter() const;
    void reset();

signals:
    void distanceChanged();
    void budgetChanged();
    void categoryChanged();

private:
    domain::Filter m_filter;
};

}
}

#endif