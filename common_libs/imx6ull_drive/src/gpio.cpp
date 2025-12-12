#include "gpio.h"
#include <iostream>
#include <unistd.h>

/**
 * @brief GPIO驱动类构造函数
 * @details
 * 该构造函数用于初始化GPIO驱动类，包括导出GPIO引脚、设置GPIO方向和默认值。
 * @param gpio_value_ GPIO引脚值，例如GPIO1_23对应的值为23
 * @param direction GPIO方向，IN为输入，OUT为输出
 */
GpioDriver::GpioDriver(unsigned int gpio_value_, Direction direction, Value value)
    : gpio_value_(gpio_value_), direction_(direction), value_(value) {
  // 使用局部作用域确保 export_file 立即关闭，释放文件句柄
  {
    std::ofstream export_file("/sys/class/gpio/export");
    if (!export_file.is_open()) {
      throw std::runtime_error(
          "Failed to open /sys/class/gpio/export. Check root permissions.");
    }
    export_file << gpio_value_ << std::flush;
  }

  usleep(10000); // 延迟 10,000 微秒 (10 毫秒)

  port_ = "/sys/class/gpio/gpio" + std::to_string(gpio_value_) + "/";

  /** 打开GPIO方向和控制文件 */
  gpio_direction_file_.open(port_ + "direction", std::ios::in | std::ios::out);
  gpio_value_file_.open(port_ + "value", std::ios::in | std::ios::out);

  /* 检查GPIO方向文件和值文件是否成功打开 */
  if (!gpio_direction_file_.is_open() || !gpio_value_file_.is_open()) {
    throw std::runtime_error(
        "Failed to open GPIO direction or value file for pin " +
        std::to_string(gpio_value_) +
        ". Check if it was exported successfully.");
  }

  /* 设置GPIO方向和默认值 */
  gpio_direction_file_.seekp(0);
  if (direction_ == Direction::IN) {
    gpio_direction_file_ << "in" << std::flush; // 设置GPIO方向为输入
  } else {
    gpio_direction_file_ << "out" << std::flush; // 设置GPIO方向为输出

    gpio_value_file_.seekp(0);
    if (value_ == Value::LOW) {
      gpio_value_file_ << "0" << std::flush; // 设置GPIO默认值为低电平
    } else {
      gpio_value_file_ << "1" << std::flush; // 设置GPIO默认值为高电平
    }
  }
}

/**
 * @brief GPIO驱动类析构函数
 * @details 该析构函数用于释放GPIO驱动类占用的资源，包括关闭GPIO方向和值文件流。
 */
GpioDriver::~GpioDriver() {
  /* 关闭GPIO方向和控制文件 */
  gpio_direction_file_.close();
  gpio_value_file_.close();
  
  /** 删除导出的GPIO引脚 带异常处理 */
  try {
    std::ofstream unexport_file("/sys/class/gpio/unexport");    
    if (unexport_file.is_open()) {
      unexport_file << gpio_value_ << std::flush;                 
    } else {
      // 保持警告输出
      std::cerr << "Warning: Failed to open unexport file for pin "
                << gpio_value_ << ". GPIO resource remains exported."
                << std::endl;
    }
  } catch (const std::exception &e) {
    std::cerr << "Error during safe GPIO unexport for pin " << gpio_value_
              << ": " << e.what() << std::endl;
  } catch (...) {
    std::cerr << "Unknown error during safe GPIO unexport for pin "
              << gpio_value_ << std::endl;
  }
}

/**
 * @brief 设置GPIO方向
 * @param direction GPIO方向，IN为输入，OUT为输出
 */
void GpioDriver::setDirection(Direction direction) {
  gpio_direction_file_.seekp(0);
  gpio_direction_file_ << (direction == Direction::IN ? "in" : "out")
                       << std::flush;
}

/**
 * @brief 设置GPIO值
 * @param value GPIO值，0为低电平，1为高电平
 */
void GpioDriver::setValue(Value value) {
  gpio_value_file_.seekp(0);
  gpio_value_file_ << (value == Value::LOW ? "0" : "1") << std::flush;
}

/**
 * @brief 获取GPIO值
 * @return GPIO值，0为低电平，1为高电平
 */
GpioDriver::Value GpioDriver::getValue() {
  gpio_value_file_.clear();
  gpio_value_file_.seekg(0);
  int value_int;
  gpio_value_file_ >> value_int;
  return (value_int == 0) ? Value::LOW : Value::HIGH;
}
