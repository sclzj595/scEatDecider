package com.eatdecider.domain.model;

import org.junit.jupiter.api.Test;

import static org.junit.jupiter.api.Assertions.*;

class DecisionSessionTest {

    @Test
    void create_shouldCreateActiveSession() {
        Location location = new Location(39.9042, 116.4074);
        Filter filter = Filter.createDefault();
        
        DecisionSession session = DecisionSession.create("test-session", location, filter);
        
        assertNotNull(session);
        assertEquals("test-session", session.getSessionId());
        assertEquals(location, session.getLocation());
        assertEquals(filter, session.getFilter());
        assertEquals(0, session.getDrawCount());
        assertTrue(session.isActive());
        assertEquals(SessionStatus.ACTIVE, session.getStatus());
        assertNotNull(session.getStartTime());
        assertNull(session.getEndTime());
    }

    @Test
    void recordDraw_shouldIncrementDrawCount() {
        DecisionSession session = createTestSession();
        
        session.recordDraw();
        assertEquals(1, session.getDrawCount());
        
        session.recordDraw();
        assertEquals(2, session.getDrawCount());
    }

    @Test
    void finish_shouldSetFinishedStatus() {
        DecisionSession session = createTestSession();
        Poi poi = Poi.builder().id("poi-1").name("Test").build();
        
        session.finish(poi);
        
        assertEquals(SessionStatus.FINISHED, session.getStatus());
        assertFalse(session.isActive());
        assertNotNull(session.getEndTime());
        assertEquals(poi, session.getFinalPoi());
    }

    @Test
    void cancel_shouldSetCancelledStatus() {
        DecisionSession session = createTestSession();
        
        session.cancel();
        
        assertEquals(SessionStatus.CANCELLED, session.getStatus());
        assertFalse(session.isActive());
        assertNotNull(session.getEndTime());
    }

    @Test
    void isActive_shouldReturnFalse_whenFinished() {
        DecisionSession session = createTestSession();
        session.finish(Poi.builder().id("poi-1").build());
        
        assertFalse(session.isActive());
    }

    @Test
    void isActive_shouldReturnFalse_whenCancelled() {
        DecisionSession session = createTestSession();
        session.cancel();
        
        assertFalse(session.isActive());
    }

    private DecisionSession createTestSession() {
        return DecisionSession.create("test-session", 
                new Location(39.9042, 116.4074), 
                Filter.createDefault());
    }
}