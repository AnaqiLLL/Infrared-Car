#include "tm4c123_fix.h" 
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>          
#include "inc/hw_memmap.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "Key.h"    
#include "LED.h"    
#include "L298N.h" 
#include "my_uart.h"  
#include "IR.h"

// === 传感器引脚 ===
#define LEFT_OBST_PIN    GPIO_PIN_5   
#define RIGHT_OBST_PIN   GPIO_PIN_4   
#define LEFT_TRACK_PIN   GPIO_PIN_1   
#define RIGHT_TRACK_PIN  GPIO_PIN_0   

// === 速度设置 ===
#define RUN_SPEED   45   
#define TURN_SPEED  40   

bool is_moving = false;
bool is_paused = false;   // 暂停状态
uint8_t current_mode = 0; // 0=避障, 1=循迹, 2=遥控

// 状态记录变量（防止串口刷屏太快看不清，仅状态改变时打印）
uint8_t last_mode = 255;
uint8_t last_obs_state = 255;
uint8_t last_track_state = 255;

int main(void)
{
    // 80MHz 时钟
    SysCtlClockSet(SYSCTL_SYSDIV_2_5 | SYSCTL_USE_PLL | SYSCTL_OSC_MAIN | SYSCTL_XTAL_16MHZ);

    // 1. 初始化各模块
    Key_Init();      
    LED_Init();      
    L298N_Init();
    Uart_Init(115200); 
	  IR_Init();

    // 开机打印欢迎信息
    printf("\r\n======================================\r\n");
    printf("TM4C123 Robot System Started!\r\n");
    printf("UART Debugging Enabled @ 115200 bps\r\n");
    printf("Waiting for SW1 to Start...\r\n");
    printf("======================================\r\n");

    // 2. 传感器初始化
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
    GPIOPinTypeGPIOInput(GPIO_PORTA_BASE, LEFT_OBST_PIN | RIGHT_OBST_PIN);
    GPIOPadConfigSet(GPIO_PORTA_BASE, LEFT_OBST_PIN | RIGHT_OBST_PIN,
                     GPIO_STRENGTH_2MA, GPIO_PIN_TYPE_STD_WPU);

    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    GPIOPinTypeGPIOInput(GPIO_PORTB_BASE, LEFT_TRACK_PIN | RIGHT_TRACK_PIN);
    GPIOPadConfigSet(GPIO_PORTB_BASE, LEFT_TRACK_PIN | RIGHT_TRACK_PIN,
                     GPIO_STRENGTH_2MA, GPIO_PIN_TYPE_STD_WPU);

    // 3. 修改默认状态：设为模式 2 (蓝灯/遥控)
    LED_SetMode(2);      // 亮蓝灯 
    current_mode = 2;    // 设为遥控模式

    // 4. 等待按键启动
    while(GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_4) != 0); 
    while(GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_4) == 0); 
    
    printf("GO! Car is Moving...\r\n"); // 打印启动信息
    SysCtlDelay(SysCtlClockGet() / 3); 

    // 锂电池强劲启动
    Car_Forward_Smooth(RUN_SPEED);
    is_moving = true;


    while(1)
    {
        // === 1. 优先读取红外遥控 ===
        uint32_t key = IR_GetKey();
        
        if(key != 0) // 收到了遥控信号
        {
            printf("IR Key: 0x%02X\n", key); // 打印键值方便调试

            switch(key)
            {
                // --- 模式切换 ---
                case IR_KEY_MODE1: // 按1 -> 避障 (红)
                    current_mode = 0;
                    LED_SetMode(0);
                    is_paused = false;
                    printf("Mode: Obstacle\n");
                    break;

                case IR_KEY_MODE2: // 按2 -> 循迹 (绿)
                    current_mode = 1;
                    LED_SetMode(1);
                    is_paused = false;
                    printf("Mode: Tracking\n");
                    break;

                case IR_KEY_MODE3: // 按3 -> 遥控 (蓝)
                    current_mode = 2;
                    LED_SetMode(2); 
                    Car_Stop();     // 切到遥控模式先停车
                    is_paused = false;
                    printf("Mode: Remote\n");
                    break;

                // --- 暂停/继续 (OK键) ---
                case IR_KEY_OK: 
                    is_paused = !is_paused; // 切换暂停状态
                    
                    if(is_paused) 
                    {
                        // 如果变成暂停状态 -> 立即停车
                        Car_Stop();
                    }
                    else 
                    {
                        // 如果是取消暂停 (恢复运行)
                        // 且当前在遥控模式(Mode 2)，立刻直行
                        if(current_mode == 2) 
                        {
                            Car_Forward(RUN_SPEED);
                        }
                    }
                    printf("Paused: %d\n", is_paused);
                    break;

                // --- 手动方向 (仅在模式2有效) ---
                case IR_KEY_UP:   
                    if(current_mode == 2 && !is_paused) Car_Forward(RUN_SPEED); 
                    break;
                case IR_KEY_DOWN: 
                    if(current_mode == 2 && !is_paused) Car_Backward(RUN_SPEED); 
                    break;
                case IR_KEY_LEFT: 
                    if(current_mode == 2 && !is_paused) Car_TurnLeft(TURN_SPEED); 
                    break;
                case IR_KEY_RIGHT:
                    if(current_mode == 2 && !is_paused) Car_TurnRight(TURN_SPEED); 
                    break;
            }
        }

        // === 2. 读取板载按键 SW1 (保留手动切换功能) ===
       
        if(GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_4) == 0) // SW1 按下
        {
            SysCtlDelay(SysCtlClockGet() / 50); // 消抖
            if(GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_4) == 0)
            {
                // 在 0 和 1 之间轮换
                if(current_mode == 0) current_mode = 1;
                else current_mode = 0;
                
                LED_SetMode(current_mode);
                is_paused = false;
                while(GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_4) == 0); // 等松手
            }
        }

        // === 3. 执行状态机 ===
        
        // 如果暂停了，就停车不执行后面逻辑
        if(is_paused) {
            Car_Stop();
            continue; 
        }

        if(current_mode == 0)
        {
            uint8_t left_obs  = (GPIOPinRead(GPIO_PORTA_BASE, LEFT_OBST_PIN)  == 0);
            uint8_t right_obs = (GPIOPinRead(GPIO_PORTA_BASE, RIGHT_OBST_PIN) == 0);
            
            // 组合状态 (用于判断状态是否改变，避免刷屏)
            uint8_t current_obs_state = (left_obs << 1) | right_obs;

            if(current_obs_state != last_obs_state) {
                printf("[OBSTACLE] L:%d R:%d -> ", left_obs, right_obs);
                if(left_obs && right_obs) printf("BACKWARD\r\n");
                else if(left_obs) printf("TURN RIGHT\r\n");
                else if(right_obs) printf("TURN LEFT\r\n");
                else printf("FORWARD\r\n");
                last_obs_state = current_obs_state;
            }

            if(left_obs || right_obs)
            {
                GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1, GPIO_PIN_1); 
                
                if(left_obs && right_obs) {
                     printf("Dead End! Reversing...\n");
										// 1. 亮灯提示
										GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1, GPIO_PIN_1); 
										// 2. 先后退 (持续约 0.5 秒)
										Car_Backward(RUN_SPEED);
										SysCtlDelay(SysCtlClockGet() / 6); 
										// 3. 再掉头 (原地左转 持续约 0.4 秒)
										Car_TurnLeft(TURN_SPEED); 
										SysCtlDelay(SysCtlClockGet() / 8);
                } else if (left_obs) {
										 Car_TurnLeft(TURN_SPEED);
                     is_moving = true;
                } else if (right_obs) {
                     Car_TurnRight(TURN_SPEED);
                     is_moving = true;
                }
            }
            else
            {
                GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1, 0); 
                
                if(!is_moving) {
                    Car_Forward_Smooth(RUN_SPEED);
                    is_moving = true;
                } else {
                    Car_Forward(RUN_SPEED); 
                }
            }
        }
        else if (current_mode == 1)
        {
            uint8_t left_on_line  = (GPIOPinRead(GPIO_PORTB_BASE, LEFT_TRACK_PIN)  == 0);
            uint8_t right_on_line = (GPIOPinRead(GPIO_PORTB_BASE, RIGHT_TRACK_PIN) == 0);
            
            uint8_t current_track_state = (left_on_line << 1) | right_on_line;

            if(current_track_state != last_track_state) {
                printf("[TRACKING] L:%d R:%d -> ", left_on_line, right_on_line);
                if(left_on_line && right_on_line) printf("FORWARD\r\n");
                else if(left_on_line && !right_on_line) printf("CORRECT LEFT\r\n");
                else if(!left_on_line && right_on_line) printf("CORRECT RIGHT\r\n");
                else printf("STOP/SEARCH\r\n");
                last_track_state = current_track_state;
            }

            if(left_on_line && right_on_line)
            {
                if(!is_moving) {
                    Car_Forward_Smooth(RUN_SPEED);
                    is_moving = true;
                } else {
                    Car_Forward(RUN_SPEED);
                }
            }
            else if(left_on_line && !right_on_line)
            {
                Car_TurnLeft(TURN_SPEED);
                is_moving = true;
            }
            else if(!left_on_line && right_on_line)
            {
                Car_TurnRight(TURN_SPEED);
                is_moving = true;
            }
            else
            {
                Car_Stop();
                is_moving = false;
            }
        }
				else if(current_mode == 2)
				{
					
					
				}

        //SysCtlDelay(80000); 
    }
}