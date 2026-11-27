#ifndef __PROCT_H
#define __PROCT_H

#include "stm32f10x.h"

/*
 * JustFloat 协议 (VOFA+): N 个小端 float + 4 字节帧尾 00 00 80 7F
 * 本工程每帧固定 4 个通道:
 *   ch1 = 电位器原始值  ch2 = 光敏原始值
 *   ch3 = 电位器电压    ch4 = 光敏电压
 */
void Protocol_SendFrame(uint16_t raw1, uint16_t raw2);

#endif