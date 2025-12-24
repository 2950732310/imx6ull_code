#pragma once
#include <mutex>
#include <queue>
#include <condition_variable>

/**
 * @brief: 基础队列类，提供线程安全的入队和出队操作
 * @tparam T 队列中元素的类型
 */
template <typename T>
class BaseQueue {
public:
    BaseQueue() = default;
    virtual ~BaseQueue() = default;

    // 禁用拷贝，防止多个对象共用同一个锁导致混乱
    BaseQueue(const BaseQueue&) = delete;
    BaseQueue& operator=(const BaseQueue&) = delete;

    /**
     * @brief: 入队操作
     * @param value 要入队的值
     */
    void enqueue(T value) 
    { 
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            m_queue.push(std::move(value));  // 如果传入的是右值，这里会触发移动；如果是左值，这里会触发拷贝
        }
        m_cond.notify_one();
    }

    /**
     * @brief: 阻塞式出队操作
     * @param value 出队的值将存储在该参数中
     * @return 如果队列为空则返回false，否则返回true
     */
    void waitAndDequeue(T& value) {
        std::unique_lock<std::mutex> lock(m_mutex);
        m_cond.wait(lock, [this] { return !m_queue.empty(); });
        value = std::move(m_queue.front());
        m_queue.pop();
    }

    /**
     * @brief: 带超时的阻塞出队
     * @param value 出队的值将存储在该参数中
     * @param timeout_ms 超时时间，单位为毫秒
     * @return: 成功获取返回true，超时返回false
     */
    bool waitAndDequeueFor(T& value, int timeout_ms) {
        std::unique_lock<std::mutex> lock(m_mutex);
        if (!m_cond.wait_for(lock, std::chrono::milliseconds(timeout_ms), 
            [this] { return !m_queue.empty(); })) {
            return false; // 超时退出，让线程有机会检查 isRunning 状态
        }
        value = std::move(m_queue.front());
        m_queue.pop();
        return true;
    }

    /**
     * @brief: 非阻塞式出队操作
     * @param value 出队的值将存储在该参数中
     * @return 如果队列为空则返回false，否则返回true
     */
    bool tryDequeue(T& value) {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_queue.empty()) {
            return false; // 返回默认值
        }
        value = std::move(m_queue.front());
        m_queue.pop();
        return true;  
    }

    /**
     * @brief: 获取队列大小
     * @return 队列中的元素数量
     */
    size_t size() const {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_queue.size();
    }

private:
    mutable std::mutex m_mutex;             // 保护队列操作的互斥锁
    std::condition_variable m_cond;         // 用于阻塞等待队列非空的条件变量
    std::queue<T> m_queue;                  // 实际存储元素的队列
    
};