package com.eatdecider.application.service;

import com.eatdecider.domain.model.Preference;
import com.eatdecider.domain.repository.IPreferenceRepository;
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;
import org.springframework.stereotype.Service;

import java.util.Optional;

@Service
public class PreferenceService {

    private static final Logger logger = LoggerFactory.getLogger(PreferenceService.class);

    private final IPreferenceRepository preferenceRepository;

    public PreferenceService(IPreferenceRepository preferenceRepository) {
        this.preferenceRepository = preferenceRepository;
    }

    public Preference getOrCreate(String userId) {
        Optional<Preference> existing = preferenceRepository.findByUserId(userId);
        
        if (existing.isPresent()) {
            return existing.get();
        }
        
        Preference preference = Preference.createDefault(userId);
        preferenceRepository.save(preference);
        logger.info("Created default preference for user: {}", userId);
        
        return preference;
    }

    public Preference update(String userId, Preference updated) {
        Preference existing = getOrCreate(userId);
        
        if (updated.getDefaultDistance() > 0) {
            existing.setDefaultDistance(updated.getDefaultDistance());
        }
        if (updated.getDefaultBudget() > 0) {
            existing.setDefaultBudget(updated.getDefaultBudget());
        }
        if (updated.getDefaultCategory() != null && !updated.getDefaultCategory().isEmpty()) {
            existing.setDefaultCategory(updated.getDefaultCategory());
        }
        if (updated.getWeightMap() != null && !updated.getWeightMap().isEmpty()) {
            existing.setWeightMap(updated.getWeightMap());
        }
        if (updated.getTheme() != null) {
            existing.setTheme(updated.getTheme());
        }
        existing.setEnableNotification(updated.isEnableNotification());
        
        preferenceRepository.save(existing);
        logger.info("Updated preference for user: {}", userId);
        
        return existing;
    }

    public void adjustWeight(String userId, String category, double delta) {
        Preference preference = getOrCreate(userId);
        preference.adjustWeight(category, delta);
        preferenceRepository.save(preference);
        logger.info("Adjusted weight for category {} by {} for user {}", category, delta, userId);
    }
}