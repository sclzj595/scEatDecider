package com.eatdecider.infrastructure.cache;

import com.eatdecider.domain.model.DecisionPool;
import com.eatdecider.domain.model.DecisionSession;
import com.eatdecider.domain.model.Poi;
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;
import org.springframework.data.redis.core.RedisTemplate;
import org.springframework.stereotype.Service;

import java.util.List;
import java.util.Optional;
import java.util.concurrent.TimeUnit;

@Service
public class CacheService {

    private static final Logger logger = LoggerFactory.getLogger(CacheService.class);

    private static final String POI_KEY_PREFIX = "poi:";
    private static final String POOL_KEY_PREFIX = "pool:";
    private static final String SESSION_KEY_PREFIX = "session:";
    private static final String PREF_KEY_PREFIX = "pref:";

    private static final int POI_TTL_HOURS = 1;
    private static final int POOL_TTL_MINUTES = 30;
    private static final int SESSION_TTL_HOURS = 1;
    private static final int PREF_TTL_DAYS = 7;

    private final RedisTemplate<String, Object> redisTemplate;

    public CacheService(RedisTemplate<String, Object> redisTemplate) {
        this.redisTemplate = redisTemplate;
    }

    public String buildPoiKey(double lat, double lng, double distance, String category) {
        return POI_KEY_PREFIX + String.format("%.4f:%.4f:%.0f:%s", lat, lng, distance, category);
    }

    @SuppressWarnings("unchecked")
    public Optional<List<Poi>> getPoiList(String key) {
        try {
            Object result = redisTemplate.opsForValue().get(key);
            if (result instanceof List) {
                return Optional.of((List<Poi>) result);
            }
        } catch (Exception e) {
            logger.warn("Failed to get POI list from cache: {}", e.getMessage());
        }
        return Optional.empty();
    }

    public void setPoiList(String key, List<Poi> pois) {
        try {
            redisTemplate.opsForValue().set(key, pois, POI_TTL_HOURS, TimeUnit.HOURS);
            logger.debug("POI list cached: key={}, size={}", key, pois.size());
        } catch (Exception e) {
            logger.warn("Failed to set POI list to cache: {}", e.getMessage());
        }
    }

    public void deletePoiList(String key) {
        try {
            redisTemplate.delete(key);
        } catch (Exception e) {
            logger.warn("Failed to delete POI list from cache: {}", e.getMessage());
        }
    }

    public String buildPoolKey(String sessionId) {
        return POOL_KEY_PREFIX + sessionId;
    }

    @SuppressWarnings("unchecked")
    public Optional<DecisionPool> getPool(String sessionId) {
        try {
            Object result = redisTemplate.opsForValue().get(buildPoolKey(sessionId));
            if (result instanceof DecisionPool) {
                return Optional.of((DecisionPool) result);
            }
        } catch (Exception e) {
            logger.warn("Failed to get pool from cache: {}", e.getMessage());
        }
        return Optional.empty();
    }

    public void setPool(String sessionId, DecisionPool pool) {
        try {
            redisTemplate.opsForValue().set(buildPoolKey(sessionId), pool, POOL_TTL_MINUTES, TimeUnit.MINUTES);
            logger.debug("Pool cached: sessionId={}, remaining={}", sessionId, pool.getRemainingCount());
        } catch (Exception e) {
            logger.warn("Failed to set pool to cache: {}", e.getMessage());
        }
    }

    public void deletePool(String sessionId) {
        try {
            redisTemplate.delete(buildPoolKey(sessionId));
        } catch (Exception e) {
            logger.warn("Failed to delete pool from cache: {}", e.getMessage());
        }
    }

    public String buildSessionKey(String sessionId) {
        return SESSION_KEY_PREFIX + sessionId;
    }

    @SuppressWarnings("unchecked")
    public Optional<DecisionSession> getSession(String sessionId) {
        try {
            Object result = redisTemplate.opsForValue().get(buildSessionKey(sessionId));
            if (result instanceof DecisionSession) {
                return Optional.of((DecisionSession) result);
            }
        } catch (Exception e) {
            logger.warn("Failed to get session from cache: {}", e.getMessage());
        }
        return Optional.empty();
    }

    public void setSession(String sessionId, DecisionSession session) {
        try {
            redisTemplate.opsForValue().set(buildSessionKey(sessionId), session, SESSION_TTL_HOURS, TimeUnit.HOURS);
            logger.debug("Session cached: sessionId={}", sessionId);
        } catch (Exception e) {
            logger.warn("Failed to set session to cache: {}", e.getMessage());
        }
    }

    public void deleteSession(String sessionId) {
        try {
            redisTemplate.delete(buildSessionKey(sessionId));
        } catch (Exception e) {
            logger.warn("Failed to delete session from cache: {}", e.getMessage());
        }
    }

    public String buildPreferenceKey(String userId) {
        return PREF_KEY_PREFIX + userId;
    }

    @SuppressWarnings("unchecked")
    public <T> Optional<T> getPreference(String userId, Class<T> type) {
        try {
            Object result = redisTemplate.opsForValue().get(buildPreferenceKey(userId));
            if (result != null && type.isInstance(result)) {
                return Optional.of(type.cast(result));
            }
        } catch (Exception e) {
            logger.warn("Failed to get preference from cache: {}", e.getMessage());
        }
        return Optional.empty();
    }

    public void setPreference(String userId, Object preference) {
        try {
            redisTemplate.opsForValue().set(buildPreferenceKey(userId), preference, PREF_TTL_DAYS, TimeUnit.DAYS);
            logger.debug("Preference cached: userId={}", userId);
        } catch (Exception e) {
            logger.warn("Failed to set preference to cache: {}", e.getMessage());
        }
    }

    public void deletePreference(String userId) {
        try {
            redisTemplate.delete(buildPreferenceKey(userId));
        } catch (Exception e) {
            logger.warn("Failed to delete preference from cache: {}", e.getMessage());
        }
    }

    public boolean isRedisAvailable() {
        try {
            return Boolean.TRUE.equals(redisTemplate.getConnectionFactory().getConnection().ping());
        } catch (Exception e) {
            return false;
        }
    }
}