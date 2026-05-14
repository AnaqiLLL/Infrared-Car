#ifndef __L298N_H__
#define __L298N_H__

#include <stdint.h>

void L298N_Init(void);

// 基础动作
void Car_Forward(uint8_t speed);
void Car_Backward(uint8_t speed);
void Car_TurnLeft(uint8_t speed);
void Car_TurnRight(uint8_t speed);
void Car_Stop(void);

// 【必选】平滑启动 (防止VBUS掉电)
void Car_Forward_Smooth(uint8_t target_speed);

#endif