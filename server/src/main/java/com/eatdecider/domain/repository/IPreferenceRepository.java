package com.eatdecider.domain.repository;

import com.eatdecider.domain.model.Preference;

import java.util.Optional;

public interface IPreferenceRepository {
    Preference save(Preference preference);
    Optional<Preference> findByUserId(String userId);
}