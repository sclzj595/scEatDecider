package com.eatdecider.domain.model;

import lombok.AllArgsConstructor;
import lombok.Builder;
import lombok.Data;
import lombok.NoArgsConstructor;

@Data
@Builder
@NoArgsConstructor
@AllArgsConstructor
public class Filter {
    private double maxDistance;
    private double maxPrice;
    private String category;
    private boolean onlyOpenNow;

    public static Filter createDefault() {
        return Filter.builder()
                .maxDistance(0)
                .maxPrice(0)
                .category("")
                .onlyOpenNow(false)
                .build();
    }
}