package com.eatdecider.domain.exception;

public class SessionNotFoundException extends DomainException {
    public SessionNotFoundException(String sessionId) {
        super(1002, "会话不存在: " + sessionId);
    }
}