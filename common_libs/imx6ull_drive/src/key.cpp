#include "key.h"
#include <fcntl.h>
#include <unistd.h>
#include <iostream>

namespace HAL {
/**
 * @brief 构造函数
 * @param dev_path 按键设备文件路径
 */
KeyDriver::KeyDriver(const std::string &dev_path) : dev_path_(dev_path) {
  /* 打开按键设备文件 */
  fd_ = open(dev_path_.c_str(), O_RDONLY | O_NONBLOCK);
  /* 判断按键设备文件是否打开 */
  if (fd_ == -1) {
    throw std::runtime_error("Failed to open key file at path: " + dev_path_);
  }
}

/**
 * @brief 析构函数
 */
KeyDriver::~KeyDriver() { 
  close(fd_);      // 关闭按键设备文件
}

/**
 * @brief 读取按键事件
 * @return KeyDriver::Value 按键值
 */
KeyDriver::Value KeyDriver::readKeyEvent() 
{
  ssize_t n = read(fd_, &in_ev_, sizeof(in_ev_)) != sizeof(in_ev_);
  /* 读取按键事件 */
  if (n < 0) 
  {
    // errno == EAGAIN 代表现在缓冲区没数据，这是非阻塞模式下的正常现象
    if (errno == EAGAIN || errno == EWOULDBLOCK) {
        return Value::NONE; 
    }
    return Value::FAIL; // 真正的硬件或系统错误
  }
  /* 判断是否为按键事件 并返回按下类型 */
  if (in_ev_.type == EV_KEY ) {
    switch (in_ev_.value) {
    case 0:
      return Value::NONE;
    case 1:
      return Value::SHORT_PRESS;
    case 2:
      return Value::LONG_PRESS;
    default:
      return Value::FAIL;
    }
  }
  return Value::FAIL;
}

} // namespace HAL
