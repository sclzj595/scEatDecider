package com.eatdecider.domain.model;

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.util.Random;

public class DecisionPool {
    private String id;
    private Location location;
    private Filter filter;
    private List<Poi> candidates;
    private List<String> removedIds;
    private Random random;

    public DecisionPool() {
        this.candidates = new ArrayList<>();
        this.removedIds = new ArrayList<>();
        this.random = new Random();
    }

    public DecisionPool(String id, Location location, Filter filter, List<Poi> candidates) {
        this.id = id;
        this.location = location;
        this.filter = filter;
        this.candidates = candidates != null ? new ArrayList<>(candidates) : new ArrayList<>();
        this.removedIds = new ArrayList<>();
        this.random = new Random();
    }

    public Poi draw() {
        if (isEmpty()) {
            throw new IllegalStateException("Decision pool is empty");
        }
        int index = random.nextInt(candidates.size());
        Poi result = candidates.get(index);
        candidates.remove(index);
        removedIds.add(result.getId());
        return result;
    }

    public boolean isEmpty() {
        return candidates.isEmpty();
    }

    public int getRemainingCount() {
        return candidates.size();
    }

    public int getTotalCount() {
        return candidates.size() + removedIds.size();
    }

    public String getId() {
        return id;
    }

    public void setId(String id) {
        this.id = id;
    }

    public Location getLocation() {
        return location;
    }

    public void setLocation(Location location) {
        this.location = location;
    }

    public Filter getFilter() {
        return filter;
    }

    public void setFilter(Filter filter) {
        this.filter = filter;
    }

    public List<Poi> getCandidates() {
        return Collections.unmodifiableList(candidates);
    }

    public void setCandidates(List<Poi> candidates) {
        this.candidates = candidates != null ? new ArrayList<>(candidates) : new ArrayList<>();
    }

    public List<String> getRemovedIds() {
        return Collections.unmodifiableList(removedIds);
    }

    public void clear() {
        candidates.clear();
        removedIds.clear();
    }
}