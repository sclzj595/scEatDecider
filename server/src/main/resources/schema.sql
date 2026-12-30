CREATE TABLE IF NOT EXISTS session
(
    id
    BIGINT
    AUTO_INCREMENT
    PRIMARY
    KEY,
    session_id
    VARCHAR
(
    36
) NOT NULL UNIQUE,
    location_lat DOUBLE NOT NULL,
    location_lng DOUBLE NOT NULL,
    filter_json TEXT,
    pool_json TEXT,
    start_time TIMESTAMP NOT NULL,
    end_time TIMESTAMP,
    draw_count INT NOT NULL DEFAULT 0,
    final_poi_id VARCHAR
(
    64
),
    status INT NOT NULL DEFAULT 1
    );

CREATE TABLE IF NOT EXISTS history
(
    id
    BIGINT
    AUTO_INCREMENT
    PRIMARY
    KEY,
    session_id
    VARCHAR
(
    36
) NOT NULL,
    poi_id VARCHAR
(
    64
) NOT NULL,
    poi_name VARCHAR
(
    100
) NOT NULL,
    poi_category VARCHAR
(
    50
),
    choose_time TIMESTAMP NOT NULL,
    create_time TIMESTAMP,
    tags TEXT,
    rating DOUBLE,
    distance DOUBLE,
    price DOUBLE,
    feedback INT,
    user_id VARCHAR
(
    64
) DEFAULT 'default'
    );

CREATE TABLE IF NOT EXISTS preference
(
    user_id VARCHAR
(
    64
) PRIMARY KEY,
    default_distance DOUBLE NOT NULL DEFAULT 1000,
    default_budget DOUBLE NOT NULL DEFAULT 100,
    default_category VARCHAR
(
    50
),
    weight_map TEXT,
    theme VARCHAR
(
    10
) DEFAULT 'light',
    enable_notification BOOLEAN NOT NULL DEFAULT TRUE,
    enable_lunch_reminder BOOLEAN NOT NULL DEFAULT FALSE,
    enable_dinner_reminder BOOLEAN NOT NULL DEFAULT FALSE
    );

CREATE INDEX IF NOT EXISTS idx_session_session_id ON session (session_id);
CREATE INDEX IF NOT EXISTS idx_history_user_id ON history(user_id);
CREATE INDEX IF NOT EXISTS idx_history_choose_time ON history(choose_time);
CREATE INDEX IF NOT EXISTS idx_preference_user_id ON preference(user_id);