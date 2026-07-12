package com.eatdecider.domain.repository;

import com.eatdecider.domain.model.DecisionSession;

import java.util.Optional;

public interface ISessionRepository {
    DecisionSession save(DecisionSession session);
    Optional<DecisionSession> findById(String sessionId);
    void deleteById(String sessionId);
}