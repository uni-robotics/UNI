#ifndef UNI_ATTACHMENT_BUS_H
#define UNI_ATTACHMENT_BUS_H

#include <Arduino.h>
#include <Wire.h>

// Отдельная физическая шина для внешних I2C-насадок.
// Основная шина UNI (Wire, SDA 21 / SCL 22) этим классом не изменяется.
class UniAttachmentBus {
public:
    UniAttachmentBus();
    bool begin(uint8_t sda = 15, uint8_t scl = 14, uint32_t frequency = 100000);
    TwoWire& wire();
    bool isReady() const;

private:
    TwoWire* _wire;
    bool _ready;
};

#endif
