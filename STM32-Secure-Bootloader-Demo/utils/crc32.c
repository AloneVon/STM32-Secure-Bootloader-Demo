/*
 * crc32.c
 * 核心功能：标准 CRC32 算法实现 (Polynomial: 0xEDB88320)
 * 用于校验固件传输的完整性
 */

#include <stdint.h>

#define CRC32_POLY 0xEDB88320

/* 软件计算 CRC32 */
uint32_t CRC32_Calculate(const uint8_t *data, uint32_t len) {
    uint32_t crc = 0xFFFFFFFF; // 初始值

    for (uint32_t i = 0; i < len; i++) {
        crc ^= data[i]; // XOR 当前字节

        // 对每一位进行处理
        for (uint8_t j = 0; j < 8; j++) {
            if (crc & 1) {
                crc = (crc >> 1) ^ CRC32_POLY;
            } else {
                crc >>= 1;
            }
        }
    }

    return ~crc; // 结果取反
}

/* 校验固件完整性 */
/* 假设固件最后 4 字节存储了预期的 CRC 值 */
int Verify_Firmware_Integrity(uint32_t start_addr, uint32_t size) {
    uint8_t *pData = (uint8_t *)start_addr;
    uint32_t actual_len = size - 4;
    
    // 计算除最后4字节外的内容
    uint32_t cal_crc = CRC32_Calculate(pData, actual_len);
    
    // 读取固件末尾的预期 CRC
    uint32_t expected_crc = *(uint32_t *)(start_addr + actual_len);

    return (cal_crc == expected_crc);
}