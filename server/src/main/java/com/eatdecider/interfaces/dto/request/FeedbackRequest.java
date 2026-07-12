package com.eatdecider.interfaces.dto.request;

public class FeedbackRequest {
    private Long recordId;
    private String feedback;

    public Long getRecordId() {
        return recordId;
    }

    public void setRecordId(Long recordId) {
        this.recordId = recordId;
    }

    public String getFeedback() {
        return feedback;
    }

    public void setFeedback(String feedback) {
        this.feedback = feedback;
    }
}