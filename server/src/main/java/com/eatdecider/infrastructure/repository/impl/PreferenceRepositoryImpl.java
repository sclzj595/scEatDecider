package com.eatdecider.infrastructure.repository.impl;

import com.eatdecider.domain.model.Preference;
import com.eatdecider.domain.repository.IPreferenceRepository;
import org.springframework.data.redis.core.RedisTemplate;
import org.springframework.stereotype.Repository;

import java.util.Optional;
import java.util.concurrent.TimeUnit;

@Repository
public class PreferenceRepositoryImpl implements IPreferenceRepository {

    private static final String KEY_PREFIX = "pref:";
    private static final int TTL_DAYS = 7;

    private final RedisTemplate<String, Object> redisTemplate;

    public PreferenceRepositoryImpl(RedisTemplate<String, Object> redisTemplate) {
        this.redisTemplate = redisTemplate;
    }

    @Override
    public Preference save(Preference preference) {
        String key = KEY_PREFIX + preference.getUserId();
        redisTemplate.opsForValue().set(key, preference, TTL_DAYS, TimeUnit.DAYS);
        return preference;
    }

    @Override
    public Optional<Preference> findByUserId(String userId) {
        String key = KEY_PREFIX + userId;
        Object result = redisTemplate.opsForValue().get(key);
        return Optional.ofNullable((Preference) result);
    }
}