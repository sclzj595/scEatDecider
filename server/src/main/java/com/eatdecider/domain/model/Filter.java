package com.eatdecider.domain.model;

public class Filter {
    private int maxDistance;
    private int maxPrice;
    private String category;
    private boolean onlyOpenNow;

    public Filter() {}

    public Filter(int maxDistance, int maxPrice, String category, boolean onlyOpenNow) {
        this.maxDistance = maxDistance;
        this.maxPrice = maxPrice;
        this.category = category;
        this.onlyOpenNow = onlyOpenNow;
    }

    public static Filter empty() {
        return new Filter(0, 0, null, false);
    }

    public int getMaxDistance() {
        return maxDistance;
    }

    public void setMaxDistance(int maxDistance) {
        this.maxDistance = maxDistance;
    }

    public int getMaxPrice() {
        return maxPrice;
    }

    public void setMaxPrice(int maxPrice) {
        this.maxPrice = maxPrice;
    }

    public String getCategory() {
        return category;
    }

    public void setCategory(String category) {
        this.category = category;
    }

    public boolean isOnlyOpenNow() {
        return onlyOpenNow;
    }

    public void setOnlyOpenNow(boolean onlyOpenNow) {
        this.onlyOpenNow = onlyOpenNow;
    }

    public boolean hasDistanceFilter() {
        return maxDistance > 0;
    }

    public boolean hasPriceFilter() {
        return maxPrice > 0;
    }

    public boolean hasCategoryFilter() {
        return category != null && !category.isEmpty() && !"全部".equals(category);
    }
}