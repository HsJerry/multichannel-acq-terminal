#ifndef __BSP_TIMER_H
#define __BSP_TIMER_H

extern volatile uint8_t g_tick_10ms;

void bsp_timer_Init(void);	//开启TIM2,TIM3,其中TIM产生10ms中断，TIM3置TRGO，1khz开启ADC转换
void bsp_led_PWM(uint8_t bright);	//通过TIM2引脚控制LED灯亮灭

#endif
