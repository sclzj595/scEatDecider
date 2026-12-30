package com.eatdecider.infrastructure.repository.jpa;

import com.eatdecider.infrastructure.entity.SessionEntity;
import org.springframework.data.jpa.repository.JpaRepository;
import org.springframework.stereotype.Repository;

import java.util.Optional;

@Repository
public interface SessionJpaRepository extends JpaRepository<SessionEntity, Long> {
    Optional<SessionEntity> findBySessionId(String sessionId);

    void deleteBySessionId(String sessionId);
}