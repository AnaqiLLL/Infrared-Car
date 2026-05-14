#include "tm4c123_fix.h"     // 必须放在最上面！比 stdbool.h、tm4c123gh6pm.h 都前面！
#include <stdint.h>
#include "inc/hw_memmap.h"
#include "driverlib/gpio.h"
#include "driverlib/sysctl.h"
#include "Irtracking.h"
#include "tm4c123gh6pm.h"
#include <stdint.h>
#include <stdbool.h>



#define LEFT_TRACK_PORT     GPIO_PORTE_BASE
#define LEFT_TRACK_PIN      GPIO_PIN_1
#define RIGHT_TRACK_PORT    GPIO_PORTE_BASE
#define RIGHT_TRACK_PIN     GPIO_PIN_2

void Irtracking_Init(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOE);
    GPIOPinTypeGPIOInput(LEFT_TRACK_PORT, LEFT_TRACK_PIN | RIGHT_TRACK_PIN);
    GPIOPadConfigSet(LEFT_TRACK_PORT, LEFT_TRACK_PIN | RIGHT_TRACK_PIN, GPIO_STRENGTH_2MA, GPIO_PIN_TYPE_STD_WPU);  // 上拉
}

uint8_t Left_Irtracking_Get(void)
{
    return (GPIOPinRead(LEFT_TRACK_PORT, LEFT_TRACK_PIN) == 0) ? 0 : 1;  // 低电平=检测到=0
}

uint8_t Right_Irtracking_Get(void)
{
    return (GPIOPinRead(RIGHT_TRACK_PORT, RIGHT_TRACK_PIN) == 0) ? 0 : 1;
}
