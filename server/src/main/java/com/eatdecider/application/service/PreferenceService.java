package com.eatdecider.application.service;

import com.eatdecider.application.port.outbound.PreferenceRepository;
import com.eatdecider.domain.model.Preference;
import com.eatdecider.infrastructure.cache.CacheService;
import com.eatdecider.interfaces.dto.request.UpdatePreferenceRequest;
import com.eatdecider.interfaces.dto.response.PreferenceDTO;
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

@Service
public class PreferenceService {

    private static final Logger logger = LoggerFactory.getLogger(PreferenceService.class);

    private final PreferenceRepository preferenceRepository;
    private final CacheService cacheService;

    public PreferenceService(PreferenceRepository preferenceRepository, CacheService cacheService) {
        this.preferenceRepository = preferenceRepository;
        this.cacheService = cacheService;
    }

    public PreferenceDTO getPreference(String userId) {
        Preference preference = cacheService.getPreference(userId, Preference.class)
                .orElseGet(() -> preferenceRepository.findById(userId)
                        .orElseGet(() -> Preference.createDefault(userId)));
        return toDTO(preference);
    }

    @Transactional
    public PreferenceDTO updatePreference(String userId, UpdatePreferenceRequest request) {
        Preference preference = preferenceRepository.findById(userId)
                .orElseGet(() -> Preference.createDefault(userId));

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
        if (request.getEnableLunchReminder() != null) {
            preference.setEnableLunchReminder(request.getEnableLunchReminder());
        }
        if (request.getEnableDinnerReminder() != null) {
            preference.setEnableDinnerReminder(request.getEnableDinnerReminder());
        }

        preference = preferenceRepository.save(preference);
        cacheService.setPreference(userId, preference);

        logger.info("Preference updated for userId={}", userId);

        return toDTO(preference);
    }

    private PreferenceDTO toDTO(Preference preference) {
        return PreferenceDTO.builder()
                .userId(preference.getUserId())
                .defaultDistance(preference.getDefaultDistance())
                .defaultBudget(preference.getDefaultBudget())
                .defaultCategory(preference.getDefaultCategory())
                .weightMap(preference.getWeightMap())
                .theme(preference.getTheme())
                .enableNotification(preference.isEnableNotification())
                .enableLunchReminder(preference.isEnableLunchReminder())
                .enableDinnerReminder(preference.isEnableDinnerReminder())
                .build();
    }
}