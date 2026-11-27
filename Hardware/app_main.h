#ifndef __APP_MAIN_H
#define __APP_MAIN_H

typedef enum
{
    MODE_IDLE       = 0,    /* 停止采集, LED 慢闪 */
    MODE_CONTINUOUS = 1,    /* 100ms 上传一帧, LED 快闪 */
    MODE_TRIGGER    = 2     /* 单次采样, 再按一次按键上传, LED 呼吸 */
} AppMode;

void    App_Init(void);
void    App_Process(void);
AppMode App_GetMode(void);


#endif
