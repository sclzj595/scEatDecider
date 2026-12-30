#include "FilterEngine.h"

QList<Poi> FilterEngine::filter(const QList<Poi>& pois, const Filter& filter)
{
    QList<Poi> result;
    for (const Poi& poi : pois) {
        if (matchDistance(poi, filter.maxDistance()) &&
            matchBudget(poi, filter.maxBudget()) &&
            matchCategory(poi, filter.category())) {
            result.append(poi);
        }
    }
    return result;
}

bool FilterEngine::matchDistance(const Poi& poi, int maxDistance)
{
    return maxDistance < 0 || poi.distance() <= maxDistance;
}

bool FilterEngine::matchBudget(const Poi& poi, int maxBudget)
{
    return maxBudget < 0 || poi.pricePerPerson() <= maxBudget;
}

bool FilterEngine::matchCategory(const Poi& poi, const QString& category)
{
    return category.isEmpty() || category == "全部" || poi.category() == category;
}