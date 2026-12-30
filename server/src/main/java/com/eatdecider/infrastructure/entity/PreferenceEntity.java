package com.eatdecider.infrastructure.entity;

import javax.persistence.*;
import lombok.AllArgsConstructor;
import lombok.Builder;
import lombok.Data;
import lombok.NoArgsConstructor;

@Entity
@Table(name = "preference")
@Data
@Builder
@NoArgsConstructor
@AllArgsConstructor
public class PreferenceEntity {

    @Id
    @Column(name = "user_id", length = 64)
    private String userId;

    @Column(name = "default_distance", nullable = false)
    private Double defaultDistance;

    @Column(name = "default_budget", nullable = false)
    private Double defaultBudget;

    @Column(name = "default_category", length = 50)
    private String defaultCategory;

    @Column(name = "weight_map", columnDefinition = "TEXT")
    private String weightMap;

    @Column(name = "theme", length = 10)
    private String theme;

    @Column(name = "enable_notification", nullable = false)
    private Boolean enableNotification;

    @Column(name = "enable_lunch_reminder", nullable = false)
    private Boolean enableLunchReminder;

    @Column(name = "enable_dinner_reminder", nullable = false)
    private Boolean enableDinnerReminder;
}