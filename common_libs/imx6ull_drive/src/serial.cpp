#include "serial.h"
#include "fcntl.h"
#include <unistd.h>
#include <iostream>
#include <map>
#include <poll.h>

namespace HAL{


/**
 * @brief 构造函数，初始化成员变量
 * @param port 串口设备路径，例如 "/dev/ttyS1"
 * @param baudrate 波特率，例如 B115200
 * @param data_bits 数据位，例如 8
 * @param stop_bits 停止位，例如 1
 * @param parity 校验位，例如 'N'
 */
SerialDriver::SerialDriver(const std::string& port, int baudrate, int data_bits, int stop_bits, char parity) : port_(port)
{   
    // 打开串口设备文件，非阻塞模式
    fd_ = open(port_.c_str(), O_RDWR | O_NOCTTY | O_NDELAY);                 
    if(fd_ < 0)
    {
        throw std::runtime_error("[ERROR] " + port_ + " Serial port opening failed!");  // 抛出异常
    }

    // 配置串口参数
    if (configureSerial(baudrate, data_bits, stop_bits, parity) != 0) {
        close(fd_);
        throw std::runtime_error("[ERROR] " + port_ + " Serial port configuration failed!");  // 抛出异常
    }
    tcflush(fd_, TCIOFLUSH);    // 清空串口接收缓冲区
    is_open_ = true;                               // 标记串口已打开并配置成功
}

// 析构函数，关闭串口，防止资源泄漏
SerialDriver::~SerialDriver()
{
    if (is_open_) {
        close(fd_);
        is_open_ = false;
    }
}

/**
 * @brief 波特率映射函数
 * @param baudrate 波特率整数，例如 115200
 * @return 对应的 POSIX 波特率常数，失败返回 0
 */
speed_t SerialDriver::mapBaudrate(int baudrate) {
    // 使用 std::map 存储整数值到 POSIX 常数的映射
    static const std::map<int, speed_t> baud_map = {
        {2400, B2400},{4800, B4800},{9600, B9600}, 
        {19200, B19200}, {38400, B38400}, {57600, B57600}, 
        {115200, B115200}, {230400, B230400}, {460800, B460800}, 
        {576000, B576000},{1000000, B1000000},{1152000, B1152000}
    };
    auto it = baud_map.find(baudrate);
    if (it != baud_map.end()) {
        return it->second;
    }
    return 0; // 映射失败
}

/**
 * 配置串口参数
 * @param baudrate 波特率   (例如 B115200)
 * @param data_bits 数据位  (5, 6, 7, 8)
 * @param stop_bits 停止位  (1, 2)
 * @param parity 校验位     (N:无校验, E:偶校验, O:奇校验)
 * @return 成功返回 0，失败返回 -1
 */
int SerialDriver::configureSerial(int baudrate, int data_bits, int stop_bits, char parity) {\
    struct termios options; // termios 结构体存放串口属性

    // 获取当前串口设置
    if (tcgetattr(fd_, &options) == -1) {
        std::cerr << "[ERROR] " << port_ << " Failed to obtain serial port properties!" << std::endl;
        return -1;
    }
    
    // 设置输入/输出波特率
    speed_t baud = mapBaudrate(baudrate);
    if (baud == 0) {
        std::cerr << "[ERROR] " << port_ << " Invalid baud rate!" << std::endl;
        return -1;
    }
    cfsetispeed(&options, baud);
    cfsetospeed(&options, baud);
    
    // 控制模式标志
    options.c_cflag |= (CLOCAL | CREAD); // 本地连接并允许接收
    options.c_cflag &= ~CSIZE;           // 清除数据位掩码
    // 设置数据位
    switch (data_bits) {
        case 5: options.c_cflag |= CS5; break;
        case 6: options.c_cflag |= CS6; break;
        case 7: options.c_cflag |= CS7; break;
        case 8: options.c_cflag |= CS8; break;
        default:
            std::cerr << "[ERROR] " << port_ << " Invalid data bits!" << std::endl;
            return -1;
    }
    // 设置校验位
    switch (parity) {
        case 'N': case 'n': options.c_cflag &= ~PARENB; break; // 无奇偶校验
        case 'E': case 'e': options.c_cflag |= PARENB; options.c_cflag &= ~PARODD; break; // 偶校验
        case 'O': case 'o': options.c_cflag |= PARENB; options.c_cflag |= PARODD; break; // 奇校验
        default:
            std::cerr << "[ERROR] " << port_ << " Invalid parity!" << std::endl;
            return -1;
    }
    // 设置停止位
    switch (stop_bits) {
        case 1: options.c_cflag &= ~CSTOPB; break; // 1 个停止位
        case 2: options.c_cflag |= CSTOPB; break;  // 2 个停止位
        default:
            std::cerr << "[ERROR] " << port_ << " Invalid stop bits!" << std::endl;
            return -1;
    }
    // 本地模式标志：原始输入模式（非规范模式），关闭回显和信号
    options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);
    // 输出模式：原始输出模式
    options.c_oflag &= ~OPOST;
    // 输入模式：关闭软件流控和硬件流控
    options.c_iflag &= ~(IXON | IXOFF | IXANY);
    // 控制字符：非阻塞读取
    options.c_cc[VMIN] = 0;  // 最小读取字符数为 0
    options.c_cc[VTIME] = 0; // 立即返回
    // 设置生效
    return tcsetattr(fd_, TCSANOW, &options);
}


/**
 * 从串口读取数据
 * @param buffer 存储读取的数据
 * @param size 最大读取字节数
 * @return 读取到的字节数，失败或无数据返回 -1
 */
int SerialDriver::SerialRead(uint8_t* buffer, size_t size) {
    int n = read(fd_, buffer, size);
    if(n <= 0)
    {
        return -1;  // 没有数据或读取失败
    }
    return n;
}

/** 
 * @brief 从串口读取数据，直到读取到指定字节数或超时
 * @param buffer 存储读取的数据
 * @param len 要读取的字节数
 * @param timeout_ms 超时时间，单位毫秒
 * @return 实际读取到的字节数，失败或超时返回 -1
 */
int SerialDriver::readUntil(uint8_t* buffer, size_t len, int timeout_ms) {
    size_t read_count = 0;
    struct pollfd pfd;
    pfd.fd = fd_;
    pfd.events = POLLIN; // 关注可读事件

    while (read_count < len) {
        // 等待事件发生，timeout_ms 为总剩余时间
        int ret = poll(&pfd, 1, timeout_ms);

        if (ret < 0) {
            if (errno == EINTR) continue; // 被信号中断，继续
            return -1; // 真正出错
        } 
        else if (ret == 0) {
            // 时间到了，但依然没读够 len 字节
            return read_count > 0 ? read_count : -1; 
        }

        // 走到这里说明 fd_ 真的有数据可以读了
        int n = read(fd_, buffer + read_count, len - read_count);
        if (n > 0) {
            read_count += n;
        } else if (n < 0) {
            return -1; // 读取出错
        }
    }
    return read_count;
}

/**
 * 向串口写入数据
 * @param data 要发送的数据
 * @param size 数据长度
 * @return 实际写入字节数
 */
int SerialDriver::SerialWrite(const uint8_t* data, size_t size) {
    return write(fd_, data, size);
}

/**
 * 检查串口是否打开
 * @return 打开返回 true，未打开返回 false
 */
bool SerialDriver::SeriaIsOpen() const {
    return is_open_;
}
} // namespace HAL