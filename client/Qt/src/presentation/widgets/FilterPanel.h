#ifndef FILTER_PANEL_H
#define FILTER_PANEL_H

#include <QWidget>
#include <QComboBox>
#include <QSlider>
#include "../../application/viewmodels/FilterViewModel.h"

namespace eatdecider {
namespace presentation {

class FilterPanel : public QWidget {
    Q_OBJECT
public:
    explicit FilterPanel(QWidget* parent = nullptr);
    
    void setFilterViewModel(application::FilterViewModel* viewModel);
    
    QVariantMap getFilterData() const;

private slots:
    void onDistanceChanged(int index);
    void onBudgetChanged(int index);
    void onCategoryChanged(int index);

private:
    application::FilterViewModel* m_viewModel = nullptr;
    QComboBox* m_distanceCombo = nullptr;
    QComboBox* m_budgetCombo = nullptr;
    QComboBox* m_categoryCombo = nullptr;
};

}
}

#endif