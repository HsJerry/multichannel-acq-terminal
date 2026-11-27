#ifndef __BSP_UART_H
#define __BSP_UART_H

#define UART_CMD_MAX  16    /* 命令行缓冲区大小（含结束符） */

void bsp_usart_Init(void);	/* 串口初始化：PA9 TX 复用推挽 + PA10 RX 上拉，RXNE 中断 */
void usart_sendbyte(uint8_t byte);	/* 发送一个字节（阻塞等 TXE） */
void usart_sendbuf(const uint8_t *data, uint8_t len);	/* 发送一个数组（逐字节等 TXE） */
void UART_RxHandler(void);	/* 仅由 USART1 中断调用：按行收集命令，行结束置标志 */
uint8_t UART_CmdReady(void);	/* 获取接收完成的标志位 */
void UART_GetCmd(char *out);	/* 将主机发送的数据拷贝下来（读后即焚） */

#endif
