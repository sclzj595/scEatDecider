package com.eatdecider.domain.exception;

public class DomainException extends RuntimeException {
    private final int errorCode;

    public DomainException(int errorCode, String message) {
        super(message);
        this.errorCode = errorCode;
    }

    public DomainException(int errorCode, String message, Throwable cause) {
        super(message, cause);
        this.errorCode = errorCode;
    }

    public int getErrorCode() {
        return errorCode;
    }
}