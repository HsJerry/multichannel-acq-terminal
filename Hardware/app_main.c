#include "stm32f10x.h"                  // Device header
#include "app_main.h"
#include "bsp_adc.h"
#include "bsp_timer.h"
#include "bsp_key_led.h"
#include "bsp_uart.h"
#include "filter.h"
#include "proct.h"
#include <string.h>

#define FRAME_PERIOD_TICKS  10      /* 10ms x 10 = 100ms 上传一帧 */
#define IDLE_BLINK_TICKS    50      /* 慢闪: 500ms 翻转一次 */
#define CONT_BLINK_TICKS    10      /* 快闪: 100ms 翻转一次 */
#define BREATH_STEP         1       /* 呼吸灯每 10ms 一档 */

/* 掉电保存: STM32F103C8 共 64K Flash, 页大小 1K, 使用最后一页 */
#define FLASH_SAVE_PAGE     0x0800FC00
#define FLASH_SAVE_MAGIC    0xA55A

static AppMode  g_mode = MODE_IDLE;
static uint16_t snap_raw1 = 0, snap_raw2 = 0;   /* TRIGGER 单次采样快照 */

// 掉电保存 (内部 Flash)
static void SaveModeToFlash(AppMode m)
{
    FLASH_Unlock();
    FLASH_ErasePage(FLASH_SAVE_PAGE);
    FLASH_ProgramHalfWord(FLASH_SAVE_PAGE, FLASH_SAVE_MAGIC);
    FLASH_ProgramHalfWord(FLASH_SAVE_PAGE + 2, (uint16_t)m);
    FLASH_Lock();
}

static AppMode LoadModeFromFlash(void)
{
    uint16_t magic = *(volatile uint16_t *)FLASH_SAVE_PAGE;
    uint16_t mode  = *(volatile uint16_t *)(FLASH_SAVE_PAGE + 2);

    if (magic == FLASH_SAVE_MAGIC && mode <= MODE_TRIGGER)
    {
        return (AppMode)mode;
    }
    return MODE_IDLE;
}

//模式切换
static void Trigger_Capture(void)
{
    snap_raw1 = Filter_GetAvg(ADC_CH_POT);
    snap_raw2 = Filter_GetAvg(ADC_CH_LIGHT);
}

static void App_SetMode(AppMode m)
{
	if (m == g_mode)
    {
        return;
    }
    g_mode = m;
    if (m == MODE_TRIGGER)
    {
        Trigger_Capture();
    }
    SaveModeToFlash(m);
}

void App_Init(void)
{
    bsp_usart_Init();
    bsp_adc_Init();
    bsp_timer_Init();
    bsp_key_led_Init();
    Filter_Init();

    g_mode = LoadModeFromFlash();
    if (g_mode == MODE_TRIGGER)
    {
        Trigger_Capture();
    }
    
}
static void App_OnTick(void)
{
    static uint16_t idle_cnt = 0, cont_cnt = 0;
    static uint8_t  led_on = 0;
    static uint8_t  breath = 0;
    static int8_t   breath_dir = 1;

    /* 按键事件 */
    Key_Tick();
    if (Key_GetNum())
    {
        if (g_mode == MODE_TRIGGER)
        {
            /* TRIGGER 模式下再按一次 = 上传快照帧 */
            Protocol_SendFrame(snap_raw1, snap_raw2);
        }
        App_SetMode((AppMode)((g_mode + 1) % 3));   /* 循环切换模式 */
    }

    /* 串口命令 START / STOP */
    if (UART_CmdReady())
    {
        char cmd[16];
        UART_GetCmd(cmd);
        if (strcmp(cmd, "START") == 0)
        {
            App_SetMode(MODE_CONTINUOUS);
        }
        else if (strcmp(cmd, "STOP") == 0)
        {
            App_SetMode(MODE_IDLE);
        }
    }

    /* 各模式的 LED 指示与数据上传, 全部由节拍驱动, 无阻塞 */
    switch (g_mode)
    {
    case MODE_IDLE:                             /* 慢闪 */
        if (++idle_cnt >= IDLE_BLINK_TICKS)
        {
            idle_cnt = 0;
            led_on = !led_on;
            bsp_led_PWM(led_on ? 100 : 0);
        }
        break;

    case MODE_CONTINUOUS:                       /* 快闪 + 100ms 一帧 */
        if (++cont_cnt >= FRAME_PERIOD_TICKS)
        {
            cont_cnt = 0;
            led_on = !led_on;
            bsp_led_PWM(led_on ? 100 : 0);
            Protocol_SendFrame(Filter_GetAvg(ADC_CH_POT),
                               Filter_GetAvg(ADC_CH_LIGHT));
        }
        break;

    case MODE_TRIGGER:                        
        breath += breath_dir;
        if (breath >= 100)  { breath = 100; breath_dir = -1; }
        if (breath == 0 && breath_dir < 0) { breath = 0; breath_dir = 1; }
        bsp_led_PWM(breath);
        break;

    default:
        App_SetMode(MODE_IDLE);
        break;
    }
}

void App_Process(void)
{
    if (ADC_DataReady())
    {
        Filter_Push(ADC_CH_POT,   ADC_GetRaw(ADC_CH_POT));
        Filter_Push(ADC_CH_LIGHT, ADC_GetRaw(ADC_CH_LIGHT));
        ADC_ClearReady();
    }

    if (g_tick_10ms)
    {
        g_tick_10ms = 0;
        App_OnTick();
    }
}

AppMode App_GetMode(void)
{
    return g_mode;
}

