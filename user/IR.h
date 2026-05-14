#ifndef __IR_H__
#define __IR_H__

#include <stdint.h>

void IR_Init(void);
uint32_t IR_GetKey(void);

// === 你的遥控器键值定义 (NEC 16进制) ===
// 方向键
#define IR_KEY_UP       0x18  // 前进
#define IR_KEY_DOWN     0x52  // 后退
#define IR_KEY_LEFT     0x08  // 左转
#define IR_KEY_RIGHT    0x5A  // 右转
#define IR_KEY_OK       0x1C  // 暂停/继续

// 模式切换键
#define IR_KEY_MODE1    0x45  // 按键1 -> 避障 (红灯)
#define IR_KEY_MODE2    0x46  // 按键2 -> 循迹 (绿灯)
#define IR_KEY_MODE3    0x47  // 按键3 -> 遥控 (蓝灯)

#endif