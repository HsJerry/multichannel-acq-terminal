#include "stm32f10x.h"                  // Device header
#define UART_CMD_MAX 16
static uint8_t buf[16];
static volatile uint8_t cmd_len = 0;
static volatile uint8_t cmd_ready = 0;
void bsp_usart_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1 | RCC_APB2Periph_GPIOA, ENABLE);

    GPIO_InitTypeDef gpio;
    gpio.GPIO_Mode  = GPIO_Mode_AF_PP;
    gpio.GPIO_Pin   = GPIO_Pin_9;
    gpio.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &gpio);

    gpio.GPIO_Mode = GPIO_Mode_IPU;
    gpio.GPIO_Pin  = GPIO_Pin_10;
    GPIO_Init(GPIOA, &gpio);
	
	USART_InitTypeDef USART_InitStructure;
	USART_InitStructure.USART_BaudRate = 115200;
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
	USART_InitStructure.USART_Parity = USART_Parity_No;
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	USART_Init(USART1,&USART_InitStructure);
	
	
    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);

    NVIC_InitTypeDef nvic;
    nvic.NVIC_IRQChannel                   = USART1_IRQn;
    nvic.NVIC_IRQChannelCmd                = ENABLE;
    nvic.NVIC_IRQChannelPreemptionPriority = 2;
    nvic.NVIC_IRQChannelSubPriority        = 2;
    NVIC_Init(&nvic);

    USART_Cmd(USART1, ENABLE);
}
//发送一个字节
void usart_sendbyte(uint8_t byte)
{
	while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
	USART_SendData(USART1,byte);
}
//发送一个数组（每发一个字节前都要等 TXE，否则后面的字节会覆盖前面的）
void usart_sendbuf(const uint8_t *data, uint8_t len)
{	uint8_t i;
	for(i=0; i<len; i++)
	{
		while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
		USART_SendData(USART1,data[i]);
	}
}

//将主机发送的字符读取放入buf中，并置读取完成的标志位（仅由 USART1 中断调用）
void UART_RxHandler(void)
{
	if (USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
	{	
		char c = (char)USART_ReceiveData(USART1);
		if (cmd_ready)          /* 上一条命令还没被主循环取走，丢弃新字符保护缓冲区 */
		{
			return;
		}
		if(c == '\n' || c == '\r')
		{	
			if(cmd_len > 0)
			{
			buf[cmd_len] = '\0' ;
			cmd_ready = 1;
			}
		}
		else if(cmd_len < UART_CMD_MAX - 1)
		{
			buf[cmd_len++] = c;
		}
	}
}
//返还读取完成的标志位
uint8_t UART_CmdReady(void)
{
	return cmd_ready;
}
//将主机发送的内容拷贝下来，方便后续主函数的比较（读后即焚）
void UART_GetCmd(char *out)
{
	uint8_t i;
	for(i=0; i<UART_CMD_MAX; i++)
	{
		out[i] = buf[i];
	}
	cmd_len = 0;
	cmd_ready = 0;
}
