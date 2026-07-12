package com.eatdecider.domain.engine;

import com.eatdecider.domain.model.Poi;
import com.eatdecider.domain.model.Preference;

import java.util.ArrayList;
import java.util.List;
import java.util.Map;
import java.util.Random;

public class WeightEngine {

    private Random random;

    public WeightEngine() {
        this.random = new Random();
    }

    public Poi drawWithWeight(List<Poi> candidates, Preference preference) {
        if (candidates == null || candidates.isEmpty()) {
            throw new IllegalStateException("Candidate list cannot be empty");
        }

        if (preference == null || preference.getWeightMap().isEmpty()) {
            return candidates.get(random.nextInt(candidates.size()));
        }

        double totalWeight = calculateTotalWeight(candidates, preference);
        
        if (totalWeight <= 0) {
            return candidates.get(random.nextInt(candidates.size()));
        }

        double randomValue = random.nextDouble() * totalWeight;
        double cumulativeWeight = 0;

        for (Poi poi : candidates) {
            double weight = getWeight(poi, preference);
            cumulativeWeight += weight;
            if (cumulativeWeight >= randomValue) {
                return poi;
            }
        }

        return candidates.get(candidates.size() - 1);
    }

    private double calculateTotalWeight(List<Poi> candidates, Preference preference) {
        return candidates.stream()
                .mapToDouble(poi -> getWeight(poi, preference))
                .sum();
    }

    private double getWeight(Poi poi, Preference preference) {
        if (poi.getCategory() == null) {
            return 1.0;
        }
        return preference.getWeight(poi.getCategory());
    }

    public void adjustWeightsFromFeedback(List<Poi> candidates, Map<String, Integer> feedbackMap) {
    }
}