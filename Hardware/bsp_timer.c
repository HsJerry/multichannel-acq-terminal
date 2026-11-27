#include "stm32f10x.h"                  // Device header

volatile uint8_t g_tick_10ms = 0;
//开启TIM2,TIM3时钟，TIM2 10ms进一次中断，TIM2的PWM(CH1->PA0)模式控制LED，TIM3 1KHZ置标志位开启ADC转换
void bsp_timer_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    /* PA0 复用为 TIM2_CH1 输出 (LED PWM), 其他模块不要再碰 PA0 */
    GPIO_InitTypeDef gpio;
    gpio.GPIO_Mode  = GPIO_Mode_AF_PP;
    gpio.GPIO_Pin   = GPIO_Pin_0;
    gpio.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &gpio);
	
	TIM_InternalClockConfig(TIM2);
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInitStructure.TIM_Period = 100 - 1;
	TIM_TimeBaseInitStructure.TIM_Prescaler =  7200 - 1;
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStructure);
	
	TIM_OCInitTypeDef TIM_OCInitStructure;
    TIM_OCStructInit(&TIM_OCInitStructure);
    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
    TIM_OCInitStructure.TIM_Pulse = 100; 
	TIM_OC1Init(TIM2,&TIM_OCInitStructure);
	
	 TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);
    TIM_ClearFlag(TIM2, TIM_FLAG_Update);   

    NVIC_InitTypeDef nvic;
    nvic.NVIC_IRQChannel                   = TIM2_IRQn;
    nvic.NVIC_IRQChannelCmd                = ENABLE;
    nvic.NVIC_IRQChannelPreemptionPriority = 1;
    nvic.NVIC_IRQChannelSubPriority        = 1;
    NVIC_Init(&nvic);

    TIM_Cmd(TIM2, ENABLE);
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3,ENABLE);
	TIM_InternalClockConfig(TIM3);

    TIM_TimeBaseInitTypeDef TIM3_TimeBaseInitStructure;
    TIM3_TimeBaseInitStructure.TIM_ClockDivision     = TIM_CKD_DIV1;
    TIM3_TimeBaseInitStructure.TIM_CounterMode       = TIM_CounterMode_Up;
    TIM3_TimeBaseInitStructure.TIM_Period            = 1000 - 1; 
    TIM3_TimeBaseInitStructure.TIM_Prescaler         = 72 - 1;  
    TIM3_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
    TIM_TimeBaseInit(TIM3, &TIM3_TimeBaseInitStructure);

    TIM_SelectOutputTrigger(TIM3, TIM_TRGOSource_Update);

    TIM_Cmd(TIM3, ENABLE);
}

void bsp_led_PWM(uint8_t bright)
{	
	 if (bright > 100)
    {
        bright = 100;
    }
    TIM_SetCompare1(TIM2, 100 - bright);
}
