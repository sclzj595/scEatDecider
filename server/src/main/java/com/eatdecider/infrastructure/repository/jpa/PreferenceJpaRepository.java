package com.eatdecider.infrastructure.repository.jpa;

import com.eatdecider.infrastructure.entity.PreferenceEntity;
import org.springframework.data.jpa.repository.JpaRepository;
import org.springframework.stereotype.Repository;

import java.util.Optional;

@Repository
public interface PreferenceJpaRepository extends JpaRepository<PreferenceEntity, String> {
    Optional<PreferenceEntity> findByUserId(String userId);
}