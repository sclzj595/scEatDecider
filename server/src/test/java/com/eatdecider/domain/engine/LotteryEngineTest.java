package com.eatdecider.domain.engine;

import com.eatdecider.domain.model.DecisionPool;
import com.eatdecider.domain.model.Filter;
import com.eatdecider.domain.model.Location;
import com.eatdecider.domain.model.Poi;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;

import java.util.ArrayList;
import java.util.List;

import static org.junit.jupiter.api.Assertions.*;

class LotteryEngineTest {

    private LotteryEngine lotteryEngine;

    @BeforeEach
    void setUp() {
        lotteryEngine = new LotteryEngine();
    }

    @Test
    void draw_shouldReturnPoi_whenPoolIsNotEmpty() {
        DecisionPool pool = createPoolWithCandidates(5);
        
        Poi result = lotteryEngine.draw(pool);
        
        assertNotNull(result);
        assertEquals(4, pool.getRemainingCount());
        assertEquals(1, pool.getTotalCount() - pool.getRemainingCount());
    }

    @Test
    void draw_shouldReturnNull_whenPoolIsEmpty() {
        DecisionPool pool = createPoolWithCandidates(0);
        
        Poi result = lotteryEngine.draw(pool);
        
        assertNull(result);
    }

    @Test
    void draw_shouldDrawAllPoisEventually() {
        DecisionPool pool = createPoolWithCandidates(5);
        
        List<String> drawnIds = new ArrayList<>();
        for (int i = 0; i < 5; i++) {
            Poi result = lotteryEngine.draw(pool);
            drawnIds.add(result.getId());
        }
        
        assertEquals(5, drawnIds.size());
        assertTrue(drawnIds.stream().distinct().count() == 5);
        assertEquals(0, pool.getRemainingCount());
    }

    private DecisionPool createPoolWithCandidates(int count) {
        DecisionPool pool = DecisionPool.builder()
                .id("test-pool")
                .location(new Location(39.9042, 116.4074))
                .filter(Filter.createDefault())
                .build();
        
        for (int i = 0; i < count; i++) {
            Poi poi = Poi.builder()
                    .id("poi-" + i)
                    .name("Test Restaurant " + i)
                    .category("中餐")
                    .location(new Location(39.9042, 116.4074))
                    .build();
            pool.addCandidate(poi);
        }
        
        return pool;
    }
}