#include "custom_extras.h"
#include "core/display.h"
#include "core/mykeyboard.h"
#include "core/settings.h"
#include "core/utils.h"
#include <Arduino.h>
#include <time.h>

void custom_alarm_menu() {
    int alarmHour = 7;
    int alarmMinute = 0;
    bool alarmArmed = false;

    while (!check(EscPress)) {
        tft.fillScreen(bruceConfig.bgColor);
        tft.setTextSize(FM);
        tft.setTextColor(bruceConfig.priColor, bruceConfig.bgColor);
        tft.drawCentreString("Wecker / Alarm", tftWidth / 2, 12, 1);

        struct tm nowTm {};
        getLocalTime(&nowTm, 100);

        char nowBuf[16];
        snprintf(nowBuf, sizeof(nowBuf), "Jetzt: %02d:%02d", nowTm.tm_hour, nowTm.tm_min);
        tft.setTextSize(FP);
        tft.drawCentreString(nowBuf, tftWidth / 2, 42, 1);

        char almBuf[32];
        snprintf(
            almBuf,
            sizeof(almBuf),
            "Weckzeit: %02d:%02d [%s]",
            alarmHour,
            alarmMinute,
            alarmArmed ? "AKTIV" : "AUS"
        );
        tft.setTextSize(FM);
        tft.drawCentreString(almBuf, tftWidth / 2, 70, 1);

        tft.setTextSize(FP);
        tft.drawCentreString("OK: Aktiv/Aus | +15m / +1h", tftWidth / 2, 104, 1);
        tft.drawCentreString("ESC: Zurueck", tftWidth / 2, 122, 1);

        if (alarmArmed && nowTm.tm_hour == alarmHour && nowTm.tm_min == alarmMinute && nowTm.tm_sec < 10) {
            alarmArmed = false;
            tft.fillScreen(bruceConfig.bgColor);
            tft.setTextSize(FM);
            tft.setTextColor(bruceConfig.priColor, bruceConfig.bgColor);
            tft.drawCentreString("ALARM!", tftWidth / 2, tftHeight / 2 - 12, 2);
            tft.setTextSize(FP
cat << 'EOF' > ~/patch_bruce.sh
#!/data/data/com.termux/files/usr/bin/bash
set -e
cd ~/Bruce

cat << 'HEX_EOF' > src/modules/others/custom_extras.h
#pragma once

void custom_alarm_menu();
void custom_snake_game();
HEX_EOF

cat << 'CEX_EOF' > src/modules/others/custom_extras.cpp
#include "custom_extras.h"
#include "core/display.h"
#include "core/mykeyboard.h"
#include "core/settings.h"
#include "core/utils.h"
#include <Arduino.h>
#include <time.h>

void custom_alarm_menu() {
    int alarmHour = 7;
    int alarmMinute = 0;
    bool alarmArmed = false;

    while (!check(EscPress)) {
        tft.fillScreen(bruceConfig.bgColor);
        tft.setTextSize(FM);
        tft.setTextColor(bruceConfig.priColor, bruceConfig.bgColor);
        tft.drawCentreString("Wecker / Alarm", tftWidth / 2, 12, 1);

        struct tm nowTm {};
        getLocalTime(&nowTm, 100);

        char nowBuf[16];
        snprintf(nowBuf, sizeof(nowBuf), "Jetzt: %02d:%02d", nowTm.tm_hour, nowTm.tm_min);
        tft.setTextSize(FP);
        tft.drawCentreString(nowBuf, tftWidth / 2, 42, 1);

        char almBuf[32];
        snprintf(
            almBuf,
            sizeof(almBuf),
            "Weckzeit: %02d:%02d [%s]",
            alarmHour,
            alarmMinute,
            alarmArmed ? "AKTIV" : "AUS"
        );
        tft.setTextSize(FM);
        tft.drawCentreString(almBuf, tftWidth / 2, 70, 1);

        tft.setTextSize(FP);
        tft.drawCentreString("OK: Aktiv/Aus | +15m / +1h", tftWidth / 2, 104, 1);
        tft.drawCentreString("ESC: Zurueck", tftWidth / 2, 122, 1);

        if (alarmArmed && nowTm.tm_hour == alarmHour && nowTm.tm_min == alarmMinute && nowTm.tm_sec < 10) {
            alarmArmed = false;
            tft.fillScreen(bruceConfig.bgColor);
            tft.setTextSize(FM);
            tft.setTextColor(bruceConfig.priColor, bruceConfig.bgColor);
            tft.drawCentreString("ALARM!", tftWidth / 2, tftHeight / 2 - 12, 2);
            tft.setTextSize(FP);
            tft.drawCentreString("Taste druecken...", tftWidth / 2, tftHeight / 2 + 16, 1);
            while (!check(AnyKeyPress)) {
                delay(50);
            }
        }

        if (check(SelPress) || check(OKPress)) {
            alarmArmed = !alarmArmed;
            delay(180);
        } else if (check(UpArrow) || check(NextPress)) {
            alarmMinute += 15;
            if (alarmMinute >= 60) {
                alarmMinute = 0;
                alarmHour = (alarmHour + 1) % 24;
            }
            delay(140);
        } else if (check(DownArrow) || check(PrevPress)) {
            alarmHour = (alarmHour + 1) % 24;
            delay(140);
        }

        delay(100);
    }
}

void custom_snake_game() {
    constexpr int CELL = 8;
    int playTop = 24;
    int cols = (tftWidth - 16) / CELL;
    int rows = (tftHeight - playTop - 16) / CELL;
    if (cols < 8) cols = 8;
    if (rows < 8) rows = 8;
    int offsetX = (tftWidth - cols * CELL) / 2;
    int offsetY = playTop + ((tftHeight - playTop - rows * CELL) / 2);

    constexpr int MAX_LEN = 120;
    int sx[MAX_LEN], sy[MAX_LEN];
    int len = 4, dirX = 1, dirY = 0, score = 0;

    for (int i = 0; i < len; i++) {
        sx[i] = cols / 2 - i;
        sy[i] = rows / 2;
    }

    int foodX = (cols * 3) / 4;
    int foodY = rows / 2;

    while (!check(EscPress)) {
        if (check(UpArrow) && dirY != 1) { dirX = 0; dirY = -1; }
        else if (check(DownArrow) && dirY != -1) { dirX = 0; dirY = 1; }
        else if (check(PrevPress) && dirX != 1) { dirX = -1; dirY = 0; }
        else if (check(NextPress) && dirX != -1) { dirX = 1; dirY = 0; }

        int nextX = sx[0] + dirX;
        int nextY = sy[0] + dirY;
        if (nextX < 0 || nextX >= cols || nextY < 0 || nextY >= rows) break;

        bool hitSelf = false;
        for (int i = 0; i < len; i++) {
            if (sx[i] == nextX && sy[i] == nextY) { hitSelf = true; break; }
        }
        if (hitSelf) break;

        bool ateFood = (nextX == foodX && nextY == foodY);
        int moveCount = ateFood && len < MAX_LEN ? len : len - 1;
        for (int i = moveCount; i > 0; i--) {
            sx[i] = sx[i - 1];
            sy[i] = sy[i - 1];
        }
        sx[0] = nextX;
        sy[0] = nextY;

        if (ateFood) {
            if (len < MAX_LEN) len++;
            score += 10;
            foodX = esp_random() % cols;
            foodY = esp_random() % rows;
        }

        tft.fillScreen(bruceConfig.bgColor);
        tft.setTextSize(FP);
        tft.setTextColor(bruceConfig.priColor, bruceConfig.bgColor);
        char scoreBuf[32];
        snprintf(scoreBuf, sizeof(scoreBuf), "Snake  Punkte: %d", score);
        tft.drawString(scoreBuf, offsetX, 6, 1);
        tft.drawRect(offsetX - 2, offsetY - 2, cols * CELL + 4, rows * CELL + 4, bruceConfig.priColor);
        tft.fillRect(offsetX + foodX * CELL + 1, offsetY + foodY * CELL + 1, CELL - 2, CELL - 2, bruceConfig.priColor);

        for (int i = 0; i < len; i++) {
            tft.fillRect(
                offsetX + sx[i] * CELL + 1,
                offsetY + sy[i] * CELL + 1,
                CELL - 2,
                CELL - 2,
                i == 0 ? TFT_WHITE : bruceConfig.priColor
            );
        }
        delay(150);
    }

    tft.fillScreen(bruceConfig.bgColor);
    tft.setTextSize(FM);
    tft.setTextColor(bruceConfig.priColor, bruceConfig.bgColor);
    tft.drawCentreString("Game Over", tftWidth / 2, tftHeight / 2 - 18, 1);
    char finalBuf[32];
    snprintf(finalBuf, sizeof(finalBuf), "Punkte: %d", score);
    tft.setTextSize(FP);
    tft.drawCentreString(finalBuf, tftWidth / 2, tftHeight / 2 + 6, 1);
    delay(1200);
}
