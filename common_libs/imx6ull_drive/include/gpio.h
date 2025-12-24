#ifndef __GPIO_H__
#define __GPIO_H__
#include <string>

namespace HAL {
/**
 * @brief GPIO驱动类
 * @details 该类用于控制IMX6ULL开发板上的GPIO引脚。
 */
class GpioDriver {
public:
  /* GPIO方向枚举 */
  enum Direction {
    IN = 0,
    OUT = 1
  };

  /* GPIO值枚举 */
  enum Value {
    FAIL = -1,
    LOW = 0,
    HIGH = 1
  };

  GpioDriver(unsigned int gpio_value_, Direction direction, Value value);    
  ~GpioDriver();   

  bool setDirection(Direction direction);        // 设置GPIO方向 IN 或 OUT
  bool setValue(Value value);                    // 设置GPIO值 LOW 或 HIGH
  Value getValue();                              // 获取GPIO值

private:
  unsigned int gpio_value_;                       // GPIO引脚
  Value value_;                                   // GPIO默认值
  Direction direction_;                           // GPIO默认方向
  std::string port_;                              // GPIO端口路径
  int gpio_dir_fd_;                               // GPIO方向文件描述符
  int gpio_value_fd_;                             // GPIO值文件描述符
  int gpio_edge_fd_;                              // GPIO边缘文件描述符
};

} // namespace HAL
#endif // __GPIO_H__
