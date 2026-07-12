package com.eatdecider.domain.model;

import java.time.LocalDateTime;

public class DecisionSession {
    private String sessionId;
    private Location location;
    private Filter filter;
    private LocalDateTime startTime;
    private LocalDateTime endTime;
    private int drawCount;
    private Poi finalPoi;
    private SessionStatus status;
    private DecisionPool pool;

    public DecisionSession() {
        this.startTime = LocalDateTime.now();
        this.status = SessionStatus.ACTIVE;
        this.drawCount = 0;
    }

    public DecisionSession(String sessionId, Location location, Filter filter) {
        this.sessionId = sessionId;
        this.location = location;
        this.filter = filter;
        this.startTime = LocalDateTime.now();
        this.status = SessionStatus.ACTIVE;
        this.drawCount = 0;
    }

    public void finish(Poi finalPoi) {
        this.finalPoi = finalPoi;
        this.endTime = LocalDateTime.now();
        this.status = SessionStatus.FINISHED;
        this.drawCount++;
    }

    public void recordRedraw() {
        this.drawCount++;
    }

    public void cancel() {
        this.endTime = LocalDateTime.now();
        this.status = SessionStatus.CANCELLED;
    }

    public void start() {
        this.startTime = LocalDateTime.now();
        this.status = SessionStatus.ACTIVE;
    }

    public boolean isActive() {
        return status == SessionStatus.ACTIVE;
    }

    public String getSessionId() {
        return sessionId;
    }

    public void setSessionId(String sessionId) {
        this.sessionId = sessionId;
    }

    public Location getLocation() {
        return location;
    }

    public void setLocation(Location location) {
        this.location = location;
    }

    public Filter getFilter() {
        return filter;
    }

    public void setFilter(Filter filter) {
        this.filter = filter;
    }

    public LocalDateTime getStartTime() {
        return startTime;
    }

    public void setStartTime(LocalDateTime startTime) {
        this.startTime = startTime;
    }

    public LocalDateTime getEndTime() {
        return endTime;
    }

    public void setEndTime(LocalDateTime endTime) {
        this.endTime = endTime;
    }

    public int getDrawCount() {
        return drawCount;
    }

    public void setDrawCount(int drawCount) {
        this.drawCount = drawCount;
    }

    public Poi getFinalPoi() {
        return finalPoi;
    }

    public void setFinalPoi(Poi finalPoi) {
        this.finalPoi = finalPoi;
    }

    public SessionStatus getStatus() {
        return status;
    }

    public void setStatus(SessionStatus status) {
        this.status = status;
    }

    public DecisionPool getPool() {
        return pool;
    }

    public void setPool(DecisionPool pool) {
        this.pool = pool;
    }
}