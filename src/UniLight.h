#ifndef UNI_LIGHT_H
#define UNI_LIGHT_H

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include "UniAttachmentManager.h"

// Параметры светодиодной матрицы UniLight.
static const uint8_t UNI_LIGHT_PIN = 32;
static const uint16_t UNI_LIGHT_NUM_PIXELS = 72;
static const uint8_t UNI_LIGHT_MAX_BRIGHTNESS = 50;
static const uint8_t UNI_LIGHT_COLUMNS = 24;
static const uint8_t UNI_LIGHT_LEDS_PER_COLUMN = 3;
static const uint8_t UNI_LIGHT_RINGS = 3;

// Идентификатор насадки UniLight.
static const uint16_t UNI_LIGHT_DEVICE_ID = 0x0002;

struct UniLightRGB {
    int r;
    int g;
    int b;
};

class UniLight {
public:
    UniLight();

    bool isConnected() const;

    // Общие операции.
    void brightness(int value);
    void all(int r, int g, int b);
    void clear();
    void pixel(int index, int r, int g, int b);

    // Управление столбцами.
    void column(int column, int r, int g, int b);
    void columnClear(int column);
    void columnBrightness(int column, int r, int g, int b, int brightness);

    // Световые эффекты.
    void rainbow(int speed, int duration);
    void running(int r, int g, int b, int duration);
    void breathing(int r, int g, int b, int duration);
    void fill(int r, int g, int b, int duration);
    void sparkle(int r, int g, int b, int duration, int count);
    void rotating(int r, int g, int b, int duration,
                  int segmentLength, int rotations);

    // Управление кольцами.
    void ring(int ring, int r, int g, int b);
    void ringClear(int ring);

    // Эффект загрузки.
    void loading(int r, int g, int b, int duration, int rotations);

    // Стрелки. column 0 — верх, далее против часовой стрелки.
    void arrowUp(int r, int g, int b);
    void arrowDown(int r, int g, int b);
    void arrowLeft(int r, int g, int b);
    void arrowRight(int r, int g, int b);

    // Смайлики и символы.
    void smile(int r, int g, int b);
    void sad(int r, int g, int b);
    void angry(int r, int g, int b);
    void heart(int r, int g, int b);

    // Четыре сектора: 1 — верх, 2 — лево, 3 — низ, 4 — право.
    // sectors(count) включает первые count секторов в этом порядке.
    void sector(int number, int r, int g, int b);
    void sectors(int count, int r, int g, int b);

    // Аналоговые часы и секундомер.
    void clock(int hours, int minutes, int r, int g, int b);
    void stopwatchStart();
    void stopwatchStop();
    void stopwatchReset();
    void stopwatchDisplay(int r, int g, int b);
    unsigned long stopwatchElapsed() const;

private:
    uint32_t _brightnessBase[UNI_LIGHT_NUM_PIXELS];
    bool _brightnessBaseSaved;

    bool ensureReady();
    UniLightRGB convertPercentToRGB(int r, int g, int b);

    void setColumn(int column, uint32_t color);
    void clearColumnInternal(int column);
    void setColumnBrightnessInternal(int column,
                                     int r, int g, int b,
                                     int brightness);
    void drawArrowAt(int tipColumn, int r, int g, int b);

    Adafruit_NeoPixel _pixels;
    bool _initialized;

    // Состояние секундомера.
    bool _stopwatchRunning = false;
    unsigned long _stopwatchStartedAt = 0;
    unsigned long _stopwatchElapsed = 0;
};

#endif
