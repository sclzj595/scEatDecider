package com.eatdecider.domain.model;

import java.util.HashMap;
import java.util.Map;

public class Preference {
    private String userId;
    private int defaultDistance;
    private int defaultBudget;
    private String defaultCategory;
    private Map<String, Double> weightMap;
    private String theme;
    private boolean enableNotification;

    public Preference() {
        this.weightMap = new HashMap<>();
        this.theme = "dark";
        this.enableNotification = true;
    }

    public Preference(String userId) {
        this.userId = userId;
        this.weightMap = new HashMap<>();
        this.theme = "dark";
        this.enableNotification = true;
    }

    public static Preference createDefault(String userId) {
        Preference pref = new Preference(userId);
        pref.setDefaultDistance(500);
        pref.setDefaultBudget(100);
        pref.setDefaultCategory("全部");
        return pref;
    }

    public void adjustWeight(String category, double delta) {
        weightMap.merge(category, delta, Double::sum);
    }

    public double getWeight(String category) {
        return weightMap.getOrDefault(category, 1.0);
    }

    public String getUserId() {
        return userId;
    }

    public void setUserId(String userId) {
        this.userId = userId;
    }

    public int getDefaultDistance() {
        return defaultDistance;
    }

    public void setDefaultDistance(int defaultDistance) {
        this.defaultDistance = defaultDistance;
    }

    public int getDefaultBudget() {
        return defaultBudget;
    }

    public void setDefaultBudget(int defaultBudget) {
        this.defaultBudget = defaultBudget;
    }

    public String getDefaultCategory() {
        return defaultCategory;
    }

    public void setDefaultCategory(String defaultCategory) {
        this.defaultCategory = defaultCategory;
    }

    public Map<String, Double> getWeightMap() {
        return weightMap;
    }

    public void setWeightMap(Map<String, Double> weightMap) {
        this.weightMap = weightMap != null ? weightMap : new HashMap<>();
    }

    public String getTheme() {
        return theme;
    }

    public void setTheme(String theme) {
        this.theme = theme;
    }

    public boolean isEnableNotification() {
        return enableNotification;
    }

    public void setEnableNotification(boolean enableNotification) {
        this.enableNotification = enableNotification;
    }
}