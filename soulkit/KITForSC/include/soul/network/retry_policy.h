#ifndef SOUL_NETWORK_RETRY_POLICY_H
#define SOUL_NETWORK_RETRY_POLICY_H

#include <vector>

namespace sc {

/**
 * @enum RetryStrategy
 * @brief 重试策略枚举
 */
enum class RetryStrategy {
    FixedInterval,      ///< 固定间隔重试
    ExponentialBackoff, ///< 指数退避重试（每次等待时间翻倍）
    LinearBackoff,      ///< 线性退避重试（每次等待时间递增固定值）
};

/**
 * @class RetryPolicy
 * @brief 重试策略类，支持多种退避策略
 *
 * RetryPolicy 配置网络请求失败时的重试行为，包括：
 * - 最大重试次数
 * - 重试策略（固定间隔/指数退避/线性退避）
 * - 基础延迟时间
 *
 * @see HttpClient
 */
class RetryPolicy {
public:
    /**
     * @brief 默认构造函数
     */
    RetryPolicy();

    /**
     * @brief 构造函数
     * @param maxRetries 最大重试次数
     * @param strategy 重试策略，默认指数退避
     */
    RetryPolicy(int maxRetries, RetryStrategy strategy = RetryStrategy::ExponentialBackoff);

    /**
     * @brief 获取最大重试次数
     * @return 最大重试次数
     */
    int maxRetries() const;

    /**
     * @brief 获取重试策略
     * @return 重试策略
     */
    RetryStrategy strategy() const;

    /**
     * @brief 计算下次重试的延迟时间
     * @param attempt 当前重试次数（从0开始）
     * @return 延迟时间（毫秒）
     */
    int nextDelay(int attempt) const;

    /**
     * @brief 设置最大重试次数
     * @param max 最大重试次数
     * @return 当前 RetryPolicy 对象引用（链式调用）
     */
    RetryPolicy& setMaxRetries(int max);

    /**
     * @brief 设置重试策略
     * @param strategy 重试策略
     * @return 当前 RetryPolicy 对象引用（链式调用）
     */
    RetryPolicy& setStrategy(RetryStrategy strategy);

    /**
     * @brief 设置基础延迟时间
     * @param ms 基础延迟时间（毫秒）
     * @return 当前 RetryPolicy 对象引用（链式调用）
     */
    RetryPolicy& setBaseDelay(int ms);

private:
    int m_maxRetries = 3;
    RetryStrategy m_strategy = RetryStrategy::ExponentialBackoff;
    int m_baseDelay = 1000;
};

}

#endif
