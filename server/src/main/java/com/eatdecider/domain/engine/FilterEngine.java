package com.eatdecider.domain.engine;

import com.eatdecider.domain.model.Filter;
import com.eatdecider.domain.model.Poi;

import java.util.ArrayList;
import java.util.List;
import java.util.stream.Collectors;

public class FilterEngine {

    public List<Poi> filter(List<Poi> pois, Filter filter) {
        if (pois == null || pois.isEmpty()) {
            return new ArrayList<>();
        }
        if (filter == null || !hasActiveFilters(filter)) {
            return new ArrayList<>(pois);
        }

        return pois.stream()
                .filter(poi -> matchesDistance(poi, filter))
                .filter(poi -> matchesPrice(poi, filter))
                .filter(poi -> matchesCategory(poi, filter))
                .collect(Collectors.toList());
    }

    private boolean hasActiveFilters(Filter filter) {
        return filter.hasDistanceFilter() || filter.hasPriceFilter() || filter.hasCategoryFilter();
    }

    private boolean matchesDistance(Poi poi, Filter filter) {
        if (!filter.hasDistanceFilter()) {
            return true;
        }
        return poi.getDistance() <= filter.getMaxDistance();
    }

    private boolean matchesPrice(Poi poi, Filter filter) {
        if (!filter.hasPriceFilter()) {
            return true;
        }
        return poi.getPrice() <= filter.getMaxPrice();
    }

    private boolean matchesCategory(Poi poi, Filter filter) {
        if (!filter.hasCategoryFilter()) {
            return true;
        }
        String category = poi.getCategory();
        return category != null && category.equals(filter.getCategory());
    }
}