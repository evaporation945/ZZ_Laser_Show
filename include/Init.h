#ifndef __Init_H__   // 检查是否已定义过该宏
#define __Init_H__ 

#include "main.h"
#include <esp_task_wdt.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <Arduino.h>
#include "FS.h"
#include "SD_MMC.h"
#include <SPI.h>
#include <SD.h>


#define communication_rate 115200 //串口通信波特率

// drawNow模式下，振镜频率随着画的点数增多而增加，不会在点数较少时由于频率过高导致电流过大
#define kppsTime_media 50 // 50 微秒
#define kppsTime_draw_basic 50 // 50 微秒

//extern volatile unsigned long timeOld;
//extern volatile unsigned long timeCur;

//SD卡引脚定义
#define pin_clk 10  //SD卡时钟  CLK
#define pin_cmd 11  //SD卡命令  CMD DI MOSI
#define pin_d0 9    //SD卡数据0  D0 MISO
#define pin_d1 -1   //SD卡数据1  D1 未连接
#define pin_d2 -1   //SD卡数据2  D2 未连接
#define pin_d3 12   //SD卡数据3  CS



#define Laser_PORT HSPI  //HSPI
#define LED_PORT VSPI    //VSPI
#define SPI_FREQUENCY 80000000
#define SPI_MODE SPI_MODE0


//Laser_SPI引脚定义HSPI
#define PIN_LASER_MISO 13   //Laser控制，数据输出
#define PIN_LASER_MOSI 11   //Laser控制，数据输入    
#define PIN_LASER_CLK 14    //Laser控制，时钟
#define PIN_LASER_CS 27     //Laser控制，片选


//LED_SPI引脚定义VSPI
#define PIN_LED_MISO 13  //液晶屏控制，数据输出
#define PIN_LED_MOSI 11  //液晶屏控制，数据输入
#define PIN_LED_CLK 12  //液晶屏控制，时钟
#define PIN_LED_CS 4   //液晶屏控制，片选
#define PIN_LED_RST 5  //液晶屏控制，低电平复位
#define PIN_LED_RS 6  //数据/命令选择
#define PIN_LED_BL 10  //背光

//LED_I2C 触摸屏引脚定义
#define PIN_TOUCH_SDA 14  //触摸屏I2C数据
#define PIN_TOUCH_SCL 18  //触摸屏I2C时钟
#define PIN_TOUCH_INT -1  //触摸屏中断
#define PIN_TOUCH_RST 8   //触摸屏复位

//RGB激光引脚定义
#define PIN_NUM_LASER_R 4  // 红色激光控制引脚
#define PIN_NUM_LASER_G 22 // 绿色激光控制引脚
#define PIN_NUM_LASER_B 13 // 蓝色激光控制引脚

//屏幕参数
static const uint16_t screenWidth  = 320; //屏幕宽度
static const uint16_t screenHeight = 240; //屏幕高度

void Main_init() ; 
void SPI_Init() ;
void SPI_LED_Init() ;
void SPI_Laser_Init() ;
void TFcard_Init() ;    
void LED_Init() ;
void I2C_Touch_Init() ;
void LED_BL_Init() ;









#endif  // 若未定义，则定义该宏