// #include <Arduino.h>
// #include <Adafruit_GFX.h>
// #include <driver/gpio.h>
// #include <SD.h>
// #include <FS.h>
// #include <Wire.h>
// #include <Adafruit_SSD1306.h>
// #include <HardwareSerial.h>
// #include <DFRobotDFPlayerMini.h>
// 
// // screen pins
// // #define SCREEN_SCL_PIN       A5 // serial clock
// // #define SCREEN_SDA_PIN       A4 // serial data
// 
// // amp pins
// // #define AMP_BCL_PIN             A2 // bit clock pin
// // #define AMP_LRC_PIN             A1 // left and right channel frame clock pin
// // #define AMP_DIN_PIN             A0
// // 
// // // SD card reader pins
// // #define SD_CHIP_SELECT_PIN      D9  // Active LOW to select this device
// // #define SD_MOSI_PIN             D8   // Master Out, Slave In
// // #define SD_CLOCK_PIN            D7
// // #define SD_MISO_PIN             D6   // Master In, Slave Out
// 
// // DF Player pins
// #define DFPLAYER_RX_PIN        D5  // RX pin
// #define DFPLAYER_TX_PIN        D6  // TX pin
// 
// // button pins
// #define REWIND_BUTTON_PIN       D2  
// #define PLAY_PAUSE_BUTTON_PIN   D3
// #define FAST_FORWARD_BUTTON_PIN D4
// #define VOLUME_UP_BUTTON_PIN    A6
// #define VOLUME_DOWN_BUTTON_PIN  A7  
// 
// //screen dimensions
// #define SCREEN_WIDTH            128
// #define SCREEN_HEIGHT           64
// 
// 
// //Adafruit_SSD1306 screen = Adafruit_SSD1306(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
// 
// HardwareSerial hardSer = HardwareSerial(1);
// 
// DFRobotDFPlayerMini player;
// 
// int volume = 10;
// 
// //function to make sure each status stays between 0 and 21
// //int keepBetween0And21(int value) {
// //  if (value < 0) return 0;
// //  if (value > 21) return 21;
// //  return value;
// // }
// 
// // enum type assigns a name to any possible action the user can take on on the mp3 player
// enum ButtonPress { NO_BUTTON, REWIND_BUTTON, PLAY_PAUSE_BUTTON, FORWARD_BUTTON, VOLUME_UP_BUTTON, VOLUME_DOWN_BUTTON };
// const ButtonPress buttonNames[5] = { REWIND_BUTTON, PLAY_PAUSE_BUTTON, FORWARD_BUTTON, VOLUME_UP_BUTTON, VOLUME_DOWN_BUTTON };
// const int buttonPins[5] = { REWIND_BUTTON_PIN, PLAY_PAUSE_BUTTON_PIN, FAST_FORWARD_BUTTON_PIN, VOLUME_UP_BUTTON_PIN, VOLUME_DOWN_BUTTON_PIN };
// bool previousButtonStates[5] = { HIGH, HIGH, HIGH, HIGH, HIGH };
// 
// ButtonPress getPressedButton() {
//   ButtonPress pressedButton = NO_BUTTON;
//   for (int i = 0; i<5; i++) {
//     bool isPressedNow = digitalRead(buttonPins[i]);
//     if (previousButtonStates[i] == HIGH && isPressedNow == LOW) pressedButton = buttonNames[i];
//       previousButtonStates[i] = isPressedNow;
//   }
//   if (pressedButton != NO_BUTTON) delay(20);
//   return pressedButton;
// }
// 
// void setup() {
//   // put your setup code here, to run once:
//   Serial.begin(115200);
//   delay(2000);
//   Serial.println("Serial working");
// //  hardSer.begin(9600, SERIAL_8N1, DFPLAYER_RX_PIN, DFPLAYER_TX_PIN);
// //  delay(3000);
// //  
// //  Serial.println(hardSer.available());
// //
// //  if (!hardSer.begin()) {
// //    Serial.println(hardSer.read());
// //    Serial.println("DFPlayer not connected");
// //    Serial.println( player.available());
// //    Serial.println( player.readType());
// //    return;
// //  }
// //    Serial.println("It works!");
// }
// 
// void loop() {
//   // put your main code here, to run repeatedly:
//   delay(10); // this speeds up the simulation
// }