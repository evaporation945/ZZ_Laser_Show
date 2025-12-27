#include "Init.h"
// 初始化操作
// SPI, TF卡, LED
static const char* TAG = "Init";

void Main_init() 
{
  Serial.begin(communication_rate);
  ESP_LOGI(TAG, "System Init...");   
  SPI_Init();
  TFcard_Init();
  LED_Init();
  I2C_Touch_Init();
  LED_BL_Init();
}

void SPI_Init(){

  ESP_LOGI(TAG, "System Init...SPI"); 
  
  void SPI_LED_Init() ;
  void SPI_Laser_Init() ;

  ESP_LOGI(TAG, "System Init...SPI END"); 

};

void SPI_LED_Init() {
  SPIClass LED_SPI(FSPI);
  LED_SPI.begin(PIN_LED_CLK, PIN_LED_MISO, PIN_LED_MOSI, PIN_LED_CS);
  ESP_LOGD("Init", "LOG INIT");
}

void SPI_Laser_Init() {
  SPIClass Laser_SPI(HSPI);
  Laser_SPI.begin(PIN_LASER_CLK, PIN_LASER_MISO, PIN_LASER_MOSI, PIN_LASER_CS);

}


void TFcard_Init(){
  Serial.print("System Init...TFCard\n");
    Serial.println("初始化SD卡...");
    SD_MMC.setPins(pin_clk, pin_cmd, pin_d0, pin_d1, pin_d2, pin_d3);//设置SD卡引脚
    // 使用1位模式初始化SD卡
    if(!SD_MMC.begin("/sdcard", true)) {
        Serial.println("SD卡挂载失败！");
        return;
    }    
    Serial.println("SD卡初始化成功");
    
    // 获取卡信息
    uint8_t cardType = SD_MMC.cardType();
    if(cardType == CARD_NONE) {
        Serial.println("未检测到SD卡");
        return;
    }
    
    Serial.print("SD卡类型: ");
    if(cardType == CARD_MMC) {
        Serial.println("MMC");
    } else if(cardType == CARD_SD) {
        Serial.println("SDSC");
    } else if(cardType == CARD_SDHC) {
        Serial.println("SDHC");
    } else {
        Serial.println("未知");
    }
    
    // 获取容量信息
    uint64_t cardSize = SD_MMC.cardSize() / (1024 * 1024);
    uint64_t totalBytes = SD_MMC.totalBytes() / (1024 * 1024);
    uint64_t usedBytes = SD_MMC.usedBytes() / (1024 * 1024);
    
    Serial.printf("SD卡大小: %lluMB\n", cardSize);
    Serial.printf("已用空间: %lluMB\n", usedBytes);
    Serial.printf("可用空间: %lluMB\n", totalBytes - usedBytes);  
};

void I2C_Touch_Init(){

  ESP_LOGI(TAG, "System Init...I2C Touch");

};
  
void LED_Init(){


  ESP_LOGI(TAG, "System Init...LED"); 
    

};

void LED_BL_Init(){

  pinMode(PIN_NUM_LASER_R, OUTPUT);
  pinMode(PIN_NUM_LASER_G, OUTPUT);
  pinMode(PIN_NUM_LASER_B, OUTPUT);

  ESP_LOGI(TAG, "LASER TEST START...LED");   
  digitalWrite(PIN_NUM_LASER_R, LOW); // 打开红色激光
  delay(1000);
  digitalWrite(PIN_NUM_LASER_G, LOW); // 打开绿色激光
  delay(1000);
  digitalWrite(PIN_NUM_LASER_B, LOW); // 打开蓝色激光
  delay(1000);
  digitalWrite(PIN_NUM_LASER_R, HIGH); // 关闭红色激光
  digitalWrite(PIN_NUM_LASER_G, HIGH); // 关闭绿色激光
  digitalWrite(PIN_NUM_LASER_B, HIGH); // 关闭蓝色激光
  ESP_LOGI(TAG, "LASER TEST END...LED");  


};