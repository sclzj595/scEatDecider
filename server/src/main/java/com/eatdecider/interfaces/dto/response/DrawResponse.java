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
public class DrawResponse {
    private PoiDTO poi;
    private int remainingCount;
    private int drawCount;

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
        private SessionResponse.LocationDTO location;
    }
}