#include "stm32f10x.h"
#include "proct.h"
#include "bsp_uart.h"

#define ADC_VREF       3.3f
#define ADC_FULL_SCALE 4096.0f

static const uint8_t g_tail[4] = {0x00, 0x00, 0x80, 0x7F};

void Protocol_SendFrame(uint16_t raw1, uint16_t raw2)
{
    float frame[4];
    frame[0] = (float)raw1;
    frame[1] = (float)raw2;
    frame[2] = raw1 * ADC_VREF / ADC_FULL_SCALE;
    frame[3] = raw2 * ADC_VREF / ADC_FULL_SCALE;

    usart_sendbuf((const uint8_t *)frame, sizeof(frame));  /* 4 个 float */
    usart_sendbuf(g_tail, 4);                              /* 帧尾 */
}