#include "hello.h"
#include <iostream>

/* 函数：sayHello
 * 描述：输出"Hello, World!"
 * 参数：无
 * 返回值：无
 */
void Hello::sayHello() {
    std::cout << "Hello, World!" << std::endl;
}

/* 函数：getVersion
 * 描述：返回类的版本号
 * 参数：无
 * 返回值：版本号字符串
 */
std::string Hello::getVersion() {
    return version;
}