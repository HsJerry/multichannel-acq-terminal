#include "stm32f10x.h"
#include "app_main.h"
/*
 * 多通道数据采集终端 (标准库 V3.5.0)
 * 触发链: TIM3 TRGO(1kHz) -> ADC1 规则组(PA2/PA3 扫描) -> DMA1_CH1 循环搬运
 * 节拍:   TIM2 10ms 中断只置标志, 业务全部在主循环处理
 * 上传:   JustFloat 协议 4 通道 (2 原始值 + 2 电压) -> VOFA+
 * main 里没有业务代码, 全部在 app_main.c
 */
int main()
{	
	/* NVIC 分组全工程只在这里设一次 */
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

    App_Init();

    while (1)
    {
        App_Process();
    }
	 
}
