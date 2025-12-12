#ifndef LED_H
#define LED_H
#include <string>   // 包含字符串头文件
#include <fstream>  // 包含文件流头文件

/**
 * @brief LED驱动类
 * @details 该类用于控制IMX6ULL开发板上的LED灯。
 */
class LedsDriver {
public:
  LedsDriver(std::string port);    
  ~LedsDriver();   

  void setBrightness(bool state);        // 设置LED亮度 true为亮 false为灭
  bool getBrightness();                  // 获取LED亮度 true为亮 false为灭
  void setTrigger(std::string trigger);  // 设置LED触发模式
  std::string getTrigger();              // 获取LED触发模式

private:
  std::string brightness_path_;   // 亮度值文件路径 imx6ull为GPIO控制所以只有亮和灭
  std::string trigger_path_;      // 触发模式文件路径
  std::fstream brightness_file_;  // 亮度值文件流
  std::fstream trigger_file_;     // 触发模式文件流
};

#endif // LED_H

