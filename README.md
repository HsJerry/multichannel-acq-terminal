# Multichannel Acquisition Terminal（多通道数据采集终端）

基于 **STM32F103C8T6 + 标准外设库 V3.5.0** 的多通道数据采集终端：定时器触发 ADC 双通道采样，DMA 循环搬运，滑动平均滤波后以 JustFloat 协议上传 VOFA+ 实时画曲线。

> 这是我的嵌入式学习第一个完整项目（热身项目），重点打通「定时器触发 → ADC → DMA → 串口协议 → 上位机可视化」整条数据链路。

## 数据流

```
                1kHz TRGO            规则组扫描            循环搬运
   ┌────────┐ ────────► ┌────────┐ ────────► ┌─────────────┐
   │  TIM3  │           │  ADC1  │           │  DMA1_CH1   │
   └────────┘           └────────┘           └──────┬──────┘
                                                    │ TC 中断快照
                                                    ▼
   ┌────────┐   10ms节拍  ┌─────────────────────────────┐
   │  TIM2  │ ──────────► │  App 状态机 (IDLE/CONT/TRIG) │
   └────────┘             └──────────────┬──────────────┘
                                         │ 100ms 一帧
                                         ▼
                                  ┌─────────────┐     ┌────────┐
                                  │   USART1    │ ──► │ VOFA+  │
                                  │  JustFloat  │     └────────┘
                                  └─────────────┘
```

- **CH1/CH3**：电位器（PA2，ADC12_IN2）原始值 + 电压
- **CH2/CH4**：光敏电阻（PA3，ADC12_IN3）原始值 + 电压

## 效果演示

<!-- 截图放仓库里 docs/ 目录，按实际文件名替换 -->
![VOFA+ 曲线](docs/vofa_curves.png)

## 功能

- 三模式状态机（按键 PA6 切换）：IDLE 慢闪 / CONTINUOUS 100ms 连续上传 / TRIGGER 单次快照，再按上传
- 按键定时器扫描消抖（20ms 稳定窗口），全工程无 delay 阻塞
- 滑动平均滤波（窗口 16，环形缓冲 O(1) 更新）
- 呼吸灯 PWM（TIM2_CH1 → PA0，10ms 一档三角波）
- 串口命令 `START` / `STOP`（回车结尾，中断收行 + 主循环解析）
- 模式掉电保存（Flash 最后一页 0x0800FC00，魔数校验，上电恢复）

## 分层结构

```
├── Hardware/
│   ├── bsp_adc.c       触发链配置：TIM3 TRGO → ADC1 → DMA1_CH1，TC 中断快照
│   ├── bsp_timer.c     TIM2 10ms 节拍 + PWM 呼吸灯
│   ├── bsp_key_led.c   按键扫描消抖 + LED
│   ├── bsp_uart.c      USART1 收发 + 中断收行 + fputc 重定向
│   ├── filter.c        滑动平均滤波（driver 层，无硬件依赖）
│   ├── proct.c         JustFloat 组帧协议（driver 层）
│   └── app_main.c      状态机 + 命令解析 + Flash 掉电保存（app 层）
├── User/
│   ├── main.c          仅 NVIC 分组 + Init + Process，零业务代码
│   └── stm32f10x_it.c  三个 ISR 统一在此，只做快照/置标志
└── TROUBLESHOOTING.md  踩坑记录
```

依赖方向：`app → driver → bsp → 寄存器`，单向，禁止反向 include。

## 踩坑记录（精选）

完整版见 [TROUBLESHOOTING.md](TROUBLESHOOTING.md)，挑三个印象最深的：

**1. DMA 地址被强转截断**
`(uint16_t)&ADC_Value` 把 32 位 SRAM 地址截成了低 16 位，DMA 往错误地址写数据——编译不报错、`ADC_Value` 恒为 0，排查半天。教训：指针/地址永远配 `(uint32_t)`。

**2. NVIC 使能错了中断通道**
定时器用的是 TIM2，NVIC 里使能的却是 `TIM1_UP_IRQn`——整个节拍系统静默瘫痪，按键、LED 全没反应。教训：外设和中断通道号要成对检查。

**3. 文件分配问题**
在写程序的过程中，无论是文件的分配，还是每个文件里对应的函数和宏定义都分配的十分混乱，导致一个问题出现错误需要修改多个函数甚至是多个文件，而且在写程序的过程中文件的内容很模糊，后续会有不知道具体怎么写的困扰。
教训： 铁律一：一个模块只做一件事
       铁律二：数据结构的所有权归模块，外部只能通过函数访问
       
       所写文件应当分为四层，严格遵守每个文件应该做的事情，不越界
       应用层 app         状态机 / 业务决策 / 何时采样、何时上传
      ↑
驱动层 driver      纯算法：滤波、协议组包、单位换算（不含任何 STM32 头文件）
      ↑
板级层 bsp         外设初始化 + 读写接口（唯一允许操作寄存器的一层）
      ↑
硬件外设           TIM / ADC / DMA / USART / GPIO

## 硬件资源

| 资源 | 用途 |
|---|---|
| PA2 / PA3 | 电位器 / 光敏（模拟输入） |
| PA6 | 按键（上拉输入） |
| PA0 | LED（TIM2_CH1 PWM） |
| PA9 / PA10 | USART1 TX / RX（115200, 8N1） |
| TIM3 | 1kHz TRGO 触发 ADC |
| DMA1_CH1 | ADC 结果循环搬运（HalfWord） |
| Flash 0x0800FC00 | 模式掉电保存 |

## 构建

Keil uVision5 + STM32F10X StdPeriph Library V3.5.0，勾选 **Use MicroLIB**，编译宏 `USE_STDPERIPH_DRIVER,STM32F10X_MD`。打开 `Project.uvprojx` 直接 Rebuild。

## 上位机

VOFA+ 选 **JustFloat** 模式、115200，每帧 4 个 float（2 原始值 + 2 电压）+ 帧尾 `00 00 80 7F`。
