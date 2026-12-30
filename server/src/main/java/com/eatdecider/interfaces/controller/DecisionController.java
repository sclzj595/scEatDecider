package com.eatdecider.interfaces.controller;

import com.eatdecider.application.service.DecisionService;
import com.eatdecider.common.ApiResponse;
import com.eatdecider.interfaces.dto.request.CreateSessionRequest;
import com.eatdecider.interfaces.dto.request.FinishSessionRequest;
import com.eatdecider.interfaces.dto.response.DrawResponse;
import com.eatdecider.interfaces.dto.response.SessionResponse;
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;
import org.springframework.web.bind.annotation.*;

@RestController
@RequestMapping("/api/v1/session")
public class DecisionController {

    private static final Logger logger = LoggerFactory.getLogger(DecisionController.class);

    private final DecisionService decisionService;

    public DecisionController(DecisionService decisionService) {
        this.decisionService = decisionService;
    }

    @PostMapping
    public ApiResponse<SessionResponse> createSession(@RequestBody CreateSessionRequest request) {
        logger.info("Create session request: location=({}, {}), category={}",
                request.getLocation().getLat(), request.getLocation().getLng(),
                request.getFilter() != null ? request.getFilter().getCategory() : null);

        SessionResponse response = decisionService.createSession(request);
        return ApiResponse.success(response);
    }

    @GetMapping("/{sessionId}/pool")
    public ApiResponse<SessionResponse> getSessionPool(@PathVariable String sessionId) {
        logger.info("Get session pool: sessionId={}", sessionId);

        SessionResponse response = decisionService.getSessionPool(sessionId);
        return ApiResponse.success(response);
    }

    @PostMapping("/{sessionId}/draw")
    public ApiResponse<DrawResponse> draw(@PathVariable String sessionId) {
        logger.info("Draw request: sessionId={}", sessionId);

        DrawResponse response = decisionService.draw(sessionId);
        return ApiResponse.success(response);
    }

    @PostMapping("/{sessionId}/redraw")
    public ApiResponse<DrawResponse> redraw(@PathVariable String sessionId) {
        logger.info("Redraw request: sessionId={}", sessionId);

        DrawResponse response = decisionService.redraw(sessionId);
        return ApiResponse.success(response);
    }

    @PostMapping("/{sessionId}/finish")
    public ApiResponse<SessionResponse> finishSession(
            @PathVariable String sessionId,
            @RequestBody FinishSessionRequest request) {
        logger.info("Finish session: sessionId={}, choice={}", sessionId, request.getId());

        SessionResponse response = decisionService.finish(sessionId, request.getId());
        return ApiResponse.success(response);
    }

    @DeleteMapping("/{sessionId}")
    public ApiResponse<Void> cancelSession(@PathVariable String sessionId) {
        logger.info("Cancel session: sessionId={}", sessionId);

        decisionService.cancel(sessionId);
        return ApiResponse.success(null);
    }
}