package com.eatdecider.domain.model;

import lombok.Builder;
import lombok.Data;

import java.time.LocalDateTime;

@Data
@Builder
public class DecisionSession {
    private String sessionId;
    private Location location;
    private Filter filter;
    @Builder.Default
    private int drawCount = 0;
    private Poi finalPoi;
    private SessionStatus status;
    private LocalDateTime startTime;
    private LocalDateTime endTime;

    public static DecisionSession create(String sessionId, Location location, Filter filter) {
        return DecisionSession.builder()
                .sessionId(sessionId)
                .location(location)
                .filter(filter)
                .drawCount(0)
                .status(SessionStatus.ACTIVE)
                .startTime(LocalDateTime.now())
                .build();
    }

    public void recordDraw() {
        this.drawCount++;
    }

    public void finish(Poi poi) {
        this.finalPoi = poi;
        this.status = SessionStatus.FINISHED;
        this.endTime = LocalDateTime.now();
    }

    public void cancel() {
        this.status = SessionStatus.CANCELLED;
        this.endTime = LocalDateTime.now();
    }

    public boolean isActive() {
        return SessionStatus.ACTIVE.equals(status);
    }
}