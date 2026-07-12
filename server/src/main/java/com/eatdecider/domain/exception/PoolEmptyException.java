package com.eatdecider.domain.exception;

public class PoolEmptyException extends RuntimeException {
    public PoolEmptyException() {
        super("Decision pool is empty");
    }

    public PoolEmptyException(String message) {
        super(message);
    }
}