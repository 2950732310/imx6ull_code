#include "process_thread.h"
#include <iostream>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <json.hpp>         // 引入 JSON 库
#include <arpa/inet.h>      // 网络字节序转换函数

using json = nlohmann::json;        // 定义 json 类型为 nlohmann::json

void ProcessThread::process() {
    // 1. 初始化监听套接字
    if (m_server_fd == -1 && !initSocket()) {
        std::cerr << "初始化监听套接字失败" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(1));
        return;
    }

    fd_set readfds;
    FD_ZERO(&readfds);
    // 始终监视监听套接字（m_server_fd），看有没有新的客户端连进来
    FD_SET(m_server_fd, &readfds);
    int max_fd = m_server_fd;
    // 如果当前已经有客户端连着（m_client_fd 有效），就监视它有没有发指令
    if (m_client_fd != -1) {
        FD_SET(m_client_fd, &readfds);
        if (m_client_fd > max_fd) {
            max_fd = m_client_fd;
        }
    }

    // 设置超时时间为 100ms
    struct timeval tv = {0, 100000}; 
    // select 同时监视服务器和客户端通道
    if (select(max_fd + 1, &readfds, NULL, NULL, &tv) > 0) {

        // 监听套接字（m_server_fd）有动静，说明有新连接
        if (FD_ISSET(m_server_fd, &readfds)) {
            int new_fd = accept(m_server_fd, NULL, NULL);
            if (new_fd >= 0) {
                // 如果当前已经有一个连接了，先关掉旧的
                if (m_client_fd != -1) {
                    close(m_client_fd);
                }
                m_client_fd = new_fd;
                m_receive_buf.clear();        // 清空接收缓冲区
                std::cout << "QT UI 已连接，分配通信 FD: " << m_client_fd << std::endl;
            }
        }

        // 客户端套接字（m_client_fd）有动静，说明客户端发来了指令
        if (m_client_fd != -1 && FD_ISSET(m_client_fd, &readfds)) {
            char receive_buf[1024];           // 接收数据缓冲区
            int n = read(m_client_fd, receive_buf, sizeof(receive_buf));
            if (n <= 0) {                     // 读到 0 或错误，说明客户端断开连接了
                std::cout << "QT UI 断开连接" << std::endl;
                close(m_client_fd);
                m_client_fd = -1;
                m_receive_buf.clear();        // 清空接收缓冲区
            } else {
                /* 收到新数据，追加到缓冲区 */
                m_receive_buf.insert(m_receive_buf.end(), receive_buf, receive_buf + n);

                /* 解析协议：假设每个包前 4 字节是 payloadLen（网络字节序） */
                while(m_receive_buf.size() >= 4){
                    uint32_t payloadLen;
                    memcpy(&payloadLen, m_receive_buf.data(), 4);   
                    payloadLen = ntohl(payloadLen);            // 转换为主机字节序
                    /* 检查是否有完整的包 */
                    if(m_receive_buf.size() < 4 + payloadLen){
                        break;                                          // 数据不完整，等待下一次读取
                    }
                    
                    /* 将 JSON 指令从接收缓冲区提取出来 */
                    std::string jsonStr(m_receive_buf.begin() + 4, m_receive_buf.begin() + 4 + payloadLen);
                    try {
                        /* 解析 JSON 指令 */
                        json j = json::parse(jsonStr);
                        /* 检查 JSON 指令是否包含 device 和 action 字段 (设备控制协议)*/
                        if(j.contains("device") && j.contains("action")){
                            std::string device = j["device"];
                            std::string action = j["action"];
                            /* 处理 LED 控制指令 */
                            if(device == "led"){
                                /* 处理 LED 控制指令 */
                                m_queue.enqueue(action);
                            }
                        }// 可以else兼容其他设备指令比如设置数据
                    } catch (json::parse_error& e) {
                        std::cerr << "JSON 解析错误: " << e.what() << std::endl;
                    }
                    /* 移除已处理的包 */
                    m_receive_buf.erase(m_receive_buf.begin(), m_receive_buf.begin() + 4 + payloadLen);
                }
            }
        }
    }
    if (m_client_fd != -1) {
        // 这里假设后续会增加一个传感器数据队列（比如 SensorQueue）
        /*
        SensorDataPack pack;
        while (m_sensorQueue.tryDequeue(pack)) {
            if (write(m_client_fd, &pack, sizeof(pack)) < 0) {
                close(m_client_fd);
                m_client_fd = -1;
                break;
            }
        }
        */
    }
}


/** 
 * @brief: 初始化套接字
 * @return: true 成功 false 失败
 */
bool ProcessThread::initSocket()
{   
    // 初始化套接字
    m_server_fd = socket(AF_UNIX, SOCK_STREAM, 0);      // 创建UNIX域流套接字
    if (m_server_fd < 0) {
        std::cerr << "Error: socket" << std::endl;
        return false;
    }

    unlink(m_sockerPath);       // 移除已存在的套接字文件
    
    // 绑定套接字到指定路径
    struct sockaddr_un addr;                        // 套接字地址结构体
    memset(&addr, 0, sizeof(addr));         // 清空地址结构体
    addr.sun_family = AF_UNIX;                      // 设置地址族为UNIX域
    strncpy(addr.sun_path, m_sockerPath, sizeof(addr.sun_path) - 1);            // 复制套接字路径到地址结构体
    if (bind(m_server_fd, (struct sockaddr*)&addr, SUN_LEN(&addr)) < 0) {      // 绑定套接字到地址
        std::cerr << "Error: bind" << std::endl;
        close(m_server_fd);
        return false;
    }

    // 监听套接字
    if (listen(m_server_fd, 5) < 0) {
        std::cerr << "Error: listen" << std::endl;
        close(m_server_fd);
        return false;
    }
    return true;
}


/** 
 * @brief: 清理套接字
 */
void ProcessThread::cleanSocket()
{      
    // 关闭客户端套接字
    if (m_client_fd != -1) {
        close(m_client_fd);
        m_client_fd = -1;
    }
    
    // 关闭监听套接字
    if (m_server_fd != -1) {
        close(m_server_fd);         // 关闭套接字文件描述符
        m_server_fd = -1;
        unlink(m_sockerPath);     // 移除套接字文件
    }
}
