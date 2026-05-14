#include <stdint.h>
#include <stdbool.h>

#include "IR.h"
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"

void IR_Init(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    GPIOPinTypeGPIOInput(GPIO_PORTB_BASE, GPIO_PIN_4);
    GPIOPadConfigSet(GPIO_PORTB_BASE, GPIO_PIN_4, GPIO_STRENGTH_2MA, GPIO_PIN_TYPE_STD_WPU);
}

// 辅助：读取高电平持续时间
uint32_t get_high_pulse(void)
{
    uint32_t t = 0;
    while(GPIOPinRead(GPIO_PORTB_BASE, GPIO_PIN_4) != 0) 
    {
        t++;
        SysCtlDelay(260); 
        if(t > 20000) return 0; 
    }
    return t;
}

// 辅助：读取低电平持续时间
uint32_t get_low_pulse(void)
{
    uint32_t t = 0;
    while(GPIOPinRead(GPIO_PORTB_BASE, GPIO_PIN_4) == 0) 
    {
        t++;
        SysCtlDelay(260); 
        if(t > 20000) return 0; 
    }
    return t;
}

// 主解码函数 (根据你的实测数据 285/140 修正)
uint32_t IR_GetKey(void)
{
    int wait_loops = 500; 
    while(GPIOPinRead(GPIO_PORTB_BASE, GPIO_PIN_4) != 0)
    {
        wait_loops--;
        if(wait_loops <= 0) return 0; // 真的没信号才离开
    }

    // 1. 确认 9ms 低电平 (实测约 285)
    uint32_t t_low = get_low_pulse();
    // 范围放宽到 200 ~ 360
    if(t_low < 200 || t_low > 360) return 0; 

    // 2. 确认 4.5ms 高电平 (实测约 140)
    uint32_t t_high = get_high_pulse();
    // 范围放宽到 100 ~ 180 (如果是连发码70，这里会被过滤掉，正好)
    if(t_high < 100 || t_high > 180) return 0; 

    // 3. 接收 32 位数据
    uint32_t data = 0;
    for(int i = 0; i < 32; i++)
    {
        get_low_pulse(); // 560us 低电平
        uint32_t pulse = get_high_pulse(); // 测量高电平
        
        data >>= 1; 
        // 阈值设为 35 (实测: 0是17, 1是52)
        if(pulse > 35) 
        {
            data |= 0x80000000;
        }
    }

    uint8_t cmd = (data >> 16) & 0xFF;
    SysCtlDelay(SysCtlClockGet() / 100); // 防止连按太快
    
    return cmd;
}