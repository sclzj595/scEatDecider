package com.eatdecider.domain.engine;

import com.eatdecider.domain.model.Filter;
import com.eatdecider.domain.model.Location;
import com.eatdecider.domain.model.Poi;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;

import java.util.ArrayList;
import java.util.List;

import static org.junit.jupiter.api.Assertions.*;

class FilterEngineTest {

    private FilterEngine filterEngine;

    @BeforeEach
    void setUp() {
        filterEngine = new FilterEngine();
    }

    @Test
    void filter_shouldFilterByDistance() {
        List<Poi> pois = createTestPois();
        
        Filter filter = Filter.builder()
                .maxDistance(500)
                .build();
        
        List<Poi> result = filterEngine.filter(pois, filter);
        
        assertEquals(2, result.size());
        assertTrue(result.stream().allMatch(p -> p.getDistance() <= 500));
    }

    @Test
    void filter_shouldFilterByPrice() {
        List<Poi> pois = createTestPois();
        
        Filter filter = Filter.builder()
                .maxPrice(50)
                .build();
        
        List<Poi> result = filterEngine.filter(pois, filter);
        
        assertEquals(2, result.size());
        assertTrue(result.stream().allMatch(p -> p.getPrice() <= 50));
    }

    @Test
    void filter_shouldFilterByCategory() {
        List<Poi> pois = createTestPois();
        
        Filter filter = Filter.builder()
                .category("中餐")
                .build();
        
        List<Poi> result = filterEngine.filter(pois, filter);
        
        assertEquals(2, result.size());
        assertTrue(result.stream().allMatch(p -> "中餐".equals(p.getCategory())));
    }

    @Test
    void filter_shouldCombineFilters() {
        List<Poi> pois = createTestPois();
        
        Filter filter = Filter.builder()
                .maxDistance(1000)
                .maxPrice(50)
                .category("中餐")
                .build();
        
        List<Poi> result = filterEngine.filter(pois, filter);
        
        assertEquals(1, result.size());
        Poi poi = result.get(0);
        assertEquals("中餐", poi.getCategory());
        assertTrue(poi.getDistance() <= 1000);
        assertTrue(poi.getPrice() <= 50);
    }

    @Test
    void filter_shouldReturnEmpty_whenNoMatches() {
        List<Poi> pois = createTestPois();
        
        Filter filter = Filter.builder()
                .category("西餐")
                .maxPrice(10)
                .build();
        
        List<Poi> result = filterEngine.filter(pois, filter);
        
        assertEquals(0, result.size());
    }

    private List<Poi> createTestPois() {
        List<Poi> pois = new ArrayList<>();
        
        pois.add(Poi.builder()
                .id("poi-1")
                .name("川菜馆")
                .category("中餐")
                .distance(300.0)
                .price(45.0)
                .location(new Location(39.9042, 116.4074))
                .build());
        
        pois.add(Poi.builder()
                .id("poi-2")
                .name("日料店")
                .category("日料")
                .distance(600.0)
                .price(80.0)
                .location(new Location(39.9050, 116.4080))
                .build());
        
        pois.add(Poi.builder()
                .id("poi-3")
                .name("粤菜餐厅")
                .category("中餐")
                .distance(800.0)
                .price(65.0)
                .location(new Location(39.9030, 116.4060))
                .build());
        
        pois.add(Poi.builder()
                .id("poi-4")
                .name("奶茶店")
                .category("奶茶")
                .distance(200.0)
                .price(15.0)
                .location(new Location(39.9045, 116.4070))
                .build());
        
        return pois;
    }
}