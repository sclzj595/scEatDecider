package com.eatdecider.interfaces.controller;

import com.eatdecider.application.service.HistoryService;
import com.eatdecider.domain.model.Feedback;
import com.eatdecider.domain.model.HistoryRecord;
import com.eatdecider.interfaces.dto.request.FeedbackRequest;
import com.eatdecider.interfaces.dto.response.ApiResponse;
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;
import org.springframework.web.bind.annotation.*;

import java.util.List;

@RestController
@RequestMapping("/api/v1/history")
public class HistoryController {

    private static final Logger logger = LoggerFactory.getLogger(HistoryController.class);

    private final HistoryService historyService;

    public HistoryController(HistoryService historyService) {
        this.historyService = historyService;
    }

    @GetMapping
    public ApiResponse<List<HistoryRecord>> getHistory() {
        List<HistoryRecord> history = historyService.getHistory();
        return ApiResponse.success(history);
    }

    @PostMapping("/feedback")
    public ApiResponse<Void> submitFeedback(@RequestBody FeedbackRequest request) {
        logger.info("Submit feedback for record {}: {}", request.getRecordId(), request.getFeedback());
        
        Feedback feedback = Feedback.valueOf(request.getFeedback().toUpperCase());
        historyService.submitFeedback(request.getRecordId(), feedback);
        
        return ApiResponse.success();
    }

    @DeleteMapping
    public ApiResponse<Void> clearHistory() {
        logger.info("Clear history request");
        historyService.clearHistory();
        return ApiResponse.success();
    }
}