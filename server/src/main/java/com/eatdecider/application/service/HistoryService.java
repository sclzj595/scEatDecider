package com.eatdecider.application.service;

import com.eatdecider.domain.model.Feedback;
import com.eatdecider.domain.model.HistoryRecord;
import com.eatdecider.domain.model.Poi;
import com.eatdecider.domain.repository.IHistoryRepository;
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;
import org.springframework.stereotype.Service;

import java.util.List;

@Service
public class HistoryService {

    private static final Logger logger = LoggerFactory.getLogger(HistoryService.class);

    private static final int MAX_HISTORY = 20;

    private final IHistoryRepository historyRepository;

    public HistoryService(IHistoryRepository historyRepository) {
        this.historyRepository = historyRepository;
    }

    public HistoryRecord save(String sessionId, Poi poi) {
        HistoryRecord record = new HistoryRecord(
                sessionId,
                poi.getId(),
                poi.getName(),
                poi.getCategory(),
                null,
                null,
                poi.getDistance(),
                poi.getPrice(),
                poi.getRating()
        );
        
        HistoryRecord saved = historyRepository.save(record);
        logger.info("Saved history record: {}", poi.getName());
        
        return saved;
    }

    public List<HistoryRecord> getHistory() {
        return historyRepository.findRecent(MAX_HISTORY);
    }

    public void submitFeedback(Long recordId, Feedback feedback) {
        historyRepository.updateFeedback(recordId, feedback);
        logger.info("Updated feedback for record {}: {}", recordId, feedback);
    }

    public void clearHistory() {
        historyRepository.deleteAll();
        logger.info("All history records cleared");
    }
}