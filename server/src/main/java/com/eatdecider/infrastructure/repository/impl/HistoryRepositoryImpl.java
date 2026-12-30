package com.eatdecider.infrastructure.repository.impl;

import com.eatdecider.application.port.outbound.HistoryRepository;
import com.eatdecider.domain.exception.DomainException;
import com.eatdecider.domain.model.Feedback;
import com.eatdecider.domain.model.HistoryRecord;
import com.eatdecider.infrastructure.entity.HistoryEntity;
import com.eatdecider.infrastructure.repository.jpa.HistoryJpaRepository;
import com.fasterxml.jackson.core.JsonProcessingException;
import com.fasterxml.jackson.core.type.TypeReference;
import com.fasterxml.jackson.databind.ObjectMapper;
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;
import org.springframework.stereotype.Component;

import java.util.Collections;
import java.util.List;
import java.util.stream.Collectors;

@Component
public class HistoryRepositoryImpl implements HistoryRepository {

    private static final Logger logger = LoggerFactory.getLogger(HistoryRepositoryImpl.class);
    private static final String DEFAULT_USER_ID = "default";

    private final HistoryJpaRepository jpaRepository;
    private final ObjectMapper objectMapper;

    public HistoryRepositoryImpl(HistoryJpaRepository jpaRepository, ObjectMapper objectMapper) {
        this.jpaRepository = jpaRepository;
        this.objectMapper = objectMapper;
    }

    @Override
    public HistoryRecord save(HistoryRecord record) {
        HistoryEntity entity = toEntity(record);
        jpaRepository.save(entity);
        return record;
    }

    @Override
    public List<HistoryRecord> findAll(String userId) {
        List<HistoryEntity> entities = jpaRepository.findByUserIdOrderByChooseTimeDesc(userId);
        return entities.stream()
                .map(this::toDomain)
                .collect(Collectors.toList());
    }

    @Override
    public List<HistoryRecord> findRecent(String userId, int limit) {
        List<HistoryEntity> entities = jpaRepository.findTop20ByUserIdOrderByChooseTimeDesc(userId);
        return entities.stream()
                .map(this::toDomain)
                .collect(Collectors.toList());
    }

    @Override
    public HistoryRecord findById(String id) {
        if (id == null || id.isEmpty()) {
            return null;
        }
        try {
            Long longId = Long.parseLong(id);
            HistoryEntity entity = jpaRepository.findById(longId).orElse(null);
            return entity != null ? toDomain(entity) : null;
        } catch (NumberFormatException e) {
            HistoryEntity entity = jpaRepository.findBySessionId(id);
            return entity != null ? toDomain(entity) : null;
        }
    }

    @Override
    public void updateFeedback(String recordId, Feedback feedback) {
        HistoryRecord record = findById(recordId);
        if (record == null) {
            throw new DomainException(1002, "记录不存在: " + recordId);
        }
        record.submitFeedback(feedback);
        save(record);
    }

    @Override
    public void deleteAll(String userId) {
        jpaRepository.deleteByUserId(userId);
    }

    private HistoryEntity toEntity(HistoryRecord record) {
        String tagsJson;
        try {
            tagsJson = objectMapper.writeValueAsString(record.getTags());
        } catch (JsonProcessingException e) {
            logger.error("Failed to serialize tags", e);
            tagsJson = "[]";
        }

        Integer feedbackOrdinal = record.getFeedback() != null ? record.getFeedback().ordinal() + 1 : null;

        return HistoryEntity.builder()
                .sessionId(record.getSessionId())
                .poiId(record.getPoiId())
                .poiName(record.getPoiName())
                .poiCategory(record.getPoiCategory())
                .chooseTime(record.getChooseTime())
                .createTime(record.getCreateTime())
                .tags(tagsJson)
                .rating(record.getRating())
                .distance(record.getDistance())
                .price(record.getPrice())
                .feedback(feedbackOrdinal)
                .userId(DEFAULT_USER_ID)
                .build();
    }

    private HistoryRecord toDomain(HistoryEntity entity) {
        List<String> tags;
        try {
            tags = objectMapper.readValue(entity.getTags(), new TypeReference<List<String>>() {
            });
        } catch (JsonProcessingException e) {
            logger.error("Failed to deserialize tags", e);
            tags = Collections.emptyList();
        }

        Feedback feedback = entity.getFeedback() != null
                ? Feedback.values()[entity.getFeedback() - 1]
                : null;

        return HistoryRecord.builder()
                .id(String.valueOf(entity.getId()))
                .sessionId(entity.getSessionId())
                .poiId(entity.getPoiId())
                .poiName(entity.getPoiName())
                .poiCategory(entity.getPoiCategory())
                .chooseTime(entity.getChooseTime())
                .createTime(entity.getCreateTime())
                .tags(tags)
                .rating(entity.getRating())
                .distance(entity.getDistance())
                .price(entity.getPrice())
                .feedback(feedback)
                .build();
    }
}