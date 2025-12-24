#ifndef __KEY_H__
#define __KEY_H__
#include <string>
#include "linux/input.h"
namespace HAL {

/**
 * @brief 按键驱动类
 */
class KeyDriver {
public:
  /**
   * @brief 按键值枚举类
   */
  enum Value {
    FAIL = -1,       // 读取失败
    NONE = 0,        // 没有按下
    SHORT_PRESS = 1, // 短按
    LONG_PRESS = 2,  // 长按
  };

public:
  KeyDriver(const std::string &dev_path);
  ~KeyDriver();

  Value readKeyEvent(); // 读取按键值

private:
  struct input_event in_ev_;  // 输入事件结构体
  std::string dev_path_;      // 设备路径
  int fd_;                    // 文件描述符
};

} // namespace HAL
#endif
