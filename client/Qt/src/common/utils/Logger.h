#ifndef LOGGER_H
#define LOGGER_H

#include "soul/logging/logger.h"
#include <QString>

inline void logInfo(const QString& msg) { sc::Logger::instance().info(msg.toStdString()); }
inline void logInfo(const char* msg) { sc::Logger::instance().info(msg); }
inline void logError(const QString& msg) { sc::Logger::instance().error(msg.toStdString()); }
inline void logError(const char* msg) { sc::Logger::instance().error(msg); }
inline void logWarn(const QString& msg) { sc::Logger::instance().warn(msg.toStdString()); }
inline void logWarn(const char* msg) { sc::Logger::instance().warn(msg); }
inline void logDebug(const QString& msg) { sc::Logger::instance().debug(msg.toStdString()); }
inline void logDebug(const char* msg) { sc::Logger::instance().debug(msg); }

#define LOG_INFO(msg) logInfo(msg)
#define LOG_ERROR(msg) logError(msg)
#define LOG_WARN(msg) logWarn(msg)
#define LOG_DEBUG(msg) logDebug(msg)

#endif // LOGGER_H