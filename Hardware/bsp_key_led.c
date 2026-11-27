#include "stm32f10x.h"                  // Device header
static volatile uint8_t Flag;
void bsp_key_led_Init(void)
{
	 RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    GPIO_InitTypeDef gpio;
    gpio.GPIO_Mode  = GPIO_Mode_IPU;
    gpio.GPIO_Pin   = GPIO_Pin_6;
    gpio.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &gpio);
}

//10ms进一次中断，20ms检查一次按键，按键按下置标志位为1
void Key_Tick(void)
{
	static uint8_t state = 1;
	uint8_t raw = (GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_6) == Bit_RESET) ? 0 : 1;
	static uint8_t cont = 0;
	if(raw != state)
	{
		if(++cont >=2)	//消抖，连续20ms确认电平没变
		{
			cont = 0;
			state = raw;	//由1->0变化识别到按键按下，由0->1变化state重新变成1等待按键按下电平翻转为0
		if(state == 0)
		{
			Flag = 1;
		}
		}
	}
	else
	{
		cont = 0;
	}
}

uint8_t Key_GetNum(void)
{	
	uint8_t temp;
	temp = Flag;
	Flag = 0;
	return temp;
}


