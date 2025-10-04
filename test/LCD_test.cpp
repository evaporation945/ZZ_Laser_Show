// #include <Arduino.h>
// #include <Adafruit_NeoPixel.h>

// #define PIN_NEO_PIXEL  48  // The ESP32 pin connected to NeoPixel DI (change if your board doesn't expose GPIO48)
// #define NUM_PIXELS     1  // The number of LEDs (pixels) on NeoPixel

// Adafruit_NeoPixel NeoPixel(NUM_PIXELS, PIN_NEO_PIXEL, NEO_GRB + NEO_KHZ800);

// // put function declarations here:
// // use the board's built-in LED pin (safer than hardcoding a number)
// #ifndef LED_BUILTIN
// #define LED_BUILTIN 35
// // 35 小蓝色灯

// #endif
// const uint8_t stateLED = LED_BUILTIN;
// // track LED state in software instead of reading the pin every time
// bool ledState = false;

// void setup() {
//   // Use a common baud for ESP32 serial output
//   Serial.begin(115200);
//   // initialize serial and leave i declared at file scope
//   pinMode(stateLED, OUTPUT);

//   NeoPixel.begin(); // INITIALIZE NeoPixel strip object (REQUIRED)
//   NeoPixel.setBrightness(20); // 0-255
//   NeoPixel.clear(); // ensure LEDs are off until we set them

  

// }

// void loop() {
//   // put your main code here, to run repeatedly:
  

//   static int i = 0; // persist between loop() calls
//   static bool pixelOn = false;
//   i++;
//   Serial.print("Hello, World!");
//   Serial.print(" ");
//   Serial.println(i);
//   // toggle software state and write explicit HIGH/LOW
//   ledState = !ledState;
//   digitalWrite(stateLED, ledState ? HIGH : LOW);
//   // toggle the NeoPixel on/off every loop (loop delay = 1000ms)
//   pixelOn = !pixelOn;
//   if (pixelOn) {
//     NeoPixel.setPixelColor(0, NeoPixel.Color(255, 0, 0));
//   } else {
//     NeoPixel.setPixelColor(0, NeoPixel.Color(0, 0, 0));
//   }
//   NeoPixel.show(); // Update strip to match
//   delay(1000);
//   NeoPixel.clear(); // Turn off pixel


// }


#define LCD_CS  4  
#define LCD_RST 5
#define LCD_DC  35
#define LCD_BL  10
//below is SPI pin, The hardware SPI can be mapped to any pins
#define SPI_MISO 13
#define SPI_MOSI 11
#define SPI_SCLK 12