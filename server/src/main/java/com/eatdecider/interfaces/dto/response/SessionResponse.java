package com.eatdecider.interfaces.dto.response;

import com.eatdecider.domain.model.DecisionSession;

public class SessionResponse {
    private String sessionId;
    private int totalCount;
    private int remainingCount;

    public static SessionResponse from(DecisionSession session) {
        SessionResponse response = new SessionResponse();
        response.setSessionId(session.getSessionId());
        response.setTotalCount(session.getPool().getTotalCount());
        response.setRemainingCount(session.getPool().getRemainingCount());
        return response;
    }

    public String getSessionId() {
        return sessionId;
    }

    public void setSessionId(String sessionId) {
        this.sessionId = sessionId;
    }

    public int getTotalCount() {
        return totalCount;
    }

    public void setTotalCount(int totalCount) {
        this.totalCount = totalCount;
    }

    public int getRemainingCount() {
        return remainingCount;
    }

    public void setRemainingCount(int remainingCount) {
        this.remainingCount = remainingCount;
    }
}