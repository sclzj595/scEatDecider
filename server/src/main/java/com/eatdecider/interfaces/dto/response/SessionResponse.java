package com.eatdecider.interfaces.dto.response;

import lombok.AllArgsConstructor;
import lombok.Builder;
import lombok.Data;
import lombok.NoArgsConstructor;

import java.util.List;

@Data
@Builder
@NoArgsConstructor
@AllArgsConstructor
public class SessionResponse {
    private String sessionId;
    private LocationDTO location;
    private FilterDTO filter;
    private int remainingCount;
    private int drawCount;
    private String status;
    private List<PoiDTO> pois;
    private List<PoiDTO> remainingPois;

    @Data
    @NoArgsConstructor
    @AllArgsConstructor
    public static class LocationDTO {
        private double lat;
        private double lng;
        private String address;
    }

    @Data
    @NoArgsConstructor
    @AllArgsConstructor
    public static class FilterDTO {
        private double maxDistance;
        private double maxPrice;
        private String category;
        private boolean onlyOpenNow;
    }

    @Data
    @Builder
    @NoArgsConstructor
    @AllArgsConstructor
    public static class PoiDTO {
        private String id;
        private String name;
        private String address;
        private double distance;
        private double price;
        private double rating;
        private String category;
        private List<String> tags;
        private LocationDTO location;
        private boolean isOpenNow;
    }
}