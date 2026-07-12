#include "AppConstants.h"
#include <QStringList>

namespace eatdecider {
namespace common {

const QString AppConstants::APP_NAME = "EatDecider";
const QString AppConstants::APP_VERSION = "1.0.0";
const QString AppConstants::ORGANIZATION_NAME = "EatDecider";

const QString AppConstants::API_BASE_URL = "http://localhost:8080";
const QString AppConstants::API_VERSION = "/api/v1";

const QString AppConstants::DB_NAME = "eatdecider.db";
const QString AppConstants::DB_TABLE_HISTORY = "history_records";
const QString AppConstants::DB_TABLE_PREFERENCE = "preferences";

const QString AppConstants::SETTINGS_KEY_USER_ID = "user/id";
const QString AppConstants::SETTINGS_KEY_SERVER_URL = "server/url";
const QString AppConstants::SETTINGS_KEY_NOTIFICATION_ENABLED = "notification/enabled";
const QString AppConstants::SETTINGS_KEY_NOTIFICATION_TIME = "notification/time";

const int AppConstants::HTTP_TIMEOUT_MS = 30000;
const int AppConstants::HTTP_RETRY_COUNT = 3;

const QStringList AppConstants::CATEGORIES = {
    "全部",
    "中餐",
    "西餐",
    "日料",
    "韩餐",
    "快餐",
    "甜点",
    "火锅",
    "烧烤",
    "海鲜"
};

}
}