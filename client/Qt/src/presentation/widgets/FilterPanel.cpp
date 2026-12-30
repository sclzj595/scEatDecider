#include "FilterPanel.h"
#include <QHBoxLayout>
#include <QLabel>

namespace eatdecider {
namespace presentation {

FilterPanel::FilterPanel(QWidget* parent) : QWidget(parent) {
    QHBoxLayout* layout = new QHBoxLayout(this);
    layout->setSpacing(16);
    layout->setContentsMargins(16, 16, 16, 16);
    
    QLabel* distanceLabel = new QLabel("距离:", this);
    distanceLabel->setStyleSheet("color: rgba(255,255,255,0.7); font-size: 14px;");
    
    m_distanceCombo = new QComboBox(this);
    m_distanceCombo->addItems({"500米", "1公里", "2公里", "5公里", "不限"});
    m_distanceCombo->setStyleSheet(R"(
        QComboBox {
            padding: 6px 12px;
            border-radius: 6px;
            border: 1px solid rgba(255,255,255,0.1);
            background-color: #1A1F2E;
            color: white;
            font-size: 14px;
        }
        QComboBox::drop-down {
            border: none;
        }
        QComboBox QAbstractItemView {
            background-color: #1A1F2E;
            color: white;
            border: none;
        }
    )");
    
    QLabel* budgetLabel = new QLabel("预算:", this);
    budgetLabel->setStyleSheet("color: rgba(255,255,255,0.7); font-size: 14px;");
    
    m_budgetCombo = new QComboBox(this);
    m_budgetCombo->addItems({"低", "中", "高", "不限"});
    m_budgetCombo->setStyleSheet(m_distanceCombo->styleSheet());
    
    QLabel* categoryLabel = new QLabel("菜系:", this);
    categoryLabel->setStyleSheet("color: rgba(255,255,255,0.7); font-size: 14px;");
    
    m_categoryCombo = new QComboBox(this);
    m_categoryCombo->addItems({"全部", "川菜", "粤菜", "湘菜", "鲁菜", "江浙菜", "东北菜", "火锅", "烧烤", "日料", "西餐"});
    m_categoryCombo->setStyleSheet(m_distanceCombo->styleSheet());
    
    layout->addWidget(distanceLabel);
    layout->addWidget(m_distanceCombo);
    layout->addWidget(budgetLabel);
    layout->addWidget(m_budgetCombo);
    layout->addWidget(categoryLabel);
    layout->addWidget(m_categoryCombo);
    layout->addStretch();
    
    connect(m_distanceCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), 
            this, &FilterPanel::onDistanceChanged);
    connect(m_budgetCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), 
            this, &FilterPanel::onBudgetChanged);
    connect(m_categoryCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), 
            this, &FilterPanel::onCategoryChanged);
}

void FilterPanel::setFilterViewModel(application::FilterViewModel* viewModel) {
    m_viewModel = viewModel;
}

QVariantMap FilterPanel::getFilterData() const {
    QVariantMap data;
    
    int distanceIndex = m_distanceCombo->currentIndex();
    double maxDistance = 0;
    switch (distanceIndex) {
        case 0: maxDistance = 500; break;
        case 1: maxDistance = 1000; break;
        case 2: maxDistance = 2000; break;
        case 3: maxDistance = 5000; break;
        case 4: maxDistance = 0; break;
    }
    data["maxDistance"] = maxDistance;
    
    int budgetIndex = m_budgetCombo->currentIndex();
    double maxBudget = 0;
    switch (budgetIndex) {
        case 0: maxBudget = 50; break;
        case 1: maxBudget = 100; break;
        case 2: maxBudget = 200; break;
        case 3: maxBudget = 0; break;
    }
    data["maxBudget"] = maxBudget;
    
    QString category = m_categoryCombo->currentText();
    data["category"] = category;
    return data;
}

void FilterPanel::onDistanceChanged(int index) {
    if (m_viewModel) {
        m_viewModel->setDistance(index);
    }
}

void FilterPanel::onBudgetChanged(int index) {
    if (m_viewModel) {
        m_viewModel->setBudget(index);
    }
}

void FilterPanel::onCategoryChanged(int index) {
    if (m_viewModel) {
        QString category = m_categoryCombo->currentText();
        m_viewModel->setCategory((category == "全部") ? "" : category);
    }
}

}
}