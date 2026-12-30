#ifndef FILTERENGINE_H
#define FILTERENGINE_H

#include <QList>
#include "Poi.h"
#include "Filter.h"

class FilterEngine
{
public:
    FilterEngine() = default;

    QList<Poi> filter(const QList<Poi>& pois, const Filter& filter);

private:
    bool matchDistance(const Poi& poi, int maxDistance);
    bool matchBudget(const Poi& poi, int maxBudget);
    bool matchCategory(const Poi& poi, const QString& category);
};

#endif // FILTERENGINE_H