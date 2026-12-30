package com.eatdecider.interfaces.dto.response;

import lombok.AllArgsConstructor;
import lombok.Builder;
import lombok.Data;
import lombok.NoArgsConstructor;

import java.util.Map;

@Data
@Builder
@NoArgsConstructor
@AllArgsConstructor
public class PreferenceDTO {
    private String userId;
    private double defaultDistance;
    private double defaultBudget;
    private String defaultCategory;
    private Map<String, Integer> weightMap;
    private String theme;
    private boolean enableNotification;
    private boolean enableLunchReminder;
    private boolean enableDinnerReminder;
}