#include "tm4c123_fix.h"     // 必须放在最上面！比 stdbool.h、tm4c123gh6pm.h 都前面！
#include <stdint.h>
#include "inc/hw_memmap.h"
#include "driverlib/gpio.h"
#include "driverlib/sysctl.h"
#include "Irobstacle.h"
#include "tm4c123gh6pm.h"
#include <stdint.h>
#include <stdbool.h>


#define LEFT_OBST_PORT      GPIO_PORTA_BASE
#define LEFT_OBST_PIN       GPIO_PIN_5  // OUT左
#define RIGHT_OBST_PORT     GPIO_PORTA_BASE
#define RIGHT_OBST_PIN      GPIO_PIN_6  // OUT右 (假设，如果你只有一个，注释Right相关)

void Irobstacle_Init(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
    GPIOPinTypeGPIOInput(LEFT_OBST_PORT, LEFT_OBST_PIN | RIGHT_OBST_PIN);
    GPIOPadConfigSet(LEFT_OBST_PORT, LEFT_OBST_PIN | RIGHT_OBST_PIN, GPIO_STRENGTH_2MA, GPIO_PIN_TYPE_STD_WPU);  // 上拉
}

uint8_t Left_Irobstacle_Get(void)
{
    return (GPIOPinRead(LEFT_OBST_PORT, LEFT_OBST_PIN) == 0) ? 0 : 1;  // 低电平=检测到=0
}

uint8_t Right_Irobstacle_Get(void)
{
    return (GPIOPinRead(RIGHT_OBST_PORT, RIGHT_OBST_PIN) == 0) ? 0 : 1;
}
