package com.eatdecider.infrastructure.repository.impl;

import com.eatdecider.domain.model.Feedback;
import com.eatdecider.domain.model.HistoryRecord;
import com.eatdecider.domain.repository.IHistoryRepository;
import org.springframework.stereotype.Repository;

import java.time.LocalDateTime;
import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.util.concurrent.ConcurrentHashMap;
import java.util.concurrent.ConcurrentLinkedDeque;
import java.util.concurrent.atomic.AtomicLong;

@Repository
public class HistoryRepositoryImpl implements IHistoryRepository {

    private static final int MAX_RECORDS = 20;
    
    private final ConcurrentHashMap<Long, HistoryRecord> records = new ConcurrentHashMap<>();
    private final ConcurrentLinkedDeque<Long> order = new ConcurrentLinkedDeque<>();
    private final AtomicLong idGenerator = new AtomicLong(1);

    @Override
    public HistoryRecord save(HistoryRecord record) {
        if (record.getId() == null) {
            record.setId(idGenerator.getAndIncrement());
        }
        record.setChooseTime(LocalDateTime.now());
        
        records.put(record.getId(), record);
        order.addLast(record.getId());
        
        while (order.size() > MAX_RECORDS) {
            Long oldestId = order.pollFirst();
            records.remove(oldestId);
        }
        
        return record;
    }

    @Override
    public List<HistoryRecord> findRecent(int limit) {
        List<Long> orderedIds = new ArrayList<>(order);
        Collections.reverse(orderedIds);
        
        return orderedIds.stream()
                .limit(limit)
                .map(records::get)
                .filter(record -> record != null)
                .toList();
    }

    @Override
    public void updateFeedback(Long id, Feedback feedback) {
        HistoryRecord record = records.get(id);
        if (record != null) {
            record.setFeedback(feedback);
            records.put(id, record);
        }
    }

    @Override
    public void deleteAll() {
        records.clear();
        order.clear();
    }
}