package com.eatdecider.domain.engine;

import com.eatdecider.domain.model.Filter;
import com.eatdecider.domain.model.Poi;
import org.springframework.stereotype.Component;

import java.util.ArrayList;
import java.util.List;
import java.util.stream.Collectors;

@Component
public class FilterEngine {

    public List<Poi> filter(List<Poi> pois, Filter filter) {
        if (pois == null || pois.isEmpty()) {
            return new ArrayList<>();
        }
        if (filter == null) {
            return new ArrayList<>(pois);
        }

        return pois.stream()
                .filter(poi -> filterByDistance(poi, filter))
                .filter(poi -> filterByPrice(poi, filter))
                .filter(poi -> filterByCategory(poi, filter))
                .filter(poi -> filterByOpenNow(poi, filter))
                .collect(Collectors.toList());
    }

    private boolean filterByDistance(Poi poi, Filter filter) {
        if (filter.getMaxDistance() <= 0) {
            return true;
        }
        return poi.getDistance() <= filter.getMaxDistance();
    }

    private boolean filterByPrice(Poi poi, Filter filter) {
        if (filter.getMaxPrice() <= 0) {
            return true;
        }
        return poi.getPrice() <= filter.getMaxPrice();
    }

    private boolean filterByCategory(Poi poi, Filter filter) {
        String category = filter.getCategory();
        if (category == null || category.isEmpty() || "全部".equals(category)) {
            return true;
        }
        return category.equalsIgnoreCase(poi.getCategory());
    }

    private boolean filterByOpenNow(Poi poi, Filter filter) {
        if (!filter.isOnlyOpenNow()) {
            return true;
        }
        return poi.isOpenNow();
    }
}