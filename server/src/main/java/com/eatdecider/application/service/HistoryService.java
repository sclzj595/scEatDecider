package com.eatdecider.application.service;

import com.eatdecider.application.port.outbound.HistoryRepository;
import com.eatdecider.domain.exception.DomainException;
import com.eatdecider.domain.model.Feedback;
import com.eatdecider.domain.model.HistoryRecord;
import com.eatdecider.interfaces.dto.response.HistoryRecordDTO;
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.time.format.DateTimeFormatter;
import java.util.List;
import java.util.stream.Collectors;

@Service
public class HistoryService {

    private static final Logger logger = LoggerFactory.getLogger(HistoryService.class);
    private static final DateTimeFormatter FORMATTER = DateTimeFormatter.ISO_LOCAL_DATE_TIME;
    private static final int DEFAULT_LIMIT = 20;

    private final HistoryRepository historyRepository;

    public HistoryService(HistoryRepository historyRepository) {
        this.historyRepository = historyRepository;
    }

    public List<HistoryRecordDTO> getHistory(String userId) {
        List<HistoryRecord> records = historyRepository.findRecent(userId, DEFAULT_LIMIT);
        return records.stream()
                .map(this::toDTO)
                .collect(Collectors.toList());
    }

    @Transactional
    public void submitFeedback(String recordId, String feedbackStr) {
        Feedback feedback;
        try {
            feedback = Feedback.valueOf(feedbackStr.toUpperCase());
        } catch (IllegalArgumentException e) {
            throw new DomainException(1001, "无效的反馈类型: " + feedbackStr);
        }

        historyRepository.updateFeedback(recordId, feedback);

        logger.info("Feedback submitted: recordId={}, feedback={}", recordId, feedback);
    }

    @Transactional
    public void clearHistory(String userId) {
        historyRepository.deleteAll(userId);
        logger.info("History cleared for userId={}", userId);
    }

    private HistoryRecordDTO toDTO(HistoryRecord record) {
        return HistoryRecordDTO.builder()
                .id(record.getId())
                .sessionId(record.getSessionId())
                .poiId(record.getPoiId())
                .poiName(record.getPoiName())
                .poiCategory(record.getPoiCategory())
                .chooseTime(record.getChooseTime() != null ? record.getChooseTime().format(FORMATTER) : null)
                .createTime(record.getCreateTime() != null ? record.getCreateTime().format(FORMATTER) : null)
                .tags(record.getTags())
                .rating(record.getRating())
                .distance(record.getDistance())
                .price(record.getPrice())
                .feedback(record.getFeedback() != null ? record.getFeedback().name() : null)
                .build();
    }
}