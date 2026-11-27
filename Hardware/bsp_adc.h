#ifndef __BSP_ADC_H
#define __BSP_ADC_H



/*对应返还数据的两个通道*/
#define ADC_CH_POT    0   // PA2 = 电位器 (rank1, CH2) 
#define ADC_CH_LIGHT  1   // PA3 = 光敏   (rank2, CH3) 

void bsp_adc_Init(void);	//初始化ADC(ADC由TIM3信号触发)，DMA(DMA开启中断)
void ADC_DmaTCHandler(void);	//仅由 DMA1_CH1 中断调用：快照两通道数据并置标志位
uint8_t ADC_DataReady(void);	//返还标志位：1 表示有新样本
void ADC_ClearReady(void);      //清除标志位（读后即焚）
uint16_t ADC_GetRaw(uint8_t ch);	//返还原始值
float ADC_GetVoltage(uint8_t ch); //返还电压值

#endif
