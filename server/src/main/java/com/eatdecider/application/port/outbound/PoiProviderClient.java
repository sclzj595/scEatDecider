package com.eatdecider.application.port.outbound;

import com.eatdecider.domain.model.Filter;
import com.eatdecider.domain.model.Location;
import com.eatdecider.domain.model.Poi;

import java.util.List;

public interface PoiProviderClient {
    List<Poi> search(Location location, Filter filter);
}