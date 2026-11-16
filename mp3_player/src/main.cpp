#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <SPI.h>
#include <FS.h>
#include <SD.h>
#include <Wire.h>
// #include <Adafruit_SSD1306.h>
#include <Audio.h>
#include <buffers.hpp>
#include <driver/i2s.h>

// screen pins
// #define SCREEN_SCL_PIN    22 // serial clock
// #define SCREEN_SDA_PIN    21 // serial data

// amp pins
#define AMP_BCL_PIN     33 // bit clock pin
#define AMP_LRC_PIN     32 //left and right channel frame clock pin
#define AMP_DIN_PIN     23

// SD card reader pins
#define SD_CHIP_SELECT_PIN        25  // Active LOW to select this device
#define SD_MOSI_PIN               26   // Master Out, Slave In
#define SD_CLOCK_PIN              27
#define SD_MISO_PIN               14   // Master In, Slave Out

// button pins
// #define REWIND_BUTTON_PIN       5  
// #define PLAY_PAUSE_BUTTON_PIN   18
// #define FAST_FORWARD_BUTTON_PIN 19
// #define VOLUME_UP_BUTTON_PIN    34
// #define VOLUME_DOWN_BUTTON_PIN  35  

// screen dimensions
//#define SCREEN_WIDTH    128
//#define SCREEN_HEIGHT   64


Audio speaker;
File audioFile;

// Adafruit_SSD1306 screen = Adafruit_SSD1306(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

int volume = 5;

//function to make sure each status stays between 0 and 21
//int keepBetween0And21(int value) {
//  if (value < 0) return 0;
//  if (value > 21) return 21;
//  return value;
// }

// enum type assigns a name to any possible action the user can take on on the mp3 player
// enum ButtonPress { REWIND_BUTTON, PLAY_PAUSE_BUTTON, FORWARD_BUTTON, VOLUME_UP_BUTTON, VOLUME_DOWN_BUTTON };
// const ButtonPress buttonNames[5] = { REWIND_BUTTON, PLAY_PAUSE_BUTTON, FORWARD_BUTTON, VOLUME_UP_BUTTON, VOLUME_DOWN_BUTTON };
// const int buttonPins[5] = { SCROLL_BUTTON_PIN, SELECT_BUTTON_PIN, BACK_BUTTON_PIN };
// bool previousButtonStates[5] = { HIGH, HIGH, HIGH, HIGH, HIGH };
// 
// ButtonPress getPressedButton() {
//   ButtonPress pressedButton = NO_BUTTON;
//   for (int i = 0; i<3; i++) {
//     bool isPressedNow = digitalRead(buttonPins[i]);
//     if (previousButtonStates[i] == HIGH && isPressedNow == LOW) pressedButton = buttonNames[i];
//       previousButtonStates[i] = isPressedNow;
//   }
//   if (pressedButton != NO_BUTTON) delay(20);
//   return pressedButton;
// }

void setup() {
  Serial.begin(115200);

  pinMode(SD_CHIP_SELECT_PIN, OUTPUT);
  // pinMode(REWIND_BUTTON_PIN, INPUT_PULLUP);
  // pinMode(PLAY_PAUSE_BUTTON_PIN, INPUT_PULLUP);
  // pinMode(FAST_FORWARD_BUTTON_PIN, INPUT_PULLUP);
  // pinMode(VOLUME_DOWN_BUTTON_PIN, INPUT_PULLUP);
  // pinMode(VOLUME_UP_BUTTON_PIN, INPUT_PULLUP);

  digitalWrite(SD_CHIP_SELECT_PIN, HIGH);
  // digitalWrite(REWIND_BUTTON_PIN, HIGH);
  // digitalWrite(PLAY_PAUSE_BUTTON_PIN, HIGH);
  // digitalWrite(FAST_FORWARD_BUTTON_PIN, HIGH);
  // digitalWrite(VOLUME_DOWN_BUTTON_PIN, HIGH);
  // digitalWrite(VOLUME_UP_BUTTON_PIN, HIGH);
  SPI.begin(SD_CLOCK_PIN, SD_MISO_PIN, SD_MOSI_PIN, SD_CHIP_SELECT_PIN);
  SD.begin(SD_CHIP_SELECT_PIN);

  if (!SD.begin(SD_CHIP_SELECT_PIN)) {
    Serial.println("SD mount failed");
    return;
  }

  audioFile = SD.open("/test.wav");
  if (!audioFile) {
    Serial.println("Failed to open file");
    return;
  }
  speaker.setVolume(volume); // 0...21

  // Skip the 44-byte WAV header (standard PCM WAV)
  audioFile.seek(44);

  i2s_config_t i2s_config = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX),
    .sample_rate = 44100,
    .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,
    .channel_format = I2S_CHANNEL_FMT_RIGHT_LEFT,
    .communication_format = I2S_COMM_FORMAT_STAND_I2S,
    .intr_alloc_flags = 0,
    .dma_buf_count = 8,
    .dma_buf_len = 64
  };

  i2s_pin_config_t pin_config = {
    .bck_io_num = AMP_BCL_PIN,
    .ws_io_num = AMP_LRC_PIN,
    .data_out_num = AMP_DIN_PIN,
    .data_in_num = I2S_PIN_NO_CHANGE
  };

  i2s_driver_install(I2S_NUM_0, &i2s_config, 0, NULL);
  i2s_set_pin(I2S_NUM_0, &pin_config);

  Serial.println("Playing...");
}

void loop() {
  // ButtonPress pressedButton = getPressedButton();
  speaker.loop();
}