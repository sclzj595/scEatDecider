package com.eatdecider.domain.exception;

public class PoolEmptyException extends DomainException {
    public PoolEmptyException() {
        super(1003, "决策池已空");
    }

    public PoolEmptyException(String message) {
        super(1003, message);
    }
}