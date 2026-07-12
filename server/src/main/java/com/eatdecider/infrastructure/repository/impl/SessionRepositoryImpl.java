package com.eatdecider.infrastructure.repository.impl;

import com.eatdecider.domain.model.DecisionSession;
import com.eatdecider.domain.repository.ISessionRepository;
import org.springframework.data.redis.core.RedisTemplate;
import org.springframework.stereotype.Repository;

import java.util.Optional;
import java.util.concurrent.TimeUnit;

@Repository
public class SessionRepositoryImpl implements ISessionRepository {

    private static final String KEY_PREFIX = "session:";
    private static final int TTL_MINUTES = 60;

    private final RedisTemplate<String, Object> redisTemplate;

    public SessionRepositoryImpl(RedisTemplate<String, Object> redisTemplate) {
        this.redisTemplate = redisTemplate;
    }

    @Override
    public DecisionSession save(DecisionSession session) {
        String key = KEY_PREFIX + session.getSessionId();
        redisTemplate.opsForValue().set(key, session, TTL_MINUTES, TimeUnit.MINUTES);
        return session;
    }

    @Override
    public Optional<DecisionSession> findById(String sessionId) {
        String key = KEY_PREFIX + sessionId;
        Object result = redisTemplate.opsForValue().get(key);
        return Optional.ofNullable((DecisionSession) result);
    }

    @Override
    public void deleteById(String sessionId) {
        String key = KEY_PREFIX + sessionId;
        redisTemplate.delete(key);
    }
}