#include "AppConstants.h"

namespace eatdecider {
namespace common {

const QString AppConstants::APP_NAME = "EatDecider";
const QString AppConstants::APP_VERSION = "1.0.0";
const QString AppConstants::ORGANIZATION_NAME = "EatDecider";

const QString AppConstants::API_BASE_URL = "http://localhost:8080";
const QString AppConstants::API_VERSION = "/api/v1";
const QString AppConstants::API_BASE_PATH = "/api/v1";

const QString AppConstants::ENDPOINT_SESSION = "/session";
const QString AppConstants::ENDPOINT_HISTORY = "/history";
const QString AppConstants::ENDPOINT_PREFERENCE = "/preference";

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

const QString AppConstants::CATEGORY_ALL = "全部";
const QString AppConstants::CATEGORY_SICHUAN = "川菜";
const QString AppConstants::CATEGORY_GUANGDONG = "粤菜";
const QString AppConstants::CATEGORY_JAPANESE = "日料";
const QString AppConstants::CATEGORY_WESTERN = "西餐";

const QString AppConstants::THEME_DARK = "dark";
const QString AppConstants::THEME_LIGHT = "light";

const QString AppConstants::HOTKEY_GLOBAL = "Ctrl+Shift+E";
const QString AppConstants::HOTKEY_HISTORY = "Ctrl+H";
const QString AppConstants::HOTKEY_SETTINGS = "Ctrl+,";
const QString AppConstants::HOTKEY_EXIT = "Ctrl+Q";

const QString AppConstants::NOTIFICATION_LUNCH = "午餐时间到啦！今天吃什么？";
const QString AppConstants::NOTIFICATION_DINNER = "晚餐时间到啦！今天吃什么？";

}
}