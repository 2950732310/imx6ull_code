#pragma once
#include <atomic>
#include <thread>


/* 
 * @brief: 基础线程类，提供线程启动、停止和状态检查功能
 */
class BaseThread {
public:
    BaseThread() : m_isRunning(false) {}

    // 虚析构函数，确保在派生类中正确释放
    virtual ~BaseThread() {
        // 派生类应当在自己的析构函数中调用stop()
        stop();
    }

    // 禁用拷贝构造函数和赋值运算符
    BaseThread(const BaseThread&) = delete;
    BaseThread& operator=(const BaseThread&) = delete;
    
    /**
     * @brief: 启动线程
     */
    void start(){
        if (!m_isRunning.exchange(true)) {
            m_thread = std::thread(&BaseThread::threadEntry, this);
        }
    }

    /**
     * @brief: 停止线程
     */
    void stop(){
        if (m_isRunning.exchange(false)) {
            if (m_thread.joinable()) {
                m_thread.join();
            }
        }
    }

    /**
     * @brief: 检查线程是否正在运行
     * @return: 如果线程正在运行则返回true，否则返回false
     */
    bool isRunning() const { return m_isRunning; }

protected:
    /**
     * @brief: 线程处理函数，派生类必须实现此函数
     */
    virtual void process() = 0;

private:
    /**
     * @brief: 线程入口函数，在新线程中调用process()
     */
    void threadEntry(){
        while (m_isRunning) {
            this->process();
            std::this_thread::yield();
        }
    }

    std::atomic<bool> m_isRunning;      // 线程运行标志
    std::thread m_thread;               // 线程对象
};
