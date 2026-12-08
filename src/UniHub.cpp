
#include "UNIHub.h"

UniHub::UniHub()
    : _manager(uniAttachmentManager()),
      _deviceId(UNI_HUB_DEVICE_ID),
      _address(0) {
}

UniHub::UniHub(UniAttachmentManager& manager, uint16_t deviceId)
    : _manager(manager),
      _deviceId(deviceId),
      _address(0) {
}

bool UniHub::begin() {
    int8_t index = _manager.findById(_deviceId);

    if (index < 0) {
        _address = 0;
        return false;
    }

    const UniAttachmentInfo* info =
        _manager.device((uint8_t)index);

    _address = info ? info->address : 0;

    return _address != 0;
}

bool UniHub::isConnected() const {
    if (_address != 0) {
        return true;
    }

    return _manager.findById(_deviceId) >= 0;
}

uint8_t UniHub::address() const {
    if (_address != 0) {
        return _address;
    }

    int8_t index = _manager.findById(_deviceId);

    if (index < 0) {
        return 0;
    }

    const UniAttachmentInfo* info =
        _manager.device((uint8_t)index);

    return info ? info->address : 0;
}

bool UniHub::command(uint8_t cmd,
                     const uint8_t* payload,
                     uint8_t payloadLength,
                     uint8_t* response,
                     uint8_t& responseLength) {
    if (_address == 0 && !begin()) {
        return false;
    }

    return _manager.protocol().transact(
        _address,
        cmd,
        payload,
        payloadLength,
        response,
        responseLength
    );
}

bool UniHub::pinMode(uint8_t pin, uint8_t mode) {
    if (pin > 7) {
        return false;
    }

    if (mode != INPUT && mode != OUTPUT) {
        return false;
    }

    uint8_t stm32Mode =
        (mode == INPUT) ? 0 : 1;

    uint8_t payload[2] = {
        pin,
        stm32Mode
    };

    uint8_t response[10] = {0};
    uint8_t length = 0;

    return command(
        UNI_CMD_PIN_MODE,
        payload,
        2,
        response,
        length
    );
}

bool UniHub::digitalWrite(uint8_t pin, bool value) {
    if (pin > 7) {
        return false;
    }

    uint8_t payload[2] = {
        pin,
        (uint8_t)(value ? 1 : 0)
    };

    uint8_t response[10] = {0};
    uint8_t length = 0;

    return command(
        UNI_CMD_GPIO_WRITE,
        payload,
        2,
        response,
        length
    );
}

int UniHub::digitalRead(uint8_t pin) {
    if (pin > 7) {
        return -1;
    }

    uint8_t response[10] = {0};
    uint8_t length = 0;

    if (!command(
            UNI_CMD_GPIO_READ,
            &pin,
            1,
            response,
            length
        ) || length < 1) {
        return -1;
    }

    return response[1] ? HIGH : LOW;
}

int UniHub::analogRead(uint8_t pin) {
    if (pin > 4) {
        return -1;
    }

    uint8_t response[10] = {0};
    uint8_t length = 0;

    if (!command(
            UNI_CMD_ADC_READ,
            &pin,
            1,
            response,
            length
        ) || length < 2) {
        return -1;
    }

    return ((uint16_t)response[1] << 8) | response[2];
}


bool UniHub::analogWrite(uint8_t pin, uint8_t value)
{
    if (pin != P11 &&
        pin != P13 &&
        pin != P14 &&
        pin != P15 &&
        pin != P12)
    {
        return false;
    }

    uint8_t payload[2] = {
        pin,
        value
    };

    uint8_t response[10] = {0};
    uint8_t length = 0;

    return command(
        UNI_CMD_PWM_WRITE,
        payload,
        2,
        response,
        length
    );
}

