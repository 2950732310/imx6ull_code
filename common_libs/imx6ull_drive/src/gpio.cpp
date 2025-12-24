#include "gpio.h"
#include <fcntl.h>    
#include <unistd.h>
#include <iostream>


namespace HAL {
/**
 * @brief GPIO驱动类构造函数
 * @details
 * 该构造函数用于初始化GPIO驱动类，包括导出GPIO引脚、设置GPIO方向和默认值。
 * @param gpio_value_ GPIO引脚值，例如GPIO1_23对应的值为23
 * @param direction GPIO方向，IN为输入，OUT为输出
 */
GpioDriver::GpioDriver(unsigned int gpio_value_, Direction direction,Value value)
    : gpio_value_(gpio_value_), direction_(direction), value_(value) {
  /* 打开GPIO导出文件 */
  gpio_edge_fd_ = open("/sys/class/gpio/export", O_WRONLY);
  if (gpio_edge_fd_ == -1) {
    throw std::runtime_error(
        "Failed to open /sys/class/gpio/export. Check root permissions.");
  }
  /* 导出GPIO引脚 */
  if (write(gpio_edge_fd_, std::to_string(gpio_value_).c_str(), std::to_string(gpio_value_).length()) < 0) {
    throw std::runtime_error(
        "Failed to export GPIO pin " + std::to_string(gpio_value_) +
        ". Check if it is already exported.");
  }
  usleep(10000); // 延迟 10,000 微秒 (10 毫秒)
  close(gpio_edge_fd_);

  /* 构建GPIO引脚路径 */
  port_ = "/sys/class/gpio/gpio" + std::to_string(gpio_value_) + "/";
  /* 打开GPIO方向控制文件 */
  gpio_dir_fd_ = open((port_ + "direction").c_str(), O_RDWR);
  if (gpio_dir_fd_ == -1) {
    throw std::runtime_error(
        "Failed to open GPIO direction file for pin " +
        std::to_string(gpio_value_) +
        ". Check if it was exported successfully.");
  }
  /* 打开GPIO值控制文件 */
  gpio_value_fd_ = open((port_ + "value").c_str(), O_RDWR);
  if (gpio_value_fd_ == -1) {
    close(gpio_dir_fd_);
    throw std::runtime_error(
        "Failed to open GPIO value file for pin " +
        std::to_string(gpio_value_) +
        ". Check if it was exported successfully.");
  }

  /* 设置GPIO方向和默认值 */
  if (setDirection(direction) == false) {
    throw std::runtime_error(
        "Failed to set GPIO direction for pin " +
        std::to_string(gpio_value_) +
        ". Check if it was exported successfully.");
  }
  if (setValue(value) == false) {
    throw std::runtime_error(
        "Failed to set GPIO value for pin " +
        std::to_string(gpio_value_) +
        ". Check if it was exported successfully.");
  }
}

/**
 * @brief GPIO驱动类析构函数
 * @details 该析构函数用于释放GPIO驱动类占用的资源，包括关闭GPIO方向和值文件流。
 */
GpioDriver::~GpioDriver() {
  /* 关闭GPIO方向和控制文件 */
  close(gpio_dir_fd_);
  close(gpio_value_fd_);

  /* 删除导出的GPIO引脚 带异常处理 */
  try{
    gpio_edge_fd_ = open("/sys/class/gpio/unexport", O_WRONLY);
    if (gpio_edge_fd_ == -1) {
      throw std::runtime_error(
          "Failed to open /sys/class/gpio/unexport. Check root permissions.");
    }
    dprintf(gpio_edge_fd_, "%d", gpio_value_);
    usleep(10000); // 延迟 10,000 微秒 (10 毫秒)
    close(gpio_edge_fd_);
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
bool GpioDriver::setDirection(Direction direction) {
  lseek(gpio_value_fd_, 0, SEEK_SET);
  return (write(gpio_dir_fd_, (direction == Direction::IN ? "in" : "out"), 2) == 2);
}

/**
 * @brief 设置GPIO值
 * @param value GPIO值，0为低电平，1为高电平
 */
bool GpioDriver::setValue(Value value) {
  lseek(gpio_value_fd_, 0, SEEK_SET);
  return (write(gpio_value_fd_, (value == Value::LOW ? "0" : "1"), 1) == 1);
}

/**
 * @brief 获取GPIO值
 * @return GPIO值，0为低电平，1为高电平
 */
GpioDriver::Value GpioDriver::getValue() {
  lseek(gpio_value_fd_, 0, SEEK_SET);
  char value_char;
  if (read(gpio_value_fd_, &value_char, sizeof(value_char)) != sizeof(value_char)) {
    return Value::FAIL;
  }
  return (value_char == '0') ? Value::LOW : Value::HIGH;
}
} // namespace HAL
