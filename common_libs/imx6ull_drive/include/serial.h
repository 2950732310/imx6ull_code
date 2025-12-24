#ifndef __SERIAL_H__
#define __SERIAL_H__
#include <string>
#include <termios.h>
namespace HAL {

class SerialDriver {
public:
    /**
     * @brief 构造函数，初始化成员变量
     * @param port 串口设备路径，例如 "/dev/ttyS1"
     * @param baudrate 波特率，例如 B115200
     * @param data_bits 数据位，例如 8
     * @param stop_bits 停止位，例如 1
     * @param parity 校验位，例如 'N'
     */
    SerialDriver(const std::string& port, int baudrate, int data_bits, int stop_bits, char parity);
    /**
     * @brief 析构函数，关闭串口，防止资源泄漏
     */
    ~SerialDriver();
    /**
     * @brief 从串口读取数据
     * @param buffer 存储读取的数据
     * @param size 最大读取字节数
     * @return 读取到的字节数，失败或无数据返回 -1
     */
    int SerialRead(uint8_t* buffer, size_t size);
    /**
     * @brief 从串口读取数据，直到读取到指定字节数或超时
     * @param buffer 存储读取的数据
     * @param len 要读取的字节数
     * @param timeout_ms 超时时间，单位毫秒
     * @return 实际读取到的字节数，失败或超时返回 -1
     */
    int readUntil(uint8_t* buffer, size_t len, int timeout_ms);
    /**
     * @brief 向串口写入数据
     * @param data 要发送的数据
     * @param size 数据长度
     * @return 实际写入字节数
     */
    int SerialWrite(const uint8_t* data, size_t size);
    /**
     * @brief 检查串口是否打开
     * @return 打开返回 true，未打开返回 false
     */
    bool SeriaIsOpen() const;
    /**
     * @brief 配置串口参数
     * @param baudrate 波特率
     * @param data_bits 数据位
     * @param stop_bits 停止位
     * @param parity 校验位
     * @return 成功返回 0，失败返回 -1
     */
    int configureSerial(int baudrate , int data_bits, int stop_bits, char parity);          // 配置串口参数

private:
    speed_t mapBaudrate(int baudrate);  // 波特率映射函数
    int fd_;                            // 串口文件描述符
    std::string port_;                  // 串口设备路径
    bool is_open_;                      // 串口是否打开
};

} // namespace HAL

#endif // __SERIAL_H__
