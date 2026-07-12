package com.eatdecider.infrastructure.client;

import com.eatdecider.domain.model.Location;
import com.eatdecider.domain.model.Poi;
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;
import org.springframework.beans.factory.annotation.Value;
import org.springframework.stereotype.Component;
import org.springframework.web.client.RestClientException;
import org.springframework.web.client.RestTemplate;

import java.util.Arrays;
import java.util.Collections;
import java.util.List;

@Component
public class ProviderClient {

    private static final Logger logger = LoggerFactory.getLogger(ProviderClient.class);

    private final RestTemplate restTemplate;
    private final String providerUrl;
    private final int timeout;
    private final int maxRetries;
    private final long retryDelay;

    public ProviderClient(@Value("${provider.url}") String providerUrl,
                          @Value("${provider.timeout:5000}") int timeout,
                          @Value("${provider.retry.maxAttempts:3}") int maxRetries,
                          @Value("${provider.retry.delay:1000}") long retryDelay) {
        this.restTemplate = new RestTemplate();
        this.restTemplate.getInterceptors().add((request, body, execution) -> {
            request.getHeaders().add("User-Agent", "EatDecider-Backend/1.0.0");
            return execution.execute(request, body);
        });
        this.providerUrl = providerUrl;
        this.timeout = timeout;
        this.maxRetries = maxRetries;
        this.retryDelay = retryDelay;
    }

    public List<Poi> searchPoi(Location location) {
        return searchPoi(location, 50);
    }

    public List<Poi> searchPoi(Location location, int limit) {
        String url = providerUrl + "/api/poi?lat=" + location.getLat() + "&lng=" + location.getLng() + "&limit=" + limit;
        
        int attempts = 0;
        Exception lastException = null;
        
        while (attempts < maxRetries) {
            try {
                logger.debug("Fetching POI data from provider: {}", url);
                PoiResponse response = restTemplate.getForObject(url, PoiResponse.class);
                
                if (response != null && response.getCode() == 0 && response.getData() != null) {
                    logger.info("Successfully fetched {} POIs", response.getData().size());
                    return Arrays.asList(response.getData());
                }
                
                logger.warn("Provider returned error code: {}", response != null ? response.getCode() : "null");
                return Collections.emptyList();
                
            } catch (RestClientException e) {
                lastException = e;
                attempts++;
                logger.warn("Provider request failed (attempt {}/{}): {}", attempts, maxRetries, e.getMessage());
                
                if (attempts < maxRetries) {
                    try {
                        Thread.sleep(retryDelay);
                    } catch (InterruptedException ie) {
                        Thread.currentThread().interrupt();
                        break;
                    }
                }
            }
        }
        
        logger.error("Failed to fetch POI data after {} attempts: {}", maxRetries, lastException != null ? lastException.getMessage() : "unknown");
        return Collections.emptyList();
    }

    public static class PoiResponse {
        private int code;
        private String message;
        private Poi[] data;

        public int getCode() {
            return code;
        }

        public void setCode(int code) {
            this.code = code;
        }

        public String getMessage() {
            return message;
        }

        public void setMessage(String message) {
            this.message = message;
        }

        public Poi[] getData() {
            return data;
        }

        public void setData(Poi[] data) {
            this.data = data;
        }
    }
}