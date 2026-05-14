#include "L298N.h"
#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "inc/hw_gpio.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "driverlib/pwm.h"
#include "driverlib/pin_map.h"

// PWM 频率 20kHz
#define PWM_FREQUENCY 20000

/* * 锂电池专用配置
 * 左轮: IN1(PA6), IN2(PA2)
 * 右轮: IN3(PA3), IN4(PA7)
 * PWM:  ENA(PB6), ENB(PB7)
 */

void L298N_Init(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_PWM0);

    // 解锁 PA7
    HWREG(GPIO_PORTA_BASE + GPIO_O_LOCK) = GPIO_LOCK_KEY;
    HWREG(GPIO_PORTA_BASE + GPIO_O_CR) |= 0x80;
    HWREG(GPIO_PORTA_BASE + GPIO_O_LOCK) = 0;

    // 配置方向引脚
    GPIOPinTypeGPIOOutput(GPIO_PORTA_BASE, GPIO_PIN_2 | GPIO_PIN_3 | GPIO_PIN_6 | GPIO_PIN_7);
    GPIOPinWrite(GPIO_PORTA_BASE, GPIO_PIN_2 | GPIO_PIN_3 | GPIO_PIN_6 | GPIO_PIN_7, 0);

    // 配置 PWM 引脚
    GPIOPinConfigure(GPIO_PB6_M0PWM0);
    GPIOPinConfigure(GPIO_PB7_M0PWM1);
    GPIOPinTypePWM(GPIO_PORTB_BASE, GPIO_PIN_6 | GPIO_PIN_7);

    // 配置 PWM 生成器
    PWMGenConfigure(PWM0_BASE, PWM_GEN_0, PWM_GEN_MODE_DOWN | PWM_GEN_MODE_NO_SYNC);
    uint32_t ui32Period = SysCtlClockGet() / PWM_FREQUENCY;
    PWMGenPeriodSet(PWM0_BASE, PWM_GEN_0, ui32Period);

    PWMPulseWidthSet(PWM0_BASE, PWM_OUT_0, 1);
    PWMPulseWidthSet(PWM0_BASE, PWM_OUT_1, 1);

    PWMGenEnable(PWM0_BASE, PWM_GEN_0);
    PWMOutputState(PWM0_BASE, PWM_OUT_0_BIT | PWM_OUT_1_BIT, true);
}

static void Set_Speed(uint8_t left_speed, uint8_t right_speed)
{
    if(left_speed > 99) left_speed = 99;
    if(right_speed > 99) right_speed = 99;
    // 锂电池动力强，给个 1% 也能有反应，不需要死区限制了
    if(left_speed < 1) left_speed = 1; 

    uint32_t period = PWMGenPeriodGet(PWM0_BASE, PWM_GEN_0);
    PWMPulseWidthSet(PWM0_BASE, PWM_OUT_0, (period * left_speed) / 100); 
    PWMPulseWidthSet(PWM0_BASE, PWM_OUT_1, (period * right_speed) / 100); 
}


void Car_Forward_Smooth(uint8_t target_speed)
{
    if(target_speed > 99) target_speed = 99;
    
    // 从 30% 动力起步 
    if(target_speed < 30) target_speed = 30;

    // 快速爬升：每次加 10%
    for(int s = 30; s <= target_speed; s += 10) 
    {
        GPIOPinWrite(GPIO_PORTA_BASE, GPIO_PIN_6, GPIO_PIN_6); 
        GPIOPinWrite(GPIO_PORTA_BASE, GPIO_PIN_2, 0);          
        
        GPIOPinWrite(GPIO_PORTA_BASE, GPIO_PIN_3, GPIO_PIN_3); 
        GPIOPinWrite(GPIO_PORTA_BASE, GPIO_PIN_7, 0);          
        
        Set_Speed(s, s);
        
        // 15ms延时
        SysCtlDelay(SysCtlClockGet() / 200); 
    }
}

// 普通前进
void Car_Forward(uint8_t speed)
{
    GPIOPinWrite(GPIO_PORTA_BASE, GPIO_PIN_6, GPIO_PIN_6);
    GPIOPinWrite(GPIO_PORTA_BASE, GPIO_PIN_2, 0);
    GPIOPinWrite(GPIO_PORTA_BASE, GPIO_PIN_3, GPIO_PIN_3);
    GPIOPinWrite(GPIO_PORTA_BASE, GPIO_PIN_7, 0);
    Set_Speed(speed, speed);
}

// 后退
void Car_Backward(uint8_t speed)
{
    GPIOPinWrite(GPIO_PORTA_BASE, GPIO_PIN_6, 0);
    GPIOPinWrite(GPIO_PORTA_BASE, GPIO_PIN_2, GPIO_PIN_2);
    GPIOPinWrite(GPIO_PORTA_BASE, GPIO_PIN_3, 0);
    GPIOPinWrite(GPIO_PORTA_BASE, GPIO_PIN_7, GPIO_PIN_7);
    Set_Speed(speed, speed);
}

// 左转
void Car_TurnLeft(uint8_t speed)
{
    GPIOPinWrite(GPIO_PORTA_BASE, GPIO_PIN_6, 0);
    GPIOPinWrite(GPIO_PORTA_BASE, GPIO_PIN_2, 0);
    GPIOPinWrite(GPIO_PORTA_BASE, GPIO_PIN_3, GPIO_PIN_3);
    GPIOPinWrite(GPIO_PORTA_BASE, GPIO_PIN_7, 0);
    Set_Speed(0, speed);
}

// 右转
void Car_TurnRight(uint8_t speed)
{
    GPIOPinWrite(GPIO_PORTA_BASE, GPIO_PIN_6, GPIO_PIN_6);
    GPIOPinWrite(GPIO_PORTA_BASE, GPIO_PIN_2, 0);
    GPIOPinWrite(GPIO_PORTA_BASE, GPIO_PIN_3, 0);
    GPIOPinWrite(GPIO_PORTA_BASE, GPIO_PIN_7, 0);
    Set_Speed(speed, 0);
}

// 停止
void Car_Stop(void)
{
    GPIOPinWrite(GPIO_PORTA_BASE, GPIO_PIN_2 | GPIO_PIN_3 | GPIO_PIN_6 | GPIO_PIN_7, 0);
    Set_Speed(1, 1);
}