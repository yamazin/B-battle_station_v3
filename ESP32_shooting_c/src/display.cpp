#include "globals.h"
#include "system_control.h"
#include "points.h"
#include "game_logic.h"
#include "display.h"
#include "colors.h"

void display_select_mode() {
  dma_display->clearScreen();
  dma_display->fillScreen(myBLACK);

  dma_display->setTextSize(1);
  dma_display->setTextColor(myRED);
  dma_display->setCursor(0, 2);
  dma_display->println(" B-BATTLE");
  dma_display->println("   STATION");

  dma_display->drawRect(1, 0, 62, 19, dma_display->color444(100, 0, 100));
  dma_display->fillRect(0, 22, 64, 8, dma_display->color444(0, 3, 0));

  dma_display->setTextColor(myWHITE);
  dma_display->setCursor(2, 22);

  pixels.setPixelColor(0, LED_BLACK);
  pixels.setPixelColor(1, LED_BLACK);
  pixels.setPixelColor(2, LED_BLACK);
  pixels.show();
  delay(100);

  switch (getGameMode()) {
    case GameMode::B_SHOOTING:     dma_display->setTextColor(myWHITE);
                                   dma_display->println("B-SHOOTING");
                                   Serial.println("B-Shooting"); break;
    case GameMode::CLASSIC:        dma_display->setTextColor(myWHITE);
                                   dma_display->println("CLASSIC");
                                   Serial.println("Classic"); break;
    case GameMode::FLASH_BAN:      dma_display->setTextColor(myWHITE);
                                   dma_display->println("FLASH BAN");
                                   Serial.println("Flash Ban"); break;
    case GameMode::FLASH_BAN_EX:   dma_display->setTextColor(myWHITE);
                                   dma_display->println("FLASH EX");
                                   Serial.println("Flash EX"); break;
    case GameMode::FLASH_BAN_B:    dma_display->setTextColor(myBLUE);
                                   dma_display->println("FLASH-B");
                                   Serial.println("Flash-B"); break;
    case GameMode::FLASH_BAN_EX_B: dma_display->setTextColor(myBLUE);
                                   dma_display->println("FLASH EX-B");
                                   Serial.println("Flash EX-B"); break;
    case GameMode::SPEED_KING:     dma_display->setTextColor(myWHITE);
                                   dma_display->println("SPEED KING");
                                   Serial.println("SpeedKing"); break;
    case GameMode::SPEED_KING_X3:  dma_display->setTextColor(myWHITE);
                                   dma_display->println("SPEED X3");
                                   Serial.println("SpeedKing X"); break;
    default: break;
  }
}

void LCD_shooting_startview() {
  const uint8_t left   = 2;
  const uint8_t h      = 2;
  const uint8_t fillH  = 16;
  const uint8_t smallH = 10;
  const uint8_t largeH = 4;

  dma_display->fillScreen(myBLACK);
  dma_display->setTextSize(1);
  dma_display->setTextColor(dma_display->color444(0, 15, 15));
  dma_display->setCursor(2, 8);

  pixels.setPixelColor(0, LED_BLACK);
  pixels.setPixelColor(1, LED_BLACK);
  pixels.setPixelColor(2, LED_BLACK);

  switch (getGameMode()) {
    case GameMode::B_SHOOTING:     dma_display->print("B-SHOOTING"); break;
    case GameMode::CLASSIC:        dma_display->print("CLASSIC"); break;
    case GameMode::FLASH_BAN:      dma_display->print("FLASH BAN "); break;
    case GameMode::FLASH_BAN_EX:   dma_display->print("FLASH BAN-EX"); break;
    case GameMode::FLASH_BAN_B:    dma_display->print("FLASH BAN-B"); break;
    case GameMode::FLASH_BAN_EX_B: dma_display->print("F-BAN-EX-B"); break;
    case GameMode::SPEED_KING:     dma_display->print("SPEED KING"); break;
    case GameMode::SPEED_KING_X3:  dma_display->print("SPEED KING X3"); break;
    default: break;
  }

  dma_display->setTextColor(myRED);
  dma_display->setCursor(10, 20);
  dma_display->print(" READY!?");
  delay(1000);

  for (int i = 0; i < 3; i++) {
    pixels.setPixelColor(0, pixels.Color(50, 0, 0));
    pixels.setPixelColor(1, pixels.Color(50, 0, 0));
    pixels.setPixelColor(2, pixels.Color(50, 0, 0));
    pixels.show();
    delay(1000);
    pixels.setPixelColor(0, LED_BLACK);
    pixels.setPixelColor(1, LED_BLACK);
    pixels.setPixelColor(2, LED_BLACK);
    pixels.show();
    delay(1000);
  }

  dma_display->fillScreen(myBLACK);
  dma_display->setCursor(10, 12);
  dma_display->print(" FIGHT!!");

  pixels.setPixelColor(0, pixels.Color(0, 50, 0));
  pixels.setPixelColor(1, pixels.Color(0, 50, 0));
  pixels.setPixelColor(2, pixels.Color(0, 50, 0));
  pixels.show();
  delay(1000);
  pixels.setPixelColor(0, LED_BLACK);
  pixels.setPixelColor(1, LED_BLACK);
  pixels.setPixelColor(2, LED_BLACK);
  pixels.show();

  dma_display->fillScreen(myBLACK);

  if ((getGameMode() != GameMode::SPEED_KING) && (getGameMode() != GameMode::SPEED_KING_X3)) {
    dma_display->drawLine(2, 21, 61, 21, dma_display->color444(10, 10, 10));
    dma_display->setTextColor(myRED);

    if ((getGameMode() == GameMode::CLASSIC) || (getGameMode() == GameMode::FLASH_BAN) || (getGameMode() == GameMode::FLASH_BAN_B)) {
      dma_display->setTextSize(2);
      dma_display->fillRect(left, h, 36, fillH, myBLACK);
      dma_display->setCursor(left, largeH);
    } else {
      dma_display->setTextSize(1);
      dma_display->fillRect(left, h, 21, fillH, myBLACK);
      dma_display->setCursor(left, smallH);
    }
    dma_display->println(0);

    dma_display->setTextColor(myYELLOW);

    if ((getGameMode() == GameMode::CLASSIC) || (getGameMode() == GameMode::FLASH_BAN) || (getGameMode() == GameMode::FLASH_BAN_B)) {
      dma_display->setTextSize(1);
      dma_display->fillRect(40, h, 24, fillH, myBLACK);
      dma_display->setCursor(40, smallH);
    } else {
      dma_display->setTextSize(2);
      dma_display->fillRect(28, h, 36, fillH, myBLACK);
      dma_display->setCursor(28, largeH);
    }
    dma_display->println(0);

  } else {
    dma_display->setTextSize(1);

    dma_display->setTextColor(myRED);
    dma_display->setCursor(3, 3);
    dma_display->print("try: 0");

    dma_display->setTextColor(myWHITE);
    dma_display->setCursor(3, 13);
    dma_display->print("speed:");

    dma_display->setCursor(3, 23);
    dma_display->setTextColor(myYELLOW);
    dma_display->print("ave:");
  }

  activateGame();
}

void LCD_stopwatch() {
  int sw = getStopwatch();
  if (sw > -1) {
    dma_display->setTextSize(1);
    dma_display->fillRect(48, 24, 16, 8, myBLACK);
    dma_display->setTextColor(myWHITE);
    dma_display->setCursor(48, 24);
    dma_display->println(sw);
  } else if (sw == -1) {
    dma_display->setTextSize(1);
    dma_display->fillRect(42, 24, 22, 8, myBLACK);
    dma_display->setTextColor(myWHITE);
    dma_display->setCursor(42, 24);
    if ((getGameMode() == GameMode::CLASSIC) || (getGameMode() == GameMode::FLASH_BAN) || (getGameMode() == GameMode::FLASH_BAN_B)) {
      dma_display->println(getGameHitCount());
    } else {
      dma_display->println(getGamePoint());
    }
    decrementStopwatch();
  }
}

void LCD_shooting_idle() {
  const uint8_t left   = 2;
  const uint8_t h      = 2;
  const uint8_t fillH  = 16;
  const uint8_t smallH = 10;
  const uint8_t largeH = 4;

  dma_display->setTextColor(myRED);

  if ((getGameMode() == GameMode::CLASSIC) || (getGameMode() == GameMode::FLASH_BAN) || (getGameMode() == GameMode::FLASH_BAN_B)) {
    dma_display->setTextSize(2);
    dma_display->fillRect(left, h, 36, fillH, myBLACK);
    dma_display->setCursor(left, largeH);
  } else {
    dma_display->setTextSize(1);
    dma_display->fillRect(left, h, 21, fillH, myBLACK);
    dma_display->setCursor(left, smallH);
  }
  dma_display->println(getGameHitCount());

  dma_display->setTextColor(myYELLOW);

  if ((getGameMode() == GameMode::CLASSIC) || (getGameMode() == GameMode::FLASH_BAN) || (getGameMode() == GameMode::FLASH_BAN_B)) {
    dma_display->setTextSize(1);
    dma_display->fillRect(40, h, 24, fillH, myBLACK);
    dma_display->setCursor(40, smallH);
  } else {
    dma_display->setTextSize(2);
    dma_display->fillRect(28, h, 36, fillH, myBLACK);
    dma_display->setCursor(28, largeH);
  }
  dma_display->println(getGamePoint());

  dma_display->setTextSize(1);
  dma_display->fillRect(0, 24, 16, 8, myBLACK);
  dma_display->setTextColor(dma_display->color444(0, 20, 150));
  dma_display->setCursor(0, 24);

  if (isPointPositive()) {
    switch (getPt()) {
      case 0: dma_display->println("+0"); break;
      case 1: dma_display->println("+1"); break;
      case 2: dma_display->println("+2"); break;
      case 3: dma_display->println("+3"); break;
      default: break;
    }
  } else {
    switch (getPt()) {
      case 0: dma_display->println("+0"); break;
      case 1: dma_display->println("-1"); break;
      case 2: dma_display->println("-2"); break;
      case 3: dma_display->println("-3"); break;
      default: break;
    }
  }

  dma_display->setTextSize(1);
  dma_display->fillRect(17, 24, 24, 8, myBLACK);
  dma_display->setTextColor(dma_display->color444(0, 20, 150));
  dma_display->setCursor(17, 24);
  dma_display->println(getPower());
}

void LCD_speedKing_idle() {
  uint8_t cnt = getTryCount();
  if (cnt - 1) {
    dma_display->clearScreen();
    dma_display->fillScreen(myBLACK);
    dma_display->setTextSize(1);

    dma_display->setCursor(3, 3);
    dma_display->setTextColor(myRED);
    if (cnt < 26) {
      dma_display->print("try: ");
      dma_display->println(cnt - 1);
    } else {
      dma_display->print("FINISHED");
    }

    int buf = getSpeedTimerBuf();
    dma_display->setCursor(3, 13);
    dma_display->setTextColor(myWHITE);
    if (buf < 100) {
      dma_display->print("speed:0.");
      dma_display->print(buf);
    } else {
      dma_display->print("speed:");
      dma_display->print(buf / 100);
      dma_display->print(".");
      dma_display->print(buf % 100);
    }

    long sum = getSpeedTimerSum();
    dma_display->setCursor(3, 23);
    dma_display->setTextColor(myYELLOW);
    if ((sum / (cnt - 1)) < 100) {
      dma_display->print("ave:0.");
      dma_display->print(sum / (cnt - 1));
    } else {
      dma_display->print("ave:");
      dma_display->print(sum / (cnt - 1) / 100);
      dma_display->print(".");
      dma_display->print(sum / (cnt - 1) % 100);
    }
  }
}

void LCD_speedKingX_idle() {
  uint8_t cnt = getTryCount();
  if (cnt - 1) {
    dma_display->clearScreen();
    dma_display->fillScreen(myBLACK);
    dma_display->setTextSize(1);

    dma_display->setCursor(3, 3);
    dma_display->setTextColor(myRED);
    if (cnt < 21) {
      dma_display->print("try: ");
      dma_display->println(cnt - 1);
    } else {
      dma_display->print("FINISHED");
    }

    int buf = getSpeedTimerBuf();
    dma_display->setCursor(3, 13);
    dma_display->setTextColor(myWHITE);
    if (buf < 100) {
      dma_display->print("speed:0.");
      dma_display->print(buf);
    } else {
      dma_display->print("speed:");
      dma_display->print(buf / 100);
      dma_display->print(".");
      dma_display->print(buf % 100);
    }

    long sum = getSpeedTimerSum();
    dma_display->setCursor(3, 23);
    dma_display->setTextColor(myYELLOW);
    if ((sum / (cnt - 1)) < 100) {
      dma_display->print("ave:0.");
      dma_display->print(sum / (cnt - 1));
    } else {
      dma_display->print("ave:");
      dma_display->print(sum / (cnt - 1) / 100);
      dma_display->print(".");
      dma_display->print(sum / (cnt - 1) % 100);
    }
  }
}
