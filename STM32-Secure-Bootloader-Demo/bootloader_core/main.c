/*
 * main.c
 * 核心功能：检查升级标志，校验固件，跳转至 APP 区
 */
#include "stm32f4xx_hal.h"

// 定义 Flash 分区地址
#define APP_START_ADDRESS   0x08020000  // 假设 APP 存放在 128KB 以后

typedef void (*pFunction)(void);

void JumpToApplication(void) {
    uint32_t JumpAddress;
    pFunction Jump_To_Application;

    // 1. 检查栈顶地址是否合法 (确保 0x08020000 处有有效数据)
    if (((*(uint32_t*)APP_START_ADDRESS) & 0x2FFE0000) == 0x20000000) {
        
        // 2. 关闭所有中断 (至关重要！否则跳转后中断向量表乱飞导致 HardFault)
        __disable_irq();
        
        // 3. 获取 Reset Handler 地址
        JumpAddress = *(uint32_t*) (APP_START_ADDRESS + 4);
        Jump_To_Application = (pFunction) JumpAddress;

        // 4. 设置主堆栈指针 (MSP)
        __set_MSP(*(uint32_t*) APP_START_ADDRESS);

        // 5. 跳转！
        Jump_To_Application();
    }
}

int main(void) {
    HAL_Init();
    // SystemClock_Config(); // 初始化时钟
    
    // TODO: 检查 Flash 指定位置是否有 OTA 升级标志位
    // if (Check_OTA_Flag()) { 
    //     Verify_CRC32();
    //     Flash_Write_App();
    // }
    
    JumpToApplication();
    
    while (1); // 永远不应该运行到这里
}