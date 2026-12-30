package com.eatdecider.domain.model;

import lombok.Builder;
import lombok.Data;

import java.util.HashMap;
import java.util.Map;

@Data
@Builder
public class Preference {
    private String userId;
    @Builder.Default
    private double defaultDistance = 500;
    @Builder.Default
    private double defaultBudget = 100;
    @Builder.Default
    private String defaultCategory = "";
    @Builder.Default
    private Map<String, Integer> weightMap = new HashMap<>();
    @Builder.Default
    private String theme = "dark";
    @Builder.Default
    private boolean enableNotification = true;
    @Builder.Default
    private boolean enableLunchReminder = true;
    @Builder.Default
    private boolean enableDinnerReminder = true;

    public static Preference createDefault(String userId) {
        return Preference.builder()
                .userId(userId)
                .defaultDistance(500)
                .defaultBudget(100)
                .defaultCategory("")
                .weightMap(new HashMap<>())
                .theme("dark")
                .enableNotification(true)
                .enableLunchReminder(true)
                .enableDinnerReminder(true)
                .build();
    }

    public void adjustWeight(String category, int delta) {
        weightMap.merge(category, delta, Integer::sum);
    }

    public int getWeight(String category) {
        return weightMap.getOrDefault(category, 100);
    }
}