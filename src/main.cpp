#include "main.h"
#include "ILDA.h"
#include <SD.h>
void setup() {
  // Use a common baud for ESP32 serial output

  Main_init();//初始化操作，包括SPI, TF卡, LED
  //创建任务
  // xTaskCreate(vTaskData_Rendering,"Rendering",  4096, NULL, 3, NULL);
  // xTaskCreate(vTaskSPI_Communication,"Communication", 2048, NULL, 2, NULL);
  // xTaskCreate(TaskWatch_Dog,"WatchDog", 2048, NULL, 1, NULL);
  // ILDAFile ildaFile;
  // bool success = ildaFile.read_head(SD, "./0hny.ild");
    
  //   if(!success) {
  //       ESP_LOGE("Main", "SD卡文件读取失败");
  //   }


}

void loop() {

    // 空循环，FreeRTOS会处理任务调度
  // 可以添加低优先级后台任务
  // vTaskDelay(pdMS_TO_TICKS(5000)); // 每5秒唤醒一次
  // Serial.println("主循环运行中...");
}
