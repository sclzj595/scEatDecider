package com.eatdecider.common;

public enum ErrorCode {
    SUCCESS(0, "success"),
    PARAM_ERROR(1001, "参数错误"),
    RESOURCE_NOT_FOUND(1002, "资源不存在"),
    POOL_EMPTY(1003, "决策池已空"),
    RATE_LIMIT_EXCEEDED(1004, "请求过于频繁"),
    PROVIDER_UNAVAILABLE(2001, "Provider 不可用"),
    LOCATION_FAILED(2002, "定位失败"),
    SYSTEM_ERROR(5000, "系统内部错误");

    private final int code;
    private final String message;

    ErrorCode(int code, String message) {
        this.code = code;
        this.message = message;
    }

    public int getCode() {
        return code;
    }

    public String getMessage() {
        return message;
    }
}