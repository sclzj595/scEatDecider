package com.eatdecider.domain.model;

import lombok.AllArgsConstructor;
import lombok.Builder;
import lombok.Data;
import lombok.NoArgsConstructor;

import java.util.List;

@Data
@Builder
@NoArgsConstructor
@AllArgsConstructor
public class Poi {
    private String id;
    private String name;
    private String address;
    private double distance;
    private double price;
    private double rating;
    private String category;
    private List<String> tags;
    private Location location;
    @Builder.Default
    private boolean isOpenNow = true;
}