package com.eatdecider.application.port.outbound;

import com.eatdecider.domain.model.Feedback;
import com.eatdecider.domain.model.HistoryRecord;

import java.util.List;

public interface HistoryRepository {
    HistoryRecord save(HistoryRecord record);

    List<HistoryRecord> findAll(String userId);

    List<HistoryRecord> findRecent(String userId, int limit);

    HistoryRecord findById(String id);

    void updateFeedback(String recordId, Feedback feedback);

    void deleteAll(String userId);
}