#ifndef __BSP_KEY_LED_H
#define __BSP_KEY_LED_H

void bsp_key_led_Init(void);	/* 按键初始化：PA6 上拉输入 */
void Key_Tick(void);	/* 10ms 调用一次，连续 20ms 确认才认账（计数器消抖） */
uint8_t Key_GetNum(void);	/* 返还按键事件标志位（读后即焚） */

#endif
