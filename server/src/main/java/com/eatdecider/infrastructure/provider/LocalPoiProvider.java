package com.eatdecider.infrastructure.provider;

import com.eatdecider.application.port.outbound.PoiProviderClient;
import com.eatdecider.domain.model.Filter;
import com.eatdecider.domain.model.Location;
import com.eatdecider.domain.model.Poi;
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;
import org.springframework.stereotype.Component;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;

@Component
public class LocalPoiProvider implements PoiProviderClient {

    private static final Logger logger = LoggerFactory.getLogger(LocalPoiProvider.class);
    private static final Random RANDOM = new Random();

    private static final String[] CATEGORIES = {"中餐", "西餐", "日料", "韩餐", "快餐", "火锅", "烧烤", "甜点", "咖啡", "奶茶"};
    private static final String[] CHINESE_FOOD = {"川菜", "粤菜", "湘菜", "鲁菜", "苏菜", "浙菜", "闽菜", "徽菜"};
    private static final String[] WESTERN_FOOD = {"意式料理", "法式料理", "美式料理", "德式料理", "西班牙料理"};
    private static final String[] JAPANESE_FOOD = {"寿司", "拉面", "烧肉", "居酒屋", "刺身"};
    private static final String[] KOREAN_FOOD = {"烤肉", "拌饭", "炸鸡", "冷面", "部队火锅"};
    private static final String[] FAST_FOOD = {"麦当劳", "肯德基", "汉堡王", "赛百味", "德克士"};
    private static final String[] HOT_POT = {"海底捞", "呷哺呷哺", "小龙坎", "蜀大侠", "巴奴"};
    private static final String[] BBQ = {"木屋烧烤", "烤天下", "很久以前", "丰茂烤串", "串吧"};
    private static final String[] DESSERT = {"哈根达斯", "DQ", "满记甜品", "许留山", "鲜芋仙"};
    private static final String[] COFFEE = {"星巴克", "瑞幸", "COSTA", "太平洋咖啡", "Manner"};
    private static final String[] MILK_TEA = {"喜茶", "奈雪の茶", "蜜雪冰城", "一点点", "古茗"};

    private static final String[][] STORE_NAMES = {
            CHINESE_FOOD, WESTERN_FOOD, JAPANESE_FOOD, KOREAN_FOOD,
            FAST_FOOD, HOT_POT, BBQ, DESSERT, COFFEE, MILK_TEA
    };

    @Override
    public List<Poi> search(Location location, Filter filter) {
        List<Poi> pois = new ArrayList<>();

        String category = filter.getCategory();
        if (category == null || category.isEmpty() || "全部".equals(category)) {
            for (int i = 0; i < CATEGORIES.length; i++) {
                pois.addAll(generatePoisByCategory(CATEGORIES[i], i, location));
            }
        } else {
            int categoryIndex = findCategoryIndex(category);
            if (categoryIndex >= 0) {
                pois.addAll(generatePoisByCategory(category, categoryIndex, location));
            }
        }

        logger.info("Generated {} POIs for location ({}, {}), category: {}",
                pois.size(), location.getLat(), location.getLng(), category);

        return pois;
    }

    private List<Poi> generatePoisByCategory(String category, int categoryIndex, Location location) {
        List<Poi> pois = new ArrayList<>();
        String[] storeNames = STORE_NAMES[categoryIndex];

        for (int i = 0; i < Math.min(5, storeNames.length); i++) {
            Poi poi = generatePoi(storeNames[i], category, location);
            pois.add(poi);
        }

        return pois;
    }

    private Poi generatePoi(String name, String category, Location location) {
        double latOffset = (RANDOM.nextDouble() - 0.5) * 0.008;
        double lngOffset = (RANDOM.nextDouble() - 0.5) * 0.008;

        double lat = location.getLat() + latOffset;
        double lng = location.getLng() + lngOffset;

        double distance = calculateDistance(location.getLat(), location.getLng(), lat, lng);

        List<String> tags = generateTags(category);

        return Poi.builder()
                .id("poi_" + System.currentTimeMillis() + "_" + RANDOM.nextInt(1000))
                .name(name)
                .category(category)
                .address(generateAddress())
                .location(new Location(lat, lng))
                .rating(3.5 + RANDOM.nextDouble() * 1.5)
                .distance(Math.round(distance * 100.0) / 100.0)
                .price(Math.round((15 + RANDOM.nextDouble() * 85) * 10) / 10.0)
                .tags(tags)
                .build();
    }

    private List<String> generateTags(String category) {
        List<String> tags = new ArrayList<>();
        String[][] categoryTags = {
                {"辣", "下饭", "正宗"},
                {"浪漫", "精致", "优雅"},
                {"新鲜", "地道", "清淡"},
                {"泡菜", "辣", "烤肉"},
                {"快捷", "实惠", "方便"},
                {"热闹", "辣", "聚会"},
                {"烟火气", "热闹", "夜宵"},
                {"甜蜜", "精致", "下午茶"},
                {"休闲", "安静", "办公"},
                {"好喝", "实惠", "解渴"}
        };

        int categoryIndex = findCategoryIndex(category);
        if (categoryIndex >= 0) {
            String[] availableTags = categoryTags[categoryIndex];
            int tagCount = RANDOM.nextInt(2) + 1;
            for (int i = 0; i < tagCount; i++) {
                tags.add(availableTags[RANDOM.nextInt(availableTags.length)]);
            }
        }

        return tags;
    }

    private String generateAddress() {
        String[] streets = {"文化路", "商业街", "步行街", "人民路", "解放路", "建设大道", "中山路", "淮海路"};
        String[] districts = {"朝阳区", "海淀区", "西城区", "东城区", "南山区", "福田区", "浦东新区", "徐汇区"};
        int streetNumber = RANDOM.nextInt(999) + 1;

        return districts[RANDOM.nextInt(districts.length)] + streets[RANDOM.nextInt(streets.length)] + streetNumber + "号";
    }

    private double calculateDistance(double lat1, double lng1, double lat2, double lng2) {
        final int R = 6371000;
        double dLat = Math.toRadians(lat2 - lat1);
        double dLon = Math.toRadians(lng2 - lng1);
        double a = Math.sin(dLat / 2) * Math.sin(dLat / 2)
                + Math.cos(Math.toRadians(lat1)) * Math.cos(Math.toRadians(lat2))
                * Math.sin(dLon / 2) * Math.sin(dLon / 2);
        double c = 2 * Math.atan2(Math.sqrt(a), Math.sqrt(1 - a));
        return R * c;
    }

    private int findCategoryIndex(String category) {
        for (int i = 0; i < CATEGORIES.length; i++) {
            if (CATEGORIES[i].equals(category)) {
                return i;
            }
        }
        return -1;
    }
}