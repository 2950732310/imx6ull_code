# ====================================================================
# i.MX 6ULL 交叉编译工具链配置 (硬编码绝对路径版)
# ====================================================================

SET(CMAKE_SYSTEM_NAME Linux)
SET(CMAKE_SYSTEM_PROCESSOR arm)

# 1. 目标系统根目录
SET(SDKTARGETSYSROOT "/opt/fsl-imx-x11/4.1.15-2.1.0/sysroots/cortexa7hf-neon-poky-linux-gnueabi")
SET(CMAKE_SYSROOT ${SDKTARGETSYSROOT})

# 2. 直接指定编译器的绝对路径 
SET(CMAKE_C_COMPILER   "/opt/fsl-imx-x11/4.1.15-2.1.0/sysroots/x86_64-pokysdk-linux/usr/bin/arm-poky-linux-gnueabi/arm-poky-linux-gnueabi-gcc")
SET(CMAKE_CXX_COMPILER "/opt/fsl-imx-x11/4.1.15-2.1.0/sysroots/x86_64-pokysdk-linux/usr/bin/arm-poky-linux-gnueabi/arm-poky-linux-gnueabi-g++")
SET(CMAKE_AR           "/opt/fsl-imx-x11/4.1.15-2.1.0/sysroots/x86_64-pokysdk-linux/usr/bin/arm-poky-linux-gnueabi/arm-poky-linux-gnueabi-ar")
SET(CMAKE_RANLIB       "/opt/fsl-imx-x11/4.1.15-2.1.0/sysroots/x86_64-pokysdk-linux/usr/bin/arm-poky-linux-gnueabi/arm-poky-linux-gnueabi-ranlib")

# 3. 指定编译标志
SET(TARGET_ARCH_FLAGS "-march=armv7ve -mfpu=neon -mfloat-abi=hard -mcpu=cortex-a7")
SET(CMAKE_C_FLAGS   "${TARGET_ARCH_FLAGS}" CACHE STRING "C Compiler Flags")
SET(CMAKE_CXX_FLAGS "${TARGET_ARCH_FLAGS}" CACHE STRING "C++ Compiler Flags")
SET(CMAKE_EXE_LINKER_FLAGS "-Wl,-O1 -Wl,--hash-style=gnu -Wl,--as-needed" CACHE STRING "Linker Flags")

# 4. 配置查找行为
SET(CMAKE_FIND_ROOT_PATH ${SDKTARGETSYSROOT})
SET(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER) 
SET(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)  
SET(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)