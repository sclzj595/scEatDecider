package com.eatdecider.interfaces.controller;

import com.eatdecider.application.service.DecisionService;
import com.eatdecider.application.service.HistoryService;
import com.eatdecider.domain.exception.PoolEmptyException;
import com.eatdecider.domain.exception.SessionNotFoundException;
import com.eatdecider.domain.exception.SessionNotActiveException;
import com.eatdecider.domain.model.DecisionPool;
import com.eatdecider.domain.model.DecisionSession;
import com.eatdecider.domain.model.Filter;
import com.eatdecider.domain.model.Location;
import com.eatdecider.domain.model.Poi;
import com.eatdecider.interfaces.dto.request.CreateSessionRequest;
import com.eatdecider.interfaces.dto.response.ApiResponse;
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
    private final HistoryService historyService;

    public DecisionController(DecisionService decisionService, HistoryService historyService) {
        this.decisionService = decisionService;
        this.historyService = historyService;
    }

    @PostMapping
    public ApiResponse<SessionResponse> createSession(@RequestBody CreateSessionRequest request) {
        logger.info("Create session request: lat={}, lng={}", request.getLat(), request.getLng());
        
        Location location = new Location(request.getLat(), request.getLng());
        Filter filter = new Filter(request.getMaxDistance(), request.getMaxPrice(), request.getCategory(), false);
        
        DecisionSession session = decisionService.createSession(location, filter);
        
        return ApiResponse.success(SessionResponse.from(session));
    }

    @GetMapping("/{id}/pool")
    public ApiResponse<DecisionPool> getPoolStatus(@PathVariable("id") String sessionId) {
        DecisionPool pool = decisionService.getPoolStatus(sessionId);
        return ApiResponse.success(pool);
    }

    @PostMapping("/{id}/draw")
    public ApiResponse<DrawResponse> draw(@PathVariable("id") String sessionId) {
        logger.info("Draw request for session: {}", sessionId);
        
        Poi poi = decisionService.draw(sessionId);
        DecisionPool pool = decisionService.getPoolStatus(sessionId);
        
        return ApiResponse.success(DrawResponse.from(poi, pool));
    }

    @PostMapping("/{id}/redraw")
    public ApiResponse<DrawResponse> redraw(@PathVariable("id") String sessionId) {
        logger.info("Redraw request for session: {}", sessionId);
        
        Poi poi = decisionService.redraw(sessionId);
        DecisionPool pool = decisionService.getPoolStatus(sessionId);
        
        return ApiResponse.success(DrawResponse.from(poi, pool));
    }

    @PostMapping("/{id}/finish")
    public ApiResponse<SessionResponse> finish(@PathVariable("id") String sessionId, @RequestBody Poi finalPoi) {
        logger.info("Finish request for session: {}", sessionId);
        
        DecisionSession session = decisionService.finish(sessionId, finalPoi);
        historyService.save(sessionId, finalPoi);
        
        return ApiResponse.success(SessionResponse.from(session));
    }

    @DeleteMapping("/{id}")
    public ApiResponse<Void> cancel(@PathVariable("id") String sessionId) {
        logger.info("Cancel request for session: {}", sessionId);
        
        decisionService.cancel(sessionId);
        
        return ApiResponse.success();
    }

    @ExceptionHandler(SessionNotFoundException.class)
    public ApiResponse<Void> handleSessionNotFound(SessionNotFoundException e) {
        return ApiResponse.error(1002, e.getMessage());
    }

    @ExceptionHandler(SessionNotActiveException.class)
    public ApiResponse<Void> handleSessionNotActive(SessionNotActiveException e) {
        return ApiResponse.error(1002, e.getMessage());
    }

    @ExceptionHandler(PoolEmptyException.class)
    public ApiResponse<Void> handlePoolEmpty(PoolEmptyException e) {
        return ApiResponse.error(1003, e.getMessage());
    }
}