#include "led.h"
#include <fcntl.h>          // 包含文件控制头文件
#include <unistd.h>         // 包含unistd头文件
#include <iostream>


namespace HAL {

/**
 * @brief 构造函数
 * @param port LED设备路径
 */
LedsDriver::LedsDriver(std::string port)
  : brightness_path_(port + "/brightness"),
    trigger_path_(port + "/trigger")
{
  /* 打开亮度值文件描述符 */
  brightness_fd_ = open(brightness_path_.c_str(), O_RDWR);  
  if (brightness_fd_ == -1)
  {
    throw std::runtime_error("Failed to open LED files.");
  }
  
  /* 打开触发模式文件描述符 */
  trigger_fd_ = open(trigger_path_.c_str(), O_RDWR);       
  if (trigger_fd_ == -1)
  {
    close(brightness_fd_);                                // 关闭亮度值文件描述符
    throw std::runtime_error("Failed to open LED files.");
  }

  /* 设置LED初始化状态 */
  setTrigger("none");             // 设置触发模式为none
  setBrightness(false);     // 设置亮度为灭
}

/**
 * @brief 析构函数
 */
LedsDriver::~LedsDriver() {
  setTrigger("none");             // 设置触发模式为none
  setBrightness(false);     // 设置亮度为灭
  close(brightness_fd_);       // 关闭亮度值文件描述符
  close(trigger_fd_);          // 关闭触发模式文件描述符
}

/**
 * @brief 设置LED亮度
 * @param state true为亮 false为灭
 */
bool LedsDriver::setBrightness(bool state) {
  if (state) {
    if(write(brightness_fd_, "1", 1) < 0)
    {
      return false;
    }
  } else {
    if(write(brightness_fd_, "0", 1) < 0)
    {
      return false;
    }
  }
  return true;
}

/**
 * @brief 设置LED触发模式
 * @param trigger 触发模式字符串
 */
bool LedsDriver::setTrigger(std::string trigger) {
  if(write(trigger_fd_, trigger.c_str(), trigger.size()) < 0)
  {
    return false;
  }
  return true;
}


} // namespace HAL
