package com.eatdecider.interfaces.dto.request;

import javax.validation.constraints.NotBlank;
import javax.validation.constraints.NotNull;
import lombok.AllArgsConstructor;
import lombok.Data;
import lombok.NoArgsConstructor;

@Data
@NoArgsConstructor
@AllArgsConstructor
public class FeedbackRequest {
    @NotBlank(message = "记录ID不能为空")
    private String recordId;
    private String historyId;
    @NotNull(message = "反馈类型不能为空")
    private String feedback;
    private Integer feedbackValue;
    
    public String getRecordId() {
        return recordId != null ? recordId : historyId;
    }
    
    public String getFeedback() {
        if (feedback != null) {
            return feedback;
        }
        if (feedbackValue != null) {
            switch (feedbackValue) {
                case 1: return "SATISFIED";
                case 2: return "NEUTRAL";
                case 3: return "UNSATISFIED";
                default: return "NEUTRAL";
            }
        }
        return null;
    }
}