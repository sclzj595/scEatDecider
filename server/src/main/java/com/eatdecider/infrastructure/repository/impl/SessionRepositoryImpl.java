package com.eatdecider.infrastructure.repository.impl;

import com.eatdecider.application.port.outbound.SessionRepository;
import com.eatdecider.domain.model.DecisionPool;
import com.eatdecider.domain.model.DecisionSession;
import com.eatdecider.domain.model.Filter;
import com.eatdecider.domain.model.Location;
import com.eatdecider.domain.model.Poi;
import com.eatdecider.infrastructure.entity.SessionEntity;
import com.eatdecider.infrastructure.repository.jpa.SessionJpaRepository;
import com.fasterxml.jackson.core.JsonProcessingException;
import com.fasterxml.jackson.core.type.TypeReference;
import com.fasterxml.jackson.databind.ObjectMapper;
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;
import org.springframework.stereotype.Component;

import java.util.Collections;
import java.util.List;
import java.util.Map;
import java.util.Optional;
import java.util.concurrent.ConcurrentHashMap;

@Component
public class SessionRepositoryImpl implements SessionRepository {

    private static final Logger logger = LoggerFactory.getLogger(SessionRepositoryImpl.class);

    private final SessionJpaRepository jpaRepository;
    private final ObjectMapper objectMapper;

    private final Map<String, DecisionPool> poolCache = new ConcurrentHashMap<>();

    public SessionRepositoryImpl(SessionJpaRepository jpaRepository, ObjectMapper objectMapper) {
        this.jpaRepository = jpaRepository;
        this.objectMapper = objectMapper;
    }

    @Override
    public DecisionSession save(DecisionSession session) {
        SessionEntity entity = toEntity(session);
        SessionEntity saved = jpaRepository.save(entity);
        logger.debug("Session saved: sessionId={}", session.getSessionId());
        return session;
    }

    @Override
    public Optional<DecisionSession> findById(String sessionId) {
        return jpaRepository.findBySessionId(sessionId)
                .map(this::toDomain);
    }

    @Override
    public void delete(String sessionId) {
        jpaRepository.deleteBySessionId(sessionId);
        poolCache.remove(sessionId);
        logger.debug("Session deleted: sessionId={}", sessionId);
    }

    @Override
    public DecisionPool savePool(DecisionPool pool) {
        poolCache.put(pool.getId(), pool);

        jpaRepository.findBySessionId(pool.getId()).ifPresent(entity -> {
            String poolJson;
            try {
                poolJson = objectMapper.writeValueAsString(pool);
            } catch (JsonProcessingException e) {
                logger.error("Failed to serialize pool", e);
                poolJson = "{}";
            }
            entity.setPoolJson(poolJson);
            jpaRepository.save(entity);
        });

        logger.debug("Pool saved: poolId={}, remaining={}", pool.getId(), pool.getRemainingCount());
        return pool;
    }

    @Override
    public Optional<DecisionPool> findPoolById(String poolId) {
        DecisionPool cached = poolCache.get(poolId);
        if (cached != null) {
            return Optional.of(cached);
        }

        return jpaRepository.findBySessionId(poolId)
                .map(entity -> {
                    if (entity.getPoolJson() != null && !entity.getPoolJson().isEmpty()) {
                        try {
                            DecisionPool pool = objectMapper.readValue(entity.getPoolJson(), DecisionPool.class);
                            poolCache.put(poolId, pool);
                            return pool;
                        } catch (JsonProcessingException e) {
                            logger.error("Failed to deserialize pool", e);
                        }
                    }
                    return null;
                })
                .filter(pool -> pool != null);
    }

    @Override
    public void deletePool(String poolId) {
        poolCache.remove(poolId);
        jpaRepository.findBySessionId(poolId).ifPresent(entity -> {
            entity.setPoolJson(null);
            jpaRepository.save(entity);
        });
        logger.debug("Pool deleted: poolId={}", poolId);
    }

    private SessionEntity toEntity(DecisionSession session) {
        String filterJson;
        try {
            filterJson = objectMapper.writeValueAsString(session.getFilter());
        } catch (JsonProcessingException e) {
            logger.error("Failed to serialize filter", e);
            filterJson = "{}";
        }

        String poolJson;
        try {
            poolJson = objectMapper.writeValueAsString(poolCache.get(session.getSessionId()));
        } catch (JsonProcessingException e) {
            logger.error("Failed to serialize pool", e);
            poolJson = "{}";
        }

        return SessionEntity.builder()
                .sessionId(session.getSessionId())
                .locationLat(session.getLocation().getLat())
                .locationLng(session.getLocation().getLng())
                .filterJson(filterJson)
                .poolJson(poolJson)
                .startTime(session.getStartTime())
                .endTime(session.getEndTime())
                .drawCount(session.getDrawCount())
                .finalPoiId(session.getFinalPoi() != null ? session.getFinalPoi().getId() : null)
                .status(session.getStatus().ordinal() + 1)
                .build();
    }

    private DecisionSession toDomain(SessionEntity entity) {
        Filter filter;
        try {
            filter = objectMapper.readValue(entity.getFilterJson(), Filter.class);
        } catch (JsonProcessingException e) {
            logger.error("Failed to deserialize filter", e);
            filter = Filter.createDefault();
        }

        Poi finalPoi = null;
        if (entity.getFinalPoiId() != null && !entity.getFinalPoiId().isEmpty()) {
            finalPoi = Poi.builder().id(entity.getFinalPoiId()).build();
        }

        return DecisionSession.builder()
                .sessionId(entity.getSessionId())
                .location(new Location(entity.getLocationLat(), entity.getLocationLng()))
                .filter(filter)
                .drawCount(entity.getDrawCount())
                .startTime(entity.getStartTime())
                .endTime(entity.getEndTime())
                .finalPoi(finalPoi)
                .status(com.eatdecider.domain.model.SessionStatus.values()[entity.getStatus() - 1])
                .build();
    }
}