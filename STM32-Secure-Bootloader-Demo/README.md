# STM32 Secure Bootloader (OTA Demo)

## 📖 项目简介
本项目实现了一个轻量级的嵌入式 **Bootloader**，用于验证 IAP (In-Application Programming) 固件升级流程。
项目核心在于对 STM32 内部 Flash 的分区管理，以及基于 CRC32 的固件完整性校验，确保系统在升级过程中的安全性与可靠性。

## 🚀 核心技术点
* **Memory Map Management**: 将 Flash 划分为 Bootloader 区 (0x08000000) 和 App 区 (0x08020000)。
* **Firmware Verification**: 引入 CRC32 算法防止固件传输错误导致的变砖风险。
* **Context Switching**: 深入理解 ARM Cortex-M4 内核的中断向量表重定向 (`SCB->VTOR`) 与堆栈指针 (`MSP`) 重置机制。

## 📂 模块说明
* `bootloader_core/`: 包含 Flash 擦写驱动与跳转汇编指令实现。
* `utils/`: 标准 CRC32 校验算法实现。