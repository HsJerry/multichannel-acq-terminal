#include "stm32f10x.h"                  // Device header

static uint16_t buf[2][16];	//2个通道，二维数组分别存2个通道的数值
static uint16_t sum[2];		//求和，2个通道的各自的数值总和
static uint16_t tail[2];	//2个通道所在的位置的下一个
static uint16_t filled[2];	//2个通道数值的个数

void Filter_Init(void)
{
	 uint8_t i;
    for (i = 0; i < 2; i++)
    {
        sum[i]    = 0;
        tail[i]    = 0;
        filled[i] = 0;
    }
}
//环形缓冲区，数据满了后会将旧数据替换，一直读取数值，同时记录了数值的总和与数值的个数
void Filter_Push(uint8_t ch, uint16_t sample)
{
	if (ch >= 2)          /* 合法通道只有 0(电位器) 和 1(光敏)，写 >2 会漏判 ch==2 导致越界 */
	{
		return;
	}
	if(filled[ch] == 16)
	{
		sum[ch] -= buf[ch][tail[ch]];
	}
	else
	{
		filled[ch]++;
	}
	buf[ch][tail[ch]] = sample;
	sum[ch] += buf[ch][tail[ch]];
	tail[ch] = (tail[ch] + 1) % 16;
}
//返还记录的数值的平均值，防止数值收到噪声等的干扰
uint16_t Filter_GetAvg(uint8_t ch)
{
	if (filled[ch] == 0)  /* 缓冲区为空时除数为 0，直接返回 0 */
	{
		return 0;
	}
	return (uint16_t)(sum[ch]/filled[ch]);
}
