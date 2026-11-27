#ifndef __FILTER_H
#define __FILTER_H

void Filter_Init(void);                                        //初始化，清空缓冲区与累加和
void Filter_Push(uint8_t ch, uint16_t sample);                 //传入数值，函数将值放入数组并求和，求平均数
uint16_t Filter_GetAvg(uint8_t ch);                            //返还所求数值的平均数,ch表示所在通道（电位器，光敏电阻）

#endif
