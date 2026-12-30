package com.eatdecider.infrastructure.entity;

import javax.persistence.*;
import lombok.AllArgsConstructor;
import lombok.Builder;
import lombok.Data;
import lombok.NoArgsConstructor;

import java.time.LocalDateTime;

@Entity
@Table(name = "history")
@Data
@Builder
@NoArgsConstructor
@AllArgsConstructor
public class HistoryEntity {

    @Id
    @GeneratedValue(strategy = GenerationType.IDENTITY)
    private Long id;

    @Column(name = "session_id", nullable = false, length = 36)
    private String sessionId;

    @Column(name = "poi_id", nullable = false, length = 64)
    private String poiId;

    @Column(name = "poi_name", nullable = false, length = 100)
    private String poiName;

    @Column(name = "poi_category", length = 50)
    private String poiCategory;

    @Column(name = "choose_time", nullable = false)
    private LocalDateTime chooseTime;

    @Column(name = "create_time")
    private LocalDateTime createTime;

    @Column(name = "tags", columnDefinition = "TEXT")
    private String tags;

    @Column(name = "rating")
    private Double rating;

    @Column(name = "distance")
    private Double distance;

    @Column(name = "price")
    private Double price;

    @Column(name = "feedback")
    private Integer feedback;

    @Column(name = "user_id", length = 64)
    private String userId;
}