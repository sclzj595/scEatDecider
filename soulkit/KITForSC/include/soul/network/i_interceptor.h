#ifndef SOUL_NETWORK_I_INTERCEPTOR_H
#define SOUL_NETWORK_I_INTERCEPTOR_H

#include "soul/network/http_request.h"
#include "soul/network/http_response.h"
#include "soul/core/interface.h"

namespace sc {

/**
 * @class IInterceptor
 * @brief HTTP 请求/响应拦截器接口
 *
 * IInterceptor 定义了拦截器的标准接口，用于在 HTTP 请求发送前和
 * 响应返回后进行自定义处理。常见用途包括：
 * - 添加认证 Token
 * - 统一添加请求头
 * - 日志记录
 * - 请求/响应转换
 *
 * @see HttpClient, HttpRequest, HttpResponse
 */
class IInterceptor : public IInterface {
public:
    /**
     * @brief 虚析构函数
     */
    virtual ~IInterceptor() = default;

    /**
     * @brief 请求拦截
     *
     * 在请求发送前调用，可以修改请求内容。
     *
     * @param request HTTP 请求
     */
    virtual void onRequest(HttpRequest& request) = 0;

    /**
     * @brief 响应拦截
     *
     * 在响应返回后调用，可以修改响应内容或进行额外处理。
     *
     * @param response HTTP 响应
     */
    virtual void onResponse(HttpResponse& response) = 0;
};

}

#endif
