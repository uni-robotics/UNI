
#ifndef UNI_ATTACHMENT_MANAGER_H
#define UNI_ATTACHMENT_MANAGER_H

#include <Arduino.h>
#include "UniAttachmentProtocol.h"

static const uint8_t UNI_ATTACHMENT_MAX_DEVICES = 9;

// Информация об обнаруженной насадке.
struct UniAttachmentInfo {
    uint8_t address;
    uint16_t deviceId;
    uint8_t hardwareRevision;
    uint8_t firmwareMajor;
    uint8_t firmwareMinor;
    uint8_t uid[12];
    bool uidValid;
};

class UniAttachmentManager {
public:
    explicit UniAttachmentManager(UniAttachmentBus& bus);

    bool begin(uint8_t sda = 15,
               uint8_t scl = 14,
               uint32_t frequency = 100000);

    uint8_t discover();

    uint8_t count() const;

    const UniAttachmentInfo* device(uint8_t index) const;

    // Поиск насадки по типу.
    int8_t findById(uint16_t deviceId) const;
    // Поиск насадки по типу и порядковому номеру.
    // occurrence = 0 — первая, 1 — вторая, 2 — третья.
    int8_t findById(uint16_t deviceId, uint8_t occurrence) const;

    // Поиск конкретной насадки по уникальному UID.
    int8_t findByUID(const uint8_t uid[12]) const;

    bool ping(uint8_t address);

    UniAttachmentProtocol& protocol();

private:
    bool readInfo(uint8_t address, UniAttachmentInfo& info);
    bool readUid(uint8_t address, uint8_t uid[12]);
    bool assignAddress(uint8_t oldAddress, uint8_t newAddress);

    UniAttachmentBus& _bus;
    UniAttachmentProtocol _protocol;
    UniAttachmentInfo _devices[UNI_ATTACHMENT_MAX_DEVICES];
    uint8_t _count;
};

// Общий менеджер насадок для всей библиотеки UNI.
UniAttachmentManager& uniAttachmentManager();

#endif
