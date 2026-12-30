package com.eatdecider.interfaces.controller;

import com.eatdecider.common.ApiResponse;
import com.eatdecider.infrastructure.cache.CacheService;
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

import java.time.LocalDateTime;
import java.util.HashMap;
import java.util.Map;

@RestController
@RequestMapping("/api/v1")
public class HealthController {

    private static final Logger logger = LoggerFactory.getLogger(HealthController.class);

    private final CacheService cacheService;

    public HealthController(CacheService cacheService) {
        this.cacheService = cacheService;
    }

    @GetMapping("/health")
    public ResponseEntity<ApiResponse<Map<String, Object>>> health() {
        Map<String, Object> healthData = new HashMap<>();
        healthData.put("status", "UP");
        healthData.put("timestamp", LocalDateTime.now().toString());
        healthData.put("redis", cacheService.isRedisAvailable() ? "UP" : "DOWN");
        healthData.put("service", "eat-decider");

        logger.debug("Health check: {}", healthData);
        
        return ResponseEntity.ok(ApiResponse.success(healthData));
    }
}