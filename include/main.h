#ifndef __Main_H__   // 检查是否已定义过该宏
#define __Main_H__ 
#include <string>
#include <cstring>

#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

//初始化操作
void SPI_Init() ;
void TFcard_Init() ;
void LED_Init() ;

void Main_init() ;


void Data_Rendering() ;
void SPI_Communication() ;


//任务函数声明
void TaskWatch_Dog(void *pvParameters) ;
void vTaskData_Rendering(void *pvParameters);
void vTaskLED_SPI_Communication(void *pvParameters);
//主任务 1.IDLA数据存写 2.SPI通信

extern int old_time;
extern int cur_time;

extern bool DrawNow_Flag; // 0: media模式 1: DrawNow模式



#endif  // 若未定义，则定义该宏