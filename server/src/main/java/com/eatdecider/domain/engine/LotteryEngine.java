package com.eatdecider.domain.engine;

import com.eatdecider.domain.model.DecisionPool;
import com.eatdecider.domain.model.Poi;

public class LotteryEngine {

    public Poi draw(DecisionPool pool) {
        if (pool == null) {
            throw new IllegalArgumentException("DecisionPool cannot be null");
        }
        return pool.draw();
    }

    public boolean canDraw(DecisionPool pool) {
        return pool != null && !pool.isEmpty();
    }
}