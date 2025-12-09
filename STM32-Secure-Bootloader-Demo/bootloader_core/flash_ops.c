/*
 * flash_ops.c
 * 核心功能：STM32 片内 Flash 的擦除与写入封装
 * Flash 写入前必须先擦除，且写入时需要解锁 Flash 控制寄存器
 */

#include "stm32f4xx_hal.h"
#include <string.h>

// 假设 APP 起始地址为 Sector 5 (0x08020000)
#define APP_START_SECTOR FLASH_SECTOR_5
#define APP_START_ADDR   0x08020000

/* 擦除 APP 区域的 Flash */
uint8_t Flash_Erase_App_Area(void) {
    FLASH_EraseInitTypeDef EraseInitStruct;
    uint32_t SectorError = 0;

    // 1. 解锁 Flash
    HAL_FLASH_Unlock();

    // 2. 配置擦除参数
    EraseInitStruct.TypeErase = FLASH_TYPEERASE_SECTORS;
    EraseInitStruct.VoltageRange = FLASH_VOLTAGE_RANGE_3; // 2.7V - 3.6V
    EraseInitStruct.Sector = APP_START_SECTOR;
    EraseInitStruct.NbSectors = 3; // 假设擦除 3 个扇区用于存放 APP

    // 3. 执行擦除 (阻塞模式)
    if (HAL_FLASHEx_Erase(&EraseInitStruct, &SectorError) != HAL_OK) {
        HAL_FLASH_Lock();
        return 0; // 擦除失败
    }

    // 4. 上锁
    HAL_FLASH_Lock();
    return 1; // 成功
}

/* 将数据写入 Flash 指定地址 */
/* 注意：STM32F4 通常支持按字 (Word, 32-bit) 写入 */
uint8_t Flash_Write_App(uint32_t write_addr, uint32_t *data_ptr, uint32_t len_in_words) {
    HAL_FLASH_Unlock();

    for (uint32_t i = 0; i < len_in_words; i++) {
        // 校验地址安全性 (防止覆盖 Bootloader)
        if (write_addr < APP_START_ADDR) {
            HAL_FLASH_Lock();
            return 0; 
        }

        // 写入数据
        if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, write_addr, data_ptr[i]) != HAL_OK) {
            HAL_FLASH_Lock();
            return 0; // 写入错误
        }
        
        write_addr += 4; // 地址偏移 4 字节
    }

    HAL_FLASH_Lock();
    return 1;
}