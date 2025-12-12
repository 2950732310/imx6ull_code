#ifndef HELLO_H
#define HELLO_H
#include <string>

class Hello {
public:
    void sayHello(); 
    std::string getVersion();       // 获取版本号

private:
    std::string version = "1.0.0";  // 版本号

};

#endif // HELLO_H