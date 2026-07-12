package com.eatdecider.application.service;

import com.eatdecider.domain.engine.FilterEngine;
import com.eatdecider.domain.engine.LotteryEngine;
import com.eatdecider.domain.exception.PoolEmptyException;
import com.eatdecider.domain.exception.SessionNotFoundException;
import com.eatdecider.domain.exception.SessionNotActiveException;
import com.eatdecider.domain.model.*;
import com.eatdecider.domain.repository.ISessionRepository;
import com.eatdecider.infrastructure.client.ProviderClient;
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;
import org.springframework.stereotype.Service;

import java.util.List;
import java.util.UUID;

@Service
public class DecisionService {

    private static final Logger logger = LoggerFactory.getLogger(DecisionService.class);

    private final ProviderClient providerClient;
    private final ISessionRepository sessionRepository;
    private final LotteryEngine lotteryEngine;
    private final FilterEngine filterEngine;

    public DecisionService(ProviderClient providerClient,
                          ISessionRepository sessionRepository,
                          LotteryEngine lotteryEngine,
                          FilterEngine filterEngine) {
        this.providerClient = providerClient;
        this.sessionRepository = sessionRepository;
        this.lotteryEngine = lotteryEngine;
        this.filterEngine = filterEngine;
    }

    public DecisionSession createSession(Location location, Filter filter) {
        String sessionId = UUID.randomUUID().toString().replace("-", "").substring(0, 32);
        
        logger.info("Creating session: {}", sessionId);
        
        List<Poi> rawPois = providerClient.searchPoi(location);
        List<Poi> filteredPois = filterEngine.filter(rawPois, filter);
        
        logger.info("Found {} raw POIs, {} after filtering", rawPois.size(), filteredPois.size());
        
        DecisionPool pool = new DecisionPool();
        pool.setId(sessionId);
        pool.setLocation(location);
        pool.setFilter(filter);
        pool.setCandidates(filteredPois);
        
        DecisionSession session = new DecisionSession(sessionId, location, filter);
        session.setPool(pool);
        
        sessionRepository.save(session);
        
        return session;
    }

    public Poi draw(String sessionId) {
        DecisionSession session = sessionRepository.findById(sessionId)
                .orElseThrow(() -> new SessionNotFoundException(sessionId));
        
        if (!session.isActive()) {
            throw new SessionNotActiveException(sessionId);
        }
        
        DecisionPool pool = session.getPool();
        if (pool.isEmpty()) {
            throw new PoolEmptyException();
        }
        
        Poi result = lotteryEngine.draw(pool);
        session.recordRedraw();
        sessionRepository.save(session);
        
        logger.info("Draw completed for session {}: {}", sessionId, result.getName());
        
        return result;
    }

    public Poi redraw(String sessionId) {
        return draw(sessionId);
    }

    public DecisionSession finish(String sessionId, Poi finalPoi) {
        DecisionSession session = sessionRepository.findById(sessionId)
                .orElseThrow(() -> new SessionNotFoundException(sessionId));
        
        session.finish(finalPoi);
        sessionRepository.save(session);
        
        logger.info("Session {} finished with POI: {}", sessionId, finalPoi.getName());
        
        return session;
    }

    public void cancel(String sessionId) {
        DecisionSession session = sessionRepository.findById(sessionId)
                .orElseThrow(() -> new SessionNotFoundException(sessionId));
        
        session.cancel();
        sessionRepository.save(session);
        
        logger.info("Session {} cancelled", sessionId);
    }

    public DecisionPool getPoolStatus(String sessionId) {
        DecisionSession session = sessionRepository.findById(sessionId)
                .orElseThrow(() -> new SessionNotFoundException(sessionId));
        
        return session.getPool();
    }
}