#ifndef GPIO_H
#define GPIO_H
#include <string>
#include <fstream>

class GpioDriver {
public:
  /* GPIO方向枚举 */
  enum Direction {
    IN = 0,
    OUT = 1
  };

  /* GPIO值枚举 */
  enum Value {
    LOW = 0,
    HIGH = 1
  };

  GpioDriver(unsigned int gpio_value_, Direction direction, Value value);    
  ~GpioDriver();   

  void setDirection(Direction direction);        // 设置GPIO方向 IN 或 OUT
  void setValue(Value value);                    // 设置GPIO值 LOW 或 HIGH
  Value getValue();                              // 获取GPIO值

private:
  unsigned int gpio_value_;                       // GPIO引脚
  Value value_;                                   // GPIO默认值
  Direction direction_;                           // GPIO方向
  std::string port_;                              // GPIO端口路径
  std::fstream gpio_direction_file_;              // GPIO方向文件流
  std::fstream gpio_value_file_;                  // GPIO值文件流
};


#endif // GPIO_H
