/* 系统调用与c++标准库头文件 */
#include <csignal>      // 包含信号处理头文件
#include <iostream>     // 包含输入输出流头文件
#include <thread>       // 包含线程头文件
#include <atomic>       // 包含原子操作头文件
/* HAL层头文件*/
/* 软件抽象层头文件 */
#include "BaseQueue.h"  // 包含队列抽象头文件
#include "led_thread.h" // 包含LED线程头文件
#include "process_thread.h" // 包含线程头文件


/* 全局变量 */
std::atomic<bool> keep_running(true);          // 控制主循环是否继续运行的标志

/* 信号处理函数 */
void signalHandler(int signum) {
  keep_running.store(false);
}

int main() {
  /* 注册信号处理函数 */
  std::signal(SIGINT, signalHandler);
  std::signal(SIGTERM, signalHandler);

  /* 创建线程指针 */
  std::unique_ptr<LedThread> led_thread = nullptr;          // 全局LED线程对象指针
  std::unique_ptr<ProcessThread> process_thread = nullptr;  // 全局进程线程对象指针

  /* 线程共享资源初始化 */
  BaseQueue<std::string> queue;

  try {
    /* HAL层硬件初始化 */
    
    /* 初始化线程 */
    led_thread = std::make_unique<LedThread>(queue);          //初始化LED线程
    process_thread = std::make_unique<ProcessThread>(queue);  // 初始化进程通信线程

    /* 启动线程 */  
    led_thread->start();         
    process_thread->start();     

  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << std::endl;
    return 1;
  }

  /* 主循环 */
  while (keep_running) {

    std::this_thread::sleep_for(std::chrono::milliseconds(50));
  }

  std::cout << "程序退出.." << std::endl;
  return 0;
}
