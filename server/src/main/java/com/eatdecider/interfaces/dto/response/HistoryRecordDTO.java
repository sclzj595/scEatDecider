package com.eatdecider.interfaces.dto.response;

import lombok.AllArgsConstructor;
import lombok.Builder;
import lombok.Data;
import lombok.NoArgsConstructor;

import java.time.LocalDateTime;
import java.util.List;

@Data
@Builder
@NoArgsConstructor
@AllArgsConstructor
public class HistoryRecordDTO {
    private String id;
    private String sessionId;
    private String poiId;
    private String poiName;
    private String poiCategory;
    private String chooseTime;
    private String createTime;
    private List<String> tags;
    private Double rating;
    private Double distance;
    private Double price;
    private String feedback;
}