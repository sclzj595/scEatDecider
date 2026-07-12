package com.eatdecider.domain.model;

import java.time.LocalDateTime;

public class HistoryRecord {
    private Long id;
    private String sessionId;
    private String poiId;
    private String poiName;
    private String poiCategory;
    private LocalDateTime chooseTime;
    private Feedback feedback;
    private double distance;
    private int price;
    private double rating;

    public HistoryRecord() {}

    public HistoryRecord(String sessionId, String poiId, String poiName, String poiCategory,
                         LocalDateTime chooseTime, Feedback feedback,
                         double distance, int price, double rating) {
        this.sessionId = sessionId;
        this.poiId = poiId;
        this.poiName = poiName;
        this.poiCategory = poiCategory;
        this.chooseTime = chooseTime;
        this.feedback = feedback;
        this.distance = distance;
        this.price = price;
        this.rating = rating;
    }

    public Long getId() {
        return id;
    }

    public void setId(Long id) {
        this.id = id;
    }

    public String getSessionId() {
        return sessionId;
    }

    public void setSessionId(String sessionId) {
        this.sessionId = sessionId;
    }

    public String getPoiId() {
        return poiId;
    }

    public void setPoiId(String poiId) {
        this.poiId = poiId;
    }

    public String getPoiName() {
        return poiName;
    }

    public void setPoiName(String poiName) {
        this.poiName = poiName;
    }

    public String getPoiCategory() {
        return poiCategory;
    }

    public void setPoiCategory(String poiCategory) {
        this.poiCategory = poiCategory;
    }

    public LocalDateTime getChooseTime() {
        return chooseTime;
    }

    public void setChooseTime(LocalDateTime chooseTime) {
        this.chooseTime = chooseTime;
    }

    public Feedback getFeedback() {
        return feedback;
    }

    public void setFeedback(Feedback feedback) {
        this.feedback = feedback;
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
}