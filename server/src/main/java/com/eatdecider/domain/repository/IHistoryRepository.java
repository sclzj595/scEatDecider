package com.eatdecider.domain.repository;

import com.eatdecider.domain.model.Feedback;
import com.eatdecider.domain.model.HistoryRecord;

import java.util.List;

public interface IHistoryRepository {
    HistoryRecord save(HistoryRecord record);
    List<HistoryRecord> findRecent(int limit);
    void updateFeedback(Long id, Feedback feedback);
    void deleteAll();
}