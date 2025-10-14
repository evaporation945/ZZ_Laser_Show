#include "main.h"
#include "ILDA.h"
#include "Init.h"


int old_time = 0;
int cur_time = 0;

bool DrawNow_Flag = 0; 


void setup() {
  // Use a common baud for ESP32 serial output

  Main_init();//初始化操作，包括SPI, TF卡, LED
  //创建任务
  xTaskCreate(vTaskData_Rendering,"Rendering",  4096, NULL, 3, NULL);
  xTaskCreate(vTaskLED_SPI_Communication,"Communication", 2048, NULL, 2, NULL);
  xTaskCreate(TaskWatch_Dog,"WatchDog", 2048, NULL, 1, NULL);
  // ILDAFile ildaFile;
  // fs::FS fs = SD;
  // bool success = ildaFile.read_head(fs, "./0hny.ild");
    
  //   if(!success) {
  //       ESP_LOGE("Main", "SD卡文件读取失败");
  //   }
    File file = SD_MMC.open("/0hny.ild");
    file.read((uint8_t *)&header_cur, sizeof(ILDA_Header_t));


}

void loop() {

  if(DrawNow_Flag){
    if (cur_time - old_time >= kppsTime_draw_basic)
    {
      old_time = millis();
      Serial.println("绘图SPI通信...");//DAC SPI通信
    } //每隔一秒打印一次
  }
  else if (cur_time - old_time >= kppsTime_draw_basic)
  {
    old_time = millis();
    Serial.println("media SPI通信...");//DAC SPI通信
  } //每隔一秒打印一次
  cur_time = millis();
    // 空循环，FreeRTOS会处理任务调度
  // 可以添加低优先级后台任务
  // vTaskDelay(pdMS_TO_TICKS(5000)); // 每5秒唤醒一次
  // Serial.println("主循环运行中...");
}
