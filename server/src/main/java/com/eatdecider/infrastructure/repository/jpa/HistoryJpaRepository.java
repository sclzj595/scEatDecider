package com.eatdecider.infrastructure.repository.jpa;

import com.eatdecider.infrastructure.entity.HistoryEntity;
import org.springframework.data.jpa.repository.JpaRepository;
import org.springframework.stereotype.Repository;

import java.util.List;

@Repository
public interface HistoryJpaRepository extends JpaRepository<HistoryEntity, Long> {
    List<HistoryEntity> findByUserIdOrderByChooseTimeDesc(String userId);

    List<HistoryEntity> findTop20ByUserIdOrderByChooseTimeDesc(String userId);

    HistoryEntity findByIdAndUserId(Long id, String userId);

    HistoryEntity findByPoiId(String poiId);

    HistoryEntity findBySessionId(String sessionId);

    void deleteByUserId(String userId);
}