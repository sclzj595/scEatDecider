package com.eatdecider.interfaces.dto.request;

import javax.validation.Valid;
import javax.validation.constraints.NotNull;
import lombok.AllArgsConstructor;
import lombok.Data;
import lombok.NoArgsConstructor;

@Data
@NoArgsConstructor
@AllArgsConstructor
public class CreateSessionRequest {
    @NotNull(message = "位置信息不能为空")
    @Valid
    private LocationDTO location;
    private FilterDTO filter;

    @Data
    @NoArgsConstructor
    @AllArgsConstructor
    public static class LocationDTO {
        @NotNull(message = "纬度不能为空")
        private Double lat;
        @NotNull(message = "经度不能为空")
        private Double lng;
        private String address;
    }

    @Data
    @NoArgsConstructor
    @AllArgsConstructor
    public static class FilterDTO {
        private Double maxDistance;
        private Double maxPrice;
        private Double maxBudget;
        private String category;
        
        public Double getMaxPrice() {
            return maxPrice != null ? maxPrice : maxBudget;
        }
    }
}