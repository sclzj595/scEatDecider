package com.eatdecider.domain.model;

import java.util.ArrayList;
import java.util.List;

public class Poi {
    private String id;
    private String name;
    private String address;
    private double distance;
    private int price;
    private double rating;
    private String category;
    private List<String> tags;
    private Location location;

    public Poi() {
        this.tags = new ArrayList<>();
    }

    public Poi(String id, String name, String address, double distance, int price,
               double rating, String category, List<String> tags, Location location) {
        this.id = id;
        this.name = name;
        this.address = address;
        this.distance = distance;
        this.price = price;
        this.rating = rating;
        this.category = category;
        this.tags = tags != null ? tags : new ArrayList<>();
        this.location = location;
    }

    public String getId() {
        return id;
    }

    public void setId(String id) {
        this.id = id;
    }

    public String getName() {
        return name;
    }

    public void setName(String name) {
        this.name = name;
    }

    public String getAddress() {
        return address;
    }

    public void setAddress(String address) {
        this.address = address;
    }

    public double getDistance() {
        return distance;
    }

    public void setDistance(double distance) {
        this.distance = distance;
    }

    public int getPrice() {
        return price;
    }

    public void setPrice(int price) {
        this.price = price;
    }

    public double getRating() {
        return rating;
    }

    public void setRating(double rating) {
        this.rating = rating;
    }

    public String getCategory() {
        return category;
    }

    public void setCategory(String category) {
        this.category = category;
    }

    public List<String> getTags() {
        return tags;
    }

    public void setTags(List<String> tags) {
        this.tags = tags != null ? tags : new ArrayList<>();
    }

    public Location getLocation() {
        return location;
    }

    public void setLocation(Location location) {
        this.location = location;
    }

    @Override
    public boolean equals(Object o) {
        if (this == o) return true;
        if (o == null || getClass() != o.getClass()) return false;
        Poi poi = (Poi) o;
        return id != null ? id.equals(poi.id) : poi.id == null;
    }

    @Override
    public int hashCode() {
        return id != null ? id.hashCode() : 0;
    }
}