#include "UniAttachmentBus.h"

// Контроллер I2C №1 ESP32. Wire (контроллер №0) остаётся основной шиной UNI.
static TwoWire g_uniAttachmentWire(1);

UniAttachmentBus::UniAttachmentBus() : _wire(&g_uniAttachmentWire), _ready(false) {}

bool UniAttachmentBus::begin(uint8_t sda, uint8_t scl, uint32_t frequency) {
    _ready = _wire->begin(sda, scl, frequency);
    return _ready;
}

TwoWire& UniAttachmentBus::wire() { return *_wire; }
bool UniAttachmentBus::isReady() const { return _ready; }
