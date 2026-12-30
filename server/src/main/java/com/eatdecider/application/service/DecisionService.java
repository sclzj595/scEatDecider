package com.eatdecider.application.service;

import com.eatdecider.application.port.outbound.HistoryRepository;
import com.eatdecider.application.port.outbound.PoiProviderClient;
import com.eatdecider.application.port.outbound.SessionRepository;
import com.eatdecider.domain.engine.FilterEngine;
import com.eatdecider.domain.engine.LotteryEngine;
import com.eatdecider.domain.exception.PoolEmptyException;
import com.eatdecider.domain.exception.SessionNotFoundException;
import com.eatdecider.domain.model.*;
import com.eatdecider.infrastructure.cache.CacheService;
import com.eatdecider.interfaces.dto.request.CreateSessionRequest;
import com.eatdecider.interfaces.dto.response.DrawResponse;
import com.eatdecider.interfaces.dto.response.SessionResponse;
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.time.LocalDateTime;
import java.util.List;
import java.util.UUID;

@Service
public class DecisionService {

    private static final Logger logger = LoggerFactory.getLogger(DecisionService.class);

    private final SessionRepository sessionRepository;
    private final HistoryRepository historyRepository;
    private final PoiProviderClient poiProviderClient;
    private final LotteryEngine lotteryEngine;
    private final FilterEngine filterEngine;
    private final CacheService cacheService;

    public DecisionService(SessionRepository sessionRepository,
                           HistoryRepository historyRepository,
                           PoiProviderClient poiProviderClient,
                           LotteryEngine lotteryEngine,
                           FilterEngine filterEngine,
                           CacheService cacheService) {
        this.sessionRepository = sessionRepository;
        this.historyRepository = historyRepository;
        this.poiProviderClient = poiProviderClient;
        this.lotteryEngine = lotteryEngine;
        this.filterEngine = filterEngine;
        this.cacheService = cacheService;
    }

    @Transactional
    public SessionResponse createSession(CreateSessionRequest request) {
        Location location = new Location(
                request.getLocation().getLat(),
                request.getLocation().getLng()
        );

        Filter filter = Filter.createDefault();
        if (request.getFilter() != null) {
            String category = request.getFilter().getCategory();
            logger.info("Received filter: maxDistance={}, maxPrice={}, category='{}'",
                    request.getFilter().getMaxDistance(),
                    request.getFilter().getMaxPrice(),
                    category);
            filter = Filter.builder()
                    .maxDistance(request.getFilter().getMaxDistance() != null ? request.getFilter().getMaxDistance() : 0)
                    .maxPrice(request.getFilter().getMaxPrice() != null ? request.getFilter().getMaxPrice() : 0)
                    .category(category != null ? category : "")
                    .onlyOpenNow(false)
                    .build();
        }

        String sessionId = UUID.randomUUID().toString();
        DecisionSession session = DecisionSession.create(sessionId, location, filter);

        String poiCacheKey = cacheService.buildPoiKey(location.getLat(), location.getLng(), 
                filter.getMaxDistance(), filter.getCategory());
        
        List<Poi> pois = cacheService.getPoiList(poiCacheKey)
                .orElseGet(() -> {
                    List<Poi> fetched = poiProviderClient.search(location, filter);
                    cacheService.setPoiList(poiCacheKey, fetched);
                    return fetched;
                });
        
        List<Poi> filteredPois = filterEngine.filter(pois, filter);

        DecisionPool pool = DecisionPool.builder()
                .id(sessionId)
                .location(location)
                .filter(filter)
                .build();
        pool.addCandidates(filteredPois);

        sessionRepository.save(session);
        sessionRepository.savePool(pool);
        
        cacheService.setSession(sessionId, session);
        cacheService.setPool(sessionId, pool);

        logger.info("Session created: sessionId={}, poolSize={}", sessionId, pool.getRemainingCount());

        return toSessionResponse(session, pool);
    }

    public SessionResponse getSession(String sessionId) {
        DecisionSession session = cacheService.getSession(sessionId)
                .orElseGet(() -> sessionRepository.findById(sessionId)
                        .orElseThrow(() -> new SessionNotFoundException(sessionId)));

        DecisionPool pool = cacheService.getPool(sessionId)
                .orElseGet(() -> sessionRepository.findPoolById(sessionId)
                        .orElseThrow(() -> new SessionNotFoundException(sessionId)));

        return toSessionResponse(session, pool);
    }

    public SessionResponse getSessionPool(String sessionId) {
        return getSession(sessionId);
    }

    @Transactional
    public DrawResponse draw(String sessionId) {
        DecisionSession session = sessionRepository.findById(sessionId)
                .orElseThrow(() -> new SessionNotFoundException(sessionId));

        if (!session.isActive()) {
            throw new DomainException(1002, "会话已结束");
        }

        DecisionPool pool = sessionRepository.findPoolById(sessionId)
                .orElseThrow(() -> new SessionNotFoundException(sessionId));

        if (pool.isEmpty()) {
            throw new PoolEmptyException();
        }

        Poi poi = lotteryEngine.draw(pool);
        session.recordDraw();

        sessionRepository.save(session);
        sessionRepository.savePool(pool);
        
        cacheService.setSession(sessionId, session);
        cacheService.setPool(sessionId, pool);

        logger.info("Draw completed: sessionId={}, poiId={}, remaining={}",
                sessionId, poi.getId(), pool.getRemainingCount());

        return toDrawResponse(poi, pool, session.getDrawCount());
    }

    @Transactional
    public DrawResponse redraw(String sessionId) {
        return draw(sessionId);
    }

    @Transactional
    public SessionResponse finish(String sessionId, String poiId) {
        DecisionSession session = sessionRepository.findById(sessionId)
                .orElseThrow(() -> new SessionNotFoundException(sessionId));

        if (!session.isActive()) {
            throw new DomainException(1002, "会话已结束");
        }

        DecisionPool pool = sessionRepository.findPoolById(sessionId)
                .orElseThrow(() -> new SessionNotFoundException(sessionId));

        Poi finalPoi = pool.getDrawnPoi(poiId);
        if (finalPoi == null) {
            finalPoi = Poi.builder().id(poiId).build();
        }

        session.finish(finalPoi);
        sessionRepository.save(session);
        cacheService.setSession(sessionId, session);

        HistoryRecord historyRecord = HistoryRecord.builder()
                .id(UUID.randomUUID().toString())
                .sessionId(sessionId)
                .poiId(finalPoi.getId())
                .poiName(finalPoi.getName())
                .poiCategory(finalPoi.getCategory())
                .chooseTime(LocalDateTime.now())
                .createTime(LocalDateTime.now())
                .tags(finalPoi.getTags())
                .rating(finalPoi.getRating())
                .distance(finalPoi.getDistance())
                .price(finalPoi.getPrice())
                .build();

        historyRepository.save(historyRecord);

        logger.info("Session finished: sessionId={}, poiId={}", sessionId, poiId);

        return toSessionResponse(session, pool);
    }

    @Transactional
    public void cancel(String sessionId) {
        DecisionSession session = sessionRepository.findById(sessionId)
                .orElseThrow(() -> new SessionNotFoundException(sessionId));

        session.cancel();
        sessionRepository.save(session);

        logger.info("Session cancelled: sessionId={}", sessionId);
    }

    @Transactional
    public void delete(String sessionId) {
        sessionRepository.delete(sessionId);
        cacheService.deleteSession(sessionId);
        cacheService.deletePool(sessionId);
        logger.info("Session deleted: sessionId={}", sessionId);
    }

    private SessionResponse toSessionResponse(DecisionSession session, DecisionPool pool) {
        List<SessionResponse.PoiDTO> poiDTOs = pool.getCandidates().stream()
                .map(this::toPoiDTO)
                .collect(java.util.stream.Collectors.toList());
        
        List<SessionResponse.PoiDTO> remainingPoiDTOs = pool.getRemainingCandidates().stream()
                .map(this::toPoiDTO)
                .collect(java.util.stream.Collectors.toList());
        
        return SessionResponse.builder()
                .sessionId(session.getSessionId())
                .location(new SessionResponse.LocationDTO(session.getLocation().getLat(), session.getLocation().getLng(), ""))
                .filter(new SessionResponse.FilterDTO(
                        session.getFilter().getMaxDistance(),
                        session.getFilter().getMaxPrice(),
                        session.getFilter().getCategory(),
                        session.getFilter().isOnlyOpenNow()
                ))
                .remainingCount(pool.getRemainingCount())
                .drawCount(session.getDrawCount())
                .status(session.getStatus().name())
                .pois(poiDTOs)
                .remainingPois(remainingPoiDTOs)
                .build();
    }

    private SessionResponse.PoiDTO toPoiDTO(Poi poi) {
        return SessionResponse.PoiDTO.builder()
                .id(poi.getId())
                .name(poi.getName())
                .address(poi.getAddress())
                .distance(poi.getDistance())
                .price(poi.getPrice())
                .rating(poi.getRating())
                .category(poi.getCategory())
                .tags(poi.getTags())
                .location(new SessionResponse.LocationDTO(poi.getLocation().getLat(), poi.getLocation().getLng(), ""))
                .isOpenNow(poi.isOpenNow())
                .build();
    }

    private DrawResponse toDrawResponse(Poi poi, DecisionPool pool, int drawCount) {
        return DrawResponse.builder()
                .poi(DrawResponse.PoiDTO.builder()
                        .id(poi.getId())
                        .name(poi.getName())
                        .address(poi.getAddress())
                        .distance(poi.getDistance())
                        .price(poi.getPrice())
                        .rating(poi.getRating())
                        .category(poi.getCategory())
                        .tags(poi.getTags())
                        .location(new SessionResponse.LocationDTO(poi.getLocation().getLat(), poi.getLocation().getLng(), ""))
                        .build())
                .remainingCount(pool.getRemainingCount())
                .drawCount(drawCount)
                .build();
    }

    private static class DomainException extends com.eatdecider.domain.exception.DomainException {
        public DomainException(int errorCode, String message) {
            super(errorCode, message);
        }
    }
}