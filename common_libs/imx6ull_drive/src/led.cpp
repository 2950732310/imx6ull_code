#include "led.h"
#include <iostream>

/**
 * @brief 构造函数
 * @param port LED设备路径
 */
LedsDriver::LedsDriver(std::string port)
  : brightness_path_(port + "/brightness"),
    trigger_path_(port + "/trigger")
{
  /* 打开亮度值和触发模式文件流 */
  brightness_file_.open(brightness_path_, std::ios::out | std::ios::in);  
  trigger_file_.open(trigger_path_, std::ios::out | std::ios::in);       

  /* 判断led设备文件是否打开 */
  if (!brightness_file_.is_open() || !trigger_file_.is_open())
  {
    throw std::runtime_error("Failed to open LED files.");
  }
  setTrigger("none");             // 设置触发模式为none
  setBrightness(false);     // 设置亮度为灭

}

/**
 * @brief 析构函数
 */
LedsDriver::~LedsDriver() {
  brightness_file_.close();  // 关闭亮度值文件流
  trigger_file_.close();     // 关闭触发模式文件流
}

/**
 * @brief 设置LED亮度
 * @param state true为亮 false为灭
 */
void LedsDriver::setBrightness(bool state) {
  if (state) {
    brightness_file_ << "1" << std::flush;  // 写入1并刷新文件缓冲区 必须使用std::flush刷新缓冲区
  } else {
    brightness_file_ << "0" << std::flush;  // 写入0并刷新文件缓冲区
  }
}

/**
 * @brief 获取LED亮度
 * @return true 为亮 false 为灭
 */
bool LedsDriver::getBrightness() {
  std::string brightness_str;
  brightness_file_.clear();            // 清除文件流状态
  brightness_file_.seekg(0);           // 移动文件指针到开头
  brightness_file_ >> brightness_str;  // 从文件中读取亮度值
  return (brightness_str == "1");      // 如果亮度值为1则为亮否则为灭
}

/**
 * @brief 设置LED触发模式
 * @param trigger 触发模式字符串
 */
void LedsDriver::setTrigger(std::string trigger) {
  trigger_file_ << trigger << std::flush;   // 写入触发模式并刷新文件缓冲区
}

/**
 * @brief 获取LED触发模式
 * @param trigger 触发模式字符串引用
 */
std::string LedsDriver::getTrigger() {
  std::string trigger_str;
  trigger_file_.clear();           // 清除文件流状态
  trigger_file_.seekg(0);          // 移动文件指针到开头
  trigger_file_ >> trigger_str;    // 从文件中读取触发模式
  return trigger_str;
}