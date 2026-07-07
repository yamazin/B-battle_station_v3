#include <Arduino.h>

//ESP32 board library: v1.0.4
//ESP32 HUB75 LED MATRIX library: v2.0.7
#include <Adafruit_NeoPixel.h>
#include <Adafruit_GFX.h>
#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h>


#define LED_PIN        2
#define LED_NEOPIXEL  33
#define NUMPIXELS      3
#define BUTTON_PIN    32

// Phototransistor pins: S1=front, S2=rear (30mm apart)
// GPIO 34-39 are input-only; 21/22 are standard GPIO
#define PIN_S1_0      36    // Target 0 front sensor
#define PIN_S2_0      39    // Target 0 rear  sensor
#define PIN_S1_1      34    // Target 1 front sensor
#define PIN_S2_1      35    // Target 1 rear  sensor
#define PIN_S1_2      21    // Target 2 front sensor
#define PIN_S2_2      22    // Target 2 rear  sensor

// Speed detection constants
#define SENSOR_DIST_M        0.030f    // Distance between S1 and S2 [m]
#define SPEED_THR_PT1_KMPH   5.0f     // Threshold for 1 pt [km/h]
#define SPEED_THR_PT2_KMPH  12.0f     // Threshold for 2 pt [km/h]
#define SPEED_THR_PT3_KMPH  18.0f     // Threshold for 3 pt [km/h]
#define DT_MIN_US            2000LL   // Min valid travel time [µs] (~40 km/h at 30mm)
#define DT_MAX_US         1000000LL   // Max valid travel time [µs] (timeout ~0.1 km/h)
#define S1_DEBOUNCE_US        500LL   // S1 electrical debounce [µs]
#define LOCKOUT_US          10000LL   // Post-detection lockout per target [µs]

#define DEBOUNCE_TIME 50 // the debounce time in millisecond, increase this time if it still chatters
#define HOLD_TIME   800 //switch hold time

#define GAME_DURATION_SEC 60 // ゲーム時間（SPEED_KING/SPEED_KING_X3以外）[秒]

#define FLASHBAN_EX_ACTIVE_MIN_MS 1000  // FLASH_BAN_EX/EX_Bでターゲットが点灯し続ける時間の最小値[ms]
#define FLASHBAN_EX_ACTIVE_MAX_MS 2500  // FLASH_BAN_EX/EX_Bでターゲットが点灯し続ける時間の最大値[ms]
#define FLASHBAN_EX_SPAWN_MIN_MS  1000  // FLASH_BAN_EX/EX_Bでターゲットが新規出現する間隔の最小値[ms]
#define FLASHBAN_EX_SPAWN_MAX_MS  2000  // FLASH_BAN_EX/EX_Bでターゲットが新規出現する間隔の最大値[ms]

#define PANEL_RES_X 64      // Number of pixels wide of each INDIVIDUAL panel module. 
#define PANEL_RES_Y 32     // Number of pixels tall of each INDIVIDUAL panel module.
#define PANEL_CHAIN 1      // Total number of panels chained one to another