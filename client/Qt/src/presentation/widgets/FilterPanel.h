#ifndef FILTERPANEL_H
#define FILTERPANEL_H

#include <QWidget>
#include <QComboBox>
#include <QVariantMap>
#include "../../application/viewmodels/FilterViewModel.h"

namespace eatdecider {
namespace presentation {

class FilterPanel : public QWidget {
    Q_OBJECT
public:
    explicit FilterPanel(QWidget* parent = nullptr);
    ~FilterPanel() override = default;
    
    void setFilterViewModel(application::FilterViewModel* viewModel);
    QVariantMap getFilterData() const;

signals:
    void filterChanged();

private slots:
    void onDistanceChanged(int index);
    void onBudgetChanged(int index);
    void onCategoryChanged(int index);

private:
    QComboBox* m_distanceCombo = nullptr;
    QComboBox* m_budgetCombo = nullptr;
    QComboBox* m_categoryCombo = nullptr;
    application::FilterViewModel* m_viewModel = nullptr;
};

}
}

#endif