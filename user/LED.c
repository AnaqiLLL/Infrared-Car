#include "tm4c123_fix.h"     // 必须放在最上面！比 stdbool.h、tm4c123gh6pm.h 都前面！
#include <stdint.h>
#include "inc/hw_memmap.h"
#include "driverlib/gpio.h"
#include "driverlib/sysctl.h"
#include "LED.h"
#include "tm4c123gh6pm.h"
#include <stdint.h>
#include <stdbool.h>


#define LED_PORT        GPIO_PORTF_BASE
#define LED_RED         GPIO_PIN_1
#define LED_GREEN       GPIO_PIN_3

void LED_Init(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);
    GPIOPinTypeGPIOOutput(GPIO_PORTF_BASE, GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_3);  // 红 蓝 绿 全输出
    GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_3, 0);        // 上电全灭（包括蓝灯）
    LED_SetMode(0);  // 默认避障模式，红灯
}

void LED_SetMode(uint8_t mode)
{
    // 先把所有灯都关了
    GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_3, 0);

    if(mode == 0)      // 红灯
    {
        GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1, GPIO_PIN_1); 
    }
    else if(mode == 1) // 绿灯
    {
        GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_3, GPIO_PIN_3); 
    }
    else if(mode == 2) // 蓝灯 
    {
        GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_2, GPIO_PIN_2); 
    }
}

