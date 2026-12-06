# STM32 Multi-Sensor Environment Monitor

基于 STM32F103C8T6 和标准外设库（SPL）的单片机实验。采集温湿度、土壤湿度和环境光照，在 0.96 英寸 OLED 上显示，并根据阈值控制报警 LED。

## 功能

- DHT11 单总线读取温度、湿度
- ADC 采集土壤湿度传感器和光敏模块的模拟量
- SSD1306 OLED 通过硬件 I2C1 显示测量结果
- 土壤或光照超过设定阈值时控制 PA1 报警 LED
- 每次主循环间隔 1 秒，满足 DHT11 的读取间隔要求

## 硬件连接

所有模块统一使用开发板 **3.3V** 供电，所有 **GND 必须共地**。

| 模块 | 模块引脚 | STM32F103C8T6 |
| --- | --- | --- |
| OLED | SCL | PB6（I2C1_SCL） |
| OLED | SDA | PB7（I2C1_SDA） |
| DHT11 | I/O | PA2 |
| 土壤湿度传感器 | SIG | PA3（ADC1_IN3） |
| 光敏模块 | AO | PA4（ADC1_IN4） |
| 光敏模块 | DO | 不使用，悬空 |
| 报警 LED | 信号端 | PA1 |

DHT11 的 NC、土壤湿度模块的 NC 均悬空。LED 需要串联合适的限流电阻，其有效电平应按实际接法确认。

## 工程环境

- Keil MDK / µVision
- ARM Compiler 5（工程未启用 AC6）
- Device Family Pack：`Keil.STM32F1xx_DFP.2.4.0`
- 目标芯片：STM32F103C8
- 下载器：ST-Link

## 使用方法

1. 下载或克隆本仓库。
2. 使用 Keil 打开 `Project/STM32.uvprojx`。
3. 确认已安装对应的 STM32F1 Device Family Pack。
4. 编译工程，通过 ST-Link 下载到开发板。
5. 按上表接线并复位，OLED 将显示温度、湿度、Soil 和 Light。

## 目录说明

```text
Project/                 Keil 工程文件
User/main.c              主循环、数据显示和报警判断
User/dht11.c             DHT11 单总线读取
User/adc.c               ADC1 初始化与采样
User/oled/               OLED 驱动和字模
User/LED/                PA1 LED 初始化
SYSTEM/SysTick.c         微秒、毫秒延时
Libraries/               CMSIS 与 STM32 标准外设库
```

## 标定说明

ADC 原始值范围为 0～4095，对应 0～3.3V。`User/main.c` 中的土壤干燥阈值和光照阈值需要根据实际传感器、土壤和光照环境标定。

光敏模块在本次实测中表现为：光照增强时 ADC 数值减小，光照减弱时 ADC 数值增大。报警阈值与 LED 有效电平请结合实物测试结果设置。
