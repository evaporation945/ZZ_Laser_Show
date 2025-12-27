#ifndef __DRAW_H__   // 检查是否已定义过该宏
#define __DRAW_H__ 
#include "main.h"
#include "ILDA.h"

void TaskWatch_Dog(void *pvParameters){
while (1)
  {    // 每隔一段时间喂狗
    Serial.print("TaskWatch_Dog...\n") ;
    vTaskDelay(pdMS_TO_TICKS(5000)); // 每5秒唤醒一次
  }
}

void vTaskData_Rendering(void *pvParameters){

  while (1)
    {    //数据缓存
      Serial.print("TaskData_Rendering...\n") ;
      vTaskDelay(pdMS_TO_TICKS(5000)); // 每5秒唤醒一次
    }
  //ILDA文件缓存

  while(1)
    {
      //缓存文件
      
      //判断
    }


}


void vTaskLED_SPI_Communication(void *pvParameters){
  while (1)
    {    // LED SPI通信

      Serial.print("TaskLED_SPI_Communication...\n") ;
      vTaskDelay(pdMS_TO_TICKS(5000)); // 每5秒唤醒一次
    }

}
#endif  // 若未定义，则定义该宏