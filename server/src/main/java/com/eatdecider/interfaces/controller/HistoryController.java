package com.eatdecider.interfaces.controller;

import com.eatdecider.application.service.HistoryService;
import com.eatdecider.common.ApiResponse;
import com.eatdecider.interfaces.dto.request.FeedbackRequest;
import com.eatdecider.interfaces.dto.response.HistoryRecordDTO;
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
    public ApiResponse<List<HistoryRecordDTO>> getHistory() {
        logger.info("Get history request");

        List<HistoryRecordDTO> records = historyService.getHistory("default");
        return ApiResponse.success(records);
    }

    @PostMapping("/feedback")
    public ApiResponse<Void> submitFeedback(@RequestBody FeedbackRequest request) {
        logger.info("Submit feedback: recordId={}, feedback={}", request.getRecordId(), request.getFeedback());

        historyService.submitFeedback(request.getRecordId(), request.getFeedback());
        return ApiResponse.success(null);
    }

    @DeleteMapping
    public ApiResponse<Void> clearHistory() {
        logger.info("Clear history request");

        historyService.clearHistory("default");
        return ApiResponse.success(null);
    }
}