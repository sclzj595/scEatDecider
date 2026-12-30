package com.eatdecider.domain.model;

import lombok.Builder;
import lombok.Data;

import java.time.LocalDateTime;
import java.util.List;

@Data
@Builder
public class HistoryRecord {
    private String id;
    private String sessionId;
    private String poiId;
    private String poiName;
    private String poiCategory;
    private LocalDateTime chooseTime;
    private LocalDateTime createTime;
    private List<String> tags;
    private Double rating;
    private Double distance;
    private Double price;
    private Feedback feedback;

    public void submitFeedback(Feedback feedback) {
        this.feedback = feedback;
    }
}