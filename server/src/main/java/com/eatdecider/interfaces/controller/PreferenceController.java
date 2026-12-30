package com.eatdecider.interfaces.controller;

import com.eatdecider.application.service.PreferenceService;
import com.eatdecider.common.ApiResponse;
import com.eatdecider.interfaces.dto.request.UpdatePreferenceRequest;
import com.eatdecider.interfaces.dto.response.PreferenceDTO;
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;
import org.springframework.web.bind.annotation.*;

@RestController
@RequestMapping("/api/v1/preference")
public class PreferenceController {

    private static final Logger logger = LoggerFactory.getLogger(PreferenceController.class);

    private final PreferenceService preferenceService;

    public PreferenceController(PreferenceService preferenceService) {
        this.preferenceService = preferenceService;
    }

    @GetMapping
    public ApiResponse<PreferenceDTO> getPreference() {
        logger.info("Get preference request");

        PreferenceDTO preference = preferenceService.getPreference("default");
        return ApiResponse.success(preference);
    }

    @PutMapping
    public ApiResponse<PreferenceDTO> updatePreference(@RequestBody UpdatePreferenceRequest request) {
        logger.info("Update preference request");

        PreferenceDTO preference = preferenceService.updatePreference("default", request);
        return ApiResponse.success(preference);
    }
}