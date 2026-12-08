#ifndef UNI_ATTACHMENT_PROTOCOL_H
#define UNI_ATTACHMENT_PROTOCOL_H

#include <Arduino.h>
#include "UniAttachmentBus.h"

static const uint8_t UNI_ATTACH_FRAME_SIZE = 16;
static const uint8_t UNI_ATTACH_DISCOVERY_ADDRESS = 0x10;
static const uint8_t UNI_ATTACH_MIN_ADDRESS = 0x11;
static const uint8_t UNI_ATTACH_MAX_ADDRESS = 0x19;

// Команды общего протокола прошивки STM32.
enum UniAttachmentCommand : uint8_t {
    UNI_CMD_GET_INFO = 0x01,
    UNI_CMD_PING = 0x02,
    UNI_CMD_GET_UID_PART = 0x05,
    UNI_CMD_SET_ADDRESS = 0x06,
    UNI_CMD_PIN_MODE = 0x13,
    UNI_CMD_GPIO_WRITE = 0x14,
    UNI_CMD_GPIO_READ = 0x15,
    UNI_CMD_PWM_WRITE = 0x16,
    UNI_CMD_ADC_READ = 0x17
};

class UniAttachmentProtocol {
public:
    explicit UniAttachmentProtocol(UniAttachmentBus& bus);
    bool transact(uint8_t address, uint8_t command, const uint8_t* payload,
                  uint8_t payloadLength, uint8_t* response,
                  uint8_t& responseLength, uint16_t timeoutMs = 100);
    static uint8_t crc8(const uint8_t* data, uint8_t length);

private:
    UniAttachmentBus& _bus;
    uint8_t _sequence;
};

#endif
