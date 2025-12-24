#include "led_thread.h"
#include <iostream>


/**
 * @brief: 线程处理函数
 */
void LedThread::process()
{   
    std::string cmd;
    if(m_queue.waitAndDequeueFor(cmd,1000)){
        std::cout << "收到命令" << cmd << std::endl;
    }
}
