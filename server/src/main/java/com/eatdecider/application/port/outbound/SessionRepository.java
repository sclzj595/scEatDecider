package com.eatdecider.application.port.outbound;

import com.eatdecider.domain.model.DecisionPool;
import com.eatdecider.domain.model.DecisionSession;

import java.util.Optional;

public interface SessionRepository {
    DecisionSession save(DecisionSession session);

    Optional<DecisionSession> findById(String sessionId);

    void delete(String sessionId);

    DecisionPool savePool(DecisionPool pool);

    Optional<DecisionPool> findPoolById(String poolId);

    void deletePool(String poolId);
}