package com.eatdecider.interfaces.dto.request;

import lombok.AllArgsConstructor;
import lombok.Data;
import lombok.NoArgsConstructor;

import java.util.Map;

@Data
@NoArgsConstructor
@AllArgsConstructor
public class UpdatePreferenceRequest {
    private Double defaultDistance;
    private Double maxDistance;
    private Double defaultBudget;
    private String preferredBudget;
    private String defaultCategory;
    private String favoriteCategory;
    private Map<String, Integer> weightMap;
    private String theme;
    private Boolean enableNotification;
    private Boolean enableLunchReminder;
    private Boolean enableDinnerReminder;
    
    public Double getDefaultDistance() {
        return defaultDistance != null ? defaultDistance : maxDistance;
    }
    
    public Double getDefaultBudget() {
        if (defaultBudget != null) {
            return defaultBudget;
        }
        if (preferredBudget != null) {
            try {
                return Double.parseDouble(preferredBudget);
            } catch (NumberFormatException e) {
                return null;
            }
        }
        return null;
    }
    
    public String getDefaultCategory() {
        return defaultCategory != null ? defaultCategory : favoriteCategory;
    }
}