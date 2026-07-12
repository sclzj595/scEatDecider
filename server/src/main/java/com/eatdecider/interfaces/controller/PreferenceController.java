package com.eatdecider.interfaces.controller;

import com.eatdecider.application.service.PreferenceService;
import com.eatdecider.domain.model.Preference;
import com.eatdecider.interfaces.dto.request.UpdatePreferenceRequest;
import com.eatdecider.interfaces.dto.response.ApiResponse;
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;
import org.springframework.web.bind.annotation.*;

import java.util.UUID;

@RestController
@RequestMapping("/api/v1/preference")
public class PreferenceController {

    private static final Logger logger = LoggerFactory.getLogger(PreferenceController.class);

    private final PreferenceService preferenceService;

    public PreferenceController(PreferenceService preferenceService) {
        this.preferenceService = preferenceService;
    }

    @GetMapping
    public ApiResponse<Preference> getPreference(@RequestParam(value = "userId", required = false) String userId) {
        if (userId == null || userId.isEmpty()) {
            userId = UUID.randomUUID().toString().substring(0, 16);
        }
        
        Preference preference = preferenceService.getOrCreate(userId);
        return ApiResponse.success(preference);
    }

    @PutMapping
    public ApiResponse<Preference> updatePreference(@RequestBody UpdatePreferenceRequest request) {
        logger.info("Update preference for user: {}", request.getUserId());
        
        String userId = request.getUserId();
        if (userId == null || userId.isEmpty()) {
            userId = UUID.randomUUID().toString().substring(0, 16);
        }
        
        Preference preference = new Preference();
        if (request.getDefaultDistance() != null) {
            preference.setDefaultDistance(request.getDefaultDistance());
        }
        if (request.getDefaultBudget() != null) {
            preference.setDefaultBudget(request.getDefaultBudget());
        }
        if (request.getDefaultCategory() != null) {
            preference.setDefaultCategory(request.getDefaultCategory());
        }
        if (request.getWeightMap() != null) {
            preference.setWeightMap(request.getWeightMap());
        }
        if (request.getTheme() != null) {
            preference.setTheme(request.getTheme());
        }
        if (request.getEnableNotification() != null) {
            preference.setEnableNotification(request.getEnableNotification());
        }
        
        Preference updated = preferenceService.update(userId, preference);
        return ApiResponse.success(updated);
    }
}