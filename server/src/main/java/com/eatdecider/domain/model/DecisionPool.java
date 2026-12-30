package com.eatdecider.domain.model;

import lombok.Builder;
import lombok.Data;

import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

@Data
@Builder
public class DecisionPool {
    private String id;
    private Location location;
    private Filter filter;
    @Builder.Default
    private List<Poi> candidates = new ArrayList<>();
    @Builder.Default
    private Map<String, Poi> drawnPois = new HashMap<>();

    public Poi draw() {
        if (isEmpty()) {
            return null;
        }
        int randomIndex = (int) (Math.random() * candidates.size());
        Poi selected = candidates.remove(randomIndex);
        drawnPois.put(selected.getId(), selected);
        return selected;
    }

    public boolean isEmpty() {
        return candidates.isEmpty();
    }

    public int getRemainingCount() {
        return candidates.size();
    }

    public int getTotalCount() {
        return candidates.size() + drawnPois.size();
    }

    public Poi getDrawnPoi(String poiId) {
        return drawnPois.get(poiId);
    }

    public void addCandidate(Poi poi) {
        if (poi != null && !drawnPois.containsKey(poi.getId())) {
            candidates.add(poi);
        }
    }

    public void addCandidates(List<Poi> pois) {
        if (pois != null) {
            pois.forEach(this::addCandidate);
        }
    }

    public List<Poi> getRemainingCandidates() {
        return new ArrayList<>(candidates);
    }
}