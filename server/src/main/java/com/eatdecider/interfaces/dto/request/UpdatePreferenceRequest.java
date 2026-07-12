package com.eatdecider.interfaces.dto.request;

import java.util.Map;

public class UpdatePreferenceRequest {
    private String userId;
    private Integer defaultDistance;
    private Integer defaultBudget;
    private String defaultCategory;
    private Map<String, Double> weightMap;
    private String theme;
    private Boolean enableNotification;

    public String getUserId() {
        return userId;
    }

    public void setUserId(String userId) {
        this.userId = userId;
    }

    public Integer getDefaultDistance() {
        return defaultDistance;
    }

    public void setDefaultDistance(Integer defaultDistance) {
        this.defaultDistance = defaultDistance;
    }

    public Integer getDefaultBudget() {
        return defaultBudget;
    }

    public void setDefaultBudget(Integer defaultBudget) {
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
        this.weightMap = weightMap;
    }

    public String getTheme() {
        return theme;
    }

    public void setTheme(String theme) {
        this.theme = theme;
    }

    public Boolean getEnableNotification() {
        return enableNotification;
    }

    public void setEnableNotification(Boolean enableNotification) {
        this.enableNotification = enableNotification;
    }
}