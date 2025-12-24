#pragma once
#include "BaseThread.h"
#include "BaseQueue.h"


class LedThread : public BaseThread {
public:
    LedThread(BaseQueue<std::string>& queue) : m_queue(queue) {}     // 构造函数
    ~LedThread() {stop();};                                  // 析构函数中调用stop()确保线程安全退出

protected:
    /**
     * @brief: 线程处理函数
     */
    void process() override;

private:
    BaseQueue<std::string>& m_queue;        // 引用队列对象
};

