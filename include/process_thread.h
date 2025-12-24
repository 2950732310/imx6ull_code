#pragma once
#include "BaseThread.h"
#include "BaseQueue.h"


/**
 * @brief: 进程线程类负责处理队列中的数据
 */
class ProcessThread : public BaseThread {
public:
    ProcessThread(BaseQueue<std::string>& queue) : m_queue(queue) {}
    ~ProcessThread() {
        stop();        // 停止线程
        cleanSocket(); // 清理套接字
    }                               

protected:
    /**
     * @brief: 线程处理函数
     */
    void process() override;

private:
    BaseQueue<std::string>& m_queue;                            // 引用队列对象
    int m_server_fd = -1;                               // 服务器文件描述符
    int m_client_fd = -1;                               // 客户端文件描述符
    const char* m_sockerPath = "/tmp/imx6ull_socket";   // 套接字路径
    std::vector<char> m_receive_buf;                    // 存放未解析玩的原始字节

    bool initSocket();                                  // 初始化套接字
    void cleanSocket();                                 // 清理套接字

};
