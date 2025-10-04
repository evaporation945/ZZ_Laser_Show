#ifndef __DRAW_H__   // 检查是否已定义过该宏
#define __DRAW_H__ 
#include "main.h"


void TaskWatch_Dog(void *pvParameters){
while (1)
  {    // 每隔一段时间喂狗
    Serial.print("TaskWatch_Dog...\n") ;
    vTaskDelay(pdMS_TO_TICKS(5000)); // 每5秒唤醒一次
  }
}

void vTaskData_Rendering(void *pvParameters){

while (1)
  {    // 每隔一段时间喂狗
    Serial.print("vTaskData_Rendering...\n") ;
    vTaskDelay(pdMS_TO_TICKS(5000)); // 每5秒唤醒一次
  }
}


void vTaskSPI_Communication(void *pvParameters){


while (1)
  {    // 每隔一段时间喂狗
    Serial.print("vTaskSPI_Communication...\n") ;
    vTaskDelay(pdMS_TO_TICKS(5000)); // 每5秒唤醒一次
  }
}




#endif  // 若未定义，则定义该宏