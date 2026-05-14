#include "tm4c123_fix.h"
#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "inc/hw_gpio.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "Key.h"

static uint8_t current_mode = 0;   // 0=避障  1=循迹

void Key_Init(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOF));

    // 必须手动解锁 PF0 和 PF4（TM4C123GXL 的“传统艺能”）
    HWREG(GPIO_PORTF_BASE + GPIO_O_LOCK) = GPIO_LOCK_KEY;
    HWREG(GPIO_PORTF_BASE + GPIO_O_CR)   = 0x1F;   // 允许配置 PF0~4

    GPIOPinTypeGPIOInput(GPIO_PORTF_BASE, GPIO_PIN_4);
    GPIOPadConfigSet(GPIO_PORTF_BASE, GPIO_PIN_4, GPIO_STRENGTH_2MA, GPIO_PIN_TYPE_STD_WPU);
}

uint8_t Key_GetPress(void)
{
    if (GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_4) == 0)
    {
        SysCtlDelay(200000);  // 消抖
        while(GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_4) == 0);
        SysCtlDelay(200000);
        return 1;
    }
    return 0;
}

uint8_t Key_GetMode(void)
{
    if(Key_GetPress())
        current_mode = !current_mode;
    return current_mode;
}
