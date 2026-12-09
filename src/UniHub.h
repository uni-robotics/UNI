
#ifndef UNI_HUB_H
#define UNI_HUB_H

#include <Arduino.h>
#include "UniAttachmentManager.h"

// Контакты разъёма UNISens.
// Числовые значения соответствуют PIN_* в STM32.
enum UNIHubPin : uint8_t {
    P9  = 0,  // PA4
    P10 = 1,  // PA5
    P11 = 2,  // PA6
    P12 = 3,  // PB0
    P13 = 4,  // PB1
    P14 = 5,  // PB10
    P15 = 6,  // PB11
    P16 = 7   // PB12
};

static const uint16_t UNI_HUB_DEVICE_ID = 0x0001;

class UniHub {
public:
    // Выбор первой найденной насадки UNISens.
    UniHub();

    // Выбор по Device ID.
    UniHub(UniAttachmentManager& manager, uint16_t deviceId);

    // Выбор конкретной насадки по UID.
    UniHub(const uint8_t uid[12]);

    // Выбор по UID с указанием менеджера.
    UniHub(UniAttachmentManager& manager,
           const uint8_t uid[12]);

    bool begin();

    bool isConnected() const;
    uint8_t address() const;

    // Цифровые и аналоговые операции.
    bool pinMode(uint8_t pin, uint8_t mode);
    bool digitalWrite(uint8_t pin, bool value);
    int digitalRead(uint8_t pin);
    int analogRead(uint8_t pin);
    bool analogWrite(uint8_t pin, uint8_t value);

private:
    bool command(uint8_t cmd,
                 const uint8_t* payload,
                 uint8_t payloadLength,
                 uint8_t* response,
                 uint8_t& responseLength);

    UniAttachmentManager& _manager;

    uint16_t _deviceId;

    // Порядковый номер платы среди устройств одного типа.
    uint8_t _occurrence;

    uint8_t _uid[12];

    bool _useUID;

    uint8_t _address;
};

#endif
