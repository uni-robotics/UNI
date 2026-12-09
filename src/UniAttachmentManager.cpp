
#include "UniAttachmentManager.h"
#include <string.h>

// Общая шина и общий менеджер насадок для всей библиотеки UNI.
namespace {
    UniAttachmentBus g_uniAttachmentBus;
    UniAttachmentManager g_uniAttachmentManager(g_uniAttachmentBus);
}

// Возвращает единый экземпляр менеджера.
// UniBase и драйверы насадок используют именно его.
UniAttachmentManager& uniAttachmentManager() {
    return g_uniAttachmentManager;
}

UniAttachmentManager::UniAttachmentManager(UniAttachmentBus& bus)
    : _bus(bus), _protocol(bus), _count(0) {
    memset(_devices, 0, sizeof(_devices));
}

bool UniAttachmentManager::begin(uint8_t sda, uint8_t scl, uint32_t frequency) {
    return _bus.begin(sda, scl, frequency);
}

bool UniAttachmentManager::readInfo(uint8_t address, UniAttachmentInfo& info) {
    uint8_t response[10] = {0};
    uint8_t length = 0;

    if (!_protocol.transact(address, UNI_CMD_GET_INFO,
                            nullptr, 0, response, length) || length < 6) {
        return false;
    }

    info.address = address;
    info.deviceId = ((uint16_t)response[1] << 8) | response[2];
    info.hardwareRevision = response[3];
    info.firmwareMajor = response[4];
    info.firmwareMinor = response[5];

    return true;
}

bool UniAttachmentManager::readUid(uint8_t address, uint8_t uid[12]) {
    for (uint8_t part = 0; part < 2; ++part) {
        uint8_t response[10] = {0};
        uint8_t length = 0;

        if (!_protocol.transact(address, UNI_CMD_GET_UID_PART,
                                &part, 1, response, length) ||
            length < 10 || response[1] != part) {
            return false;
        }

        for (uint8_t i = 0; i < 8; ++i) {
            uint8_t offset = (uint8_t)(part * 8 + i);

            if (offset < 12) {
                uid[offset] = response[2 + i];
            }
        }
    }

    return true;
}

bool UniAttachmentManager::ping(uint8_t address) {
    uint8_t response[10] = {0};
    uint8_t length = 0;

    return _protocol.transact(address, UNI_CMD_PING,
                              nullptr, 0, response, length) && length >= 1;
}

bool UniAttachmentManager::assignAddress(uint8_t oldAddress, uint8_t newAddress) {
    uint8_t response[10] = {0};
    uint8_t length = 0;

    if (!_protocol.transact(oldAddress, UNI_CMD_SET_ADDRESS,
                            &newAddress, 1, response, length) ||
        length < 2 || response[1] != newAddress) {
        return false;
    }

    // STM32 применяет новый адрес после завершения ответа и STOP.
    delay(20);

    return ping(newAddress);
}

uint8_t UniAttachmentManager::discover() {
    _count = 0;
    memset(_devices, 0, sizeof(_devices));

    Serial.println("=== ATTACHMENT DISCOVERY ===");

    if (!_bus.isReady()) {
        Serial.println("ERROR: bus not ready");
        return 0;
    }

    while (_count < UNI_ATTACHMENT_MAX_DEVICES) {
        UniAttachmentInfo info = {};

        Serial.print("Searching at 0x");
        Serial.println(UNI_ATTACH_DISCOVERY_ADDRESS, HEX);

        if (!readInfo(UNI_ATTACH_DISCOVERY_ADDRESS, info)) {
            Serial.println("No device info");
            break;
        }

        Serial.print("Device ID: 0x");
        Serial.println(info.deviceId, HEX);

        info.uidValid = readUid(UNI_ATTACH_DISCOVERY_ADDRESS, info.uid);

        uint8_t newAddress =
            (uint8_t)(UNI_ATTACH_MIN_ADDRESS + _count);

        Serial.print("Assigning address: 0x");
        Serial.println(newAddress, HEX);

        if (!assignAddress(UNI_ATTACH_DISCOVERY_ADDRESS, newAddress)) {
            Serial.println("Address assignment FAILED");
            break;
        }

        info.address = newAddress;
        _devices[_count++] = info;

        Serial.println("Device added successfully");
    }

    Serial.print("Final device count: ");
    Serial.println(_count);

    return _count;
}

uint8_t UniAttachmentManager::count() const {
    return _count;
}

const UniAttachmentInfo* UniAttachmentManager::device(uint8_t index) const {
    return index < _count ? &_devices[index] : nullptr;
}

int8_t UniAttachmentManager::findById(uint16_t deviceId) const {
    return findById(deviceId, 0);
}


int8_t UniAttachmentManager::findById(
    uint16_t deviceId,
    uint8_t occurrence
) const {

    uint8_t found = 0;

    for (uint8_t i = 0; i < _count; ++i) {
        if (_devices[i].deviceId == deviceId) {

            if (found == occurrence) {
                return (int8_t)i;
            }

            found++;
        }
    }

    return -1;
}

int8_t UniAttachmentManager::findByUID(const uint8_t uid[12]) const {
    if (uid == nullptr) {
        return -1;
    }

    for (uint8_t i = 0; i < _count; ++i) {

        // Пропускаем устройства, UID которых не удалось прочитать.
        if (!_devices[i].uidValid) {
            continue;
        }

        // Сравниваем все 12 байт уникального идентификатора.
        if (memcmp(_devices[i].uid, uid, 12) == 0) {
            return (int8_t)i;
        }
    }

    return -1;
}

UniAttachmentProtocol& UniAttachmentManager::protocol() {
    return _protocol;
}
