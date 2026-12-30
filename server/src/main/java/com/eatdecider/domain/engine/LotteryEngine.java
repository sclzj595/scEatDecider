package com.eatdecider.domain.engine;

import com.eatdecider.domain.model.DecisionPool;
import com.eatdecider.domain.model.Poi;
import org.springframework.stereotype.Component;

@Component
public class LotteryEngine {

    public Poi draw(DecisionPool pool) {
        if (pool == null || pool.isEmpty()) {
            return null;
        }
        return pool.draw();
    }

    public boolean canDraw(DecisionPool pool) {
        return pool != null && !pool.isEmpty();
    }
}