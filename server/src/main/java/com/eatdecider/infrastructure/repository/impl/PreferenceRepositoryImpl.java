package com.eatdecider.infrastructure.repository.impl;

import com.eatdecider.application.port.outbound.PreferenceRepository;
import com.eatdecider.domain.model.Preference;
import com.eatdecider.infrastructure.entity.PreferenceEntity;
import com.eatdecider.infrastructure.repository.jpa.PreferenceJpaRepository;
import com.fasterxml.jackson.core.JsonProcessingException;
import com.fasterxml.jackson.core.type.TypeReference;
import com.fasterxml.jackson.databind.ObjectMapper;
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;
import org.springframework.stereotype.Component;

import java.util.Collections;
import java.util.Map;
import java.util.Optional;

@Component
public class PreferenceRepositoryImpl implements PreferenceRepository {

    private static final Logger logger = LoggerFactory.getLogger(PreferenceRepositoryImpl.class);

    private final PreferenceJpaRepository jpaRepository;
    private final ObjectMapper objectMapper;

    public PreferenceRepositoryImpl(PreferenceJpaRepository jpaRepository, ObjectMapper objectMapper) {
        this.jpaRepository = jpaRepository;
        this.objectMapper = objectMapper;
    }

    @Override
    public Preference save(Preference preference) {
        PreferenceEntity entity = toEntity(preference);
        jpaRepository.save(entity);
        return preference;
    }

    @Override
    public Optional<Preference> findById(String userId) {
        return jpaRepository.findByUserId(userId)
                .map(this::toDomain);
    }

    @Override
    public void delete(String userId) {
        jpaRepository.deleteById(userId);
    }

    private PreferenceEntity toEntity(Preference preference) {
        String weightMapJson;
        try {
            weightMapJson = objectMapper.writeValueAsString(preference.getWeightMap());
        } catch (JsonProcessingException e) {
            logger.error("Failed to serialize weightMap", e);
            weightMapJson = "{}";
        }

        return PreferenceEntity.builder()
                .userId(preference.getUserId())
                .defaultDistance(preference.getDefaultDistance())
                .defaultBudget(preference.getDefaultBudget())
                .defaultCategory(preference.getDefaultCategory())
                .weightMap(weightMapJson)
                .theme(preference.getTheme())
                .enableNotification(preference.isEnableNotification())
                .enableLunchReminder(preference.isEnableLunchReminder())
                .enableDinnerReminder(preference.isEnableDinnerReminder())
                .build();
    }

    private Preference toDomain(PreferenceEntity entity) {
        Map<String, Integer> weightMap;
        try {
            weightMap = objectMapper.readValue(entity.getWeightMap(), new TypeReference<Map<String, Integer>>() {
            });
        } catch (JsonProcessingException e) {
            logger.error("Failed to deserialize weightMap", e);
            weightMap = Collections.emptyMap();
        }

        return Preference.builder()
                .userId(entity.getUserId())
                .defaultDistance(entity.getDefaultDistance())
                .defaultBudget(entity.getDefaultBudget())
                .defaultCategory(entity.getDefaultCategory())
                .weightMap(weightMap)
                .theme(entity.getTheme())
                .enableNotification(entity.getEnableNotification())
                .enableLunchReminder(entity.getEnableLunchReminder())
                .enableDinnerReminder(entity.getEnableDinnerReminder())
                .build();
    }
}