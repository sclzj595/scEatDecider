package com.eatdecider.infrastructure.provider;

import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;

import static org.junit.jupiter.api.Assertions.*;

class CircuitBreakerTest {

    private CircuitBreaker circuitBreaker;

    @BeforeEach
    void setUp() {
        circuitBreaker = new CircuitBreaker(3, 1000);
    }

    @Test
    void allowRequest_shouldReturnTrue_whenClosed() {
        assertTrue(circuitBreaker.allowRequest());
    }

    @Test
    void allowRequest_shouldOpenAfterThresholdFailures() {
        circuitBreaker.recordFailure();
        circuitBreaker.recordFailure();
        circuitBreaker.recordFailure();
        
        assertFalse(circuitBreaker.allowRequest());
    }

    @Test
    void allowRequest_shouldStayOpen_untilTimeout() throws InterruptedException {
        circuitBreaker.recordFailure();
        circuitBreaker.recordFailure();
        circuitBreaker.recordFailure();
        
        assertFalse(circuitBreaker.allowRequest());
        
        Thread.sleep(1100);
        
        assertTrue(circuitBreaker.allowRequest());
    }

    @Test
    void recordSuccess_shouldResetToClosed() {
        circuitBreaker.recordFailure();
        circuitBreaker.recordFailure();
        circuitBreaker.recordFailure();
        
        circuitBreaker.recordSuccess();
        
        assertEquals(0, circuitBreaker.getFailureCount());
        assertTrue(circuitBreaker.allowRequest());
    }

    @Test
    void getState_shouldReflectStateChanges() {
        assertEquals(CircuitBreaker.State.CLOSED, circuitBreaker.getState());
        
        circuitBreaker.recordFailure();
        circuitBreaker.recordFailure();
        circuitBreaker.recordFailure();
        
        assertEquals(CircuitBreaker.State.OPEN, circuitBreaker.getState());
        
        circuitBreaker.recordSuccess();
        
        assertEquals(CircuitBreaker.State.CLOSED, circuitBreaker.getState());
    }
}