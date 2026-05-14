#ifndef __LED_H
#define __LED_H

#include <stdint.h>        // 关键！不然 uint8_t 未定义

void LED_Init(void);
void LED_SetMode(uint8_t mode);  // 0=避障(红), 1=循迹(绿)

#endif
