#ifndef __LED_H__
#define __LED_H__
#include <string>   // 包含字符串头文件

namespace HAL {

/**
 * @brief LED驱动类
 * @details 该类用于控制IMX6ULL开发板上的LED灯。
 */
class LedsDriver {
public:
  LedsDriver(std::string port);          // 构造函数
  ~LedsDriver();                         // 析构函数

  bool setBrightness(bool state);        // 设置LED亮度 true为亮 false为灭
  bool setTrigger(std::string trigger);  // 设置LED触发模式

private:
  std::string brightness_path_;   // 亮度值文件路径 
  std::string trigger_path_;      // 触发模式文件路径
  int brightness_fd_;             // 文件描述符
  int trigger_fd_;                // 文件描述符
};

} // namespace HAL

#endif // __LED_H__

