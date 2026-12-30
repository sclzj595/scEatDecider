package com.eatdecider.application.port.outbound;

import com.eatdecider.domain.model.Preference;

import java.util.Optional;

public interface PreferenceRepository {
    Preference save(Preference preference);

    Optional<Preference> findById(String userId);

    void delete(String userId);
}