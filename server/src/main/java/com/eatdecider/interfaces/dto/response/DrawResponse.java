package com.eatdecider.interfaces.dto.response;

import com.eatdecider.domain.model.DecisionPool;
import com.eatdecider.domain.model.Poi;

public class DrawResponse {
    private Poi poi;
    private int remainingCount;
    private int totalCount;

    public static DrawResponse from(Poi poi, DecisionPool pool) {
        DrawResponse response = new DrawResponse();
        response.setPoi(poi);
        response.setRemainingCount(pool.getRemainingCount());
        response.setTotalCount(pool.getTotalCount());
        return response;
    }

    public Poi getPoi() {
        return poi;
    }

    public void setPoi(Poi poi) {
        this.poi = poi;
    }

    public int getRemainingCount() {
        return remainingCount;
    }

    public void setRemainingCount(int remainingCount) {
        this.remainingCount = remainingCount;
    }

    public int getTotalCount() {
        return totalCount;
    }

    public void setTotalCount(int totalCount) {
        this.totalCount = totalCount;
    }
}