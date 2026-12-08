#include "UniAttachmentProtocol.h"

UniAttachmentProtocol::UniAttachmentProtocol(UniAttachmentBus& bus)
    : _bus(bus), _sequence(0) {}

uint8_t UniAttachmentProtocol::crc8(const uint8_t* data, uint8_t length) {
    uint8_t crc = 0;
    for (uint8_t i = 0; i < length; ++i) {
        crc ^= data[i];
        for (uint8_t bit = 0; bit < 8; ++bit)
            crc = (crc & 0x80) ? (uint8_t)((crc << 1) ^ 0x07) : (uint8_t)(crc << 1);
    }
    return crc;
}

// bool UniAttachmentProtocol::transact(uint8_t address, uint8_t command,
//                                      const uint8_t* payload, uint8_t payloadLength,
//                                      uint8_t* response, uint8_t& responseLength,
//                                      uint16_t timeoutMs) {
//     responseLength = 0;
//     if (!_bus.isReady() || address < 0x08 || address > 0x77 || payloadLength > 10)
//         return false;

//     uint8_t request[UNI_ATTACH_FRAME_SIZE] = {0};
//     const uint8_t seq = ++_sequence;
//     request[0] = 0xA5;
//     request[1] = 1;
//     request[2] = command;
//     request[3] = seq;
//     request[4] = payloadLength;
//     for (uint8_t i = 0; i < payloadLength; ++i) request[5 + i] = payload[i];
//     request[15] = crc8(request, 15);

//     TwoWire& wire = _bus.wire();
//     wire.beginTransmission(address);
//     size_t written = wire.write(request, UNI_ATTACH_FRAME_SIZE);
//     if (written != UNI_ATTACH_FRAME_SIZE || wire.endTransmission() != 0) return false;

//     delayMicroseconds(500);
//     const uint8_t received = (uint8_t)wire.requestFrom(address, (uint8_t)UNI_ATTACH_FRAME_SIZE);
//     if (received != UNI_ATTACH_FRAME_SIZE) {
//         while (wire.available()) wire.read();
//         return false;
//     }

//     uint8_t frame[UNI_ATTACH_FRAME_SIZE];
//     for (uint8_t i = 0; i < UNI_ATTACH_FRAME_SIZE; ++i) {
//         if (!wire.available()) return false;
//         frame[i] = (uint8_t)wire.read();
//     }

//     if (frame[0] != 0xA5 || frame[1] != 1 ||
//         frame[2] != (uint8_t)(command | 0x80) || frame[3] != seq ||
//         frame[4] > 10 || crc8(frame, 15) != frame[15] || frame[5] != 0)
//         return false;

//     responseLength = frame[4];
//     if (response) {
//         // Копируем всё поле данных (10 байт), а responseLength возвращаем
//         // отдельно. В текущей STM32-прошивке у GPIO_READ и ADC_READ длина
//         // ответа занижена на один байт, хотя данные записываются в [6] и [6..7].
//         for (uint8_t i = 0; i < 10; ++i) response[i] = frame[5 + i];
//     }
//     (void)timeoutMs; // I2C-тайм-аут задаётся реализацией Wire на ESP32.
//     return true;
// }

bool UniAttachmentProtocol::transact(
    uint8_t address,
    uint8_t command,
    const uint8_t* payload,
    uint8_t payloadLength,
    uint8_t* response,
    uint8_t& responseLength,
    uint16_t timeoutMs)
{
    responseLength = 0;

    if (!_bus.isReady()) {
        //Serial.println("ERROR: bus not ready");
        return false;
    }

    if (address < 0x08 || address > 0x77 || payloadLength > 10) {
        //Serial.println("ERROR: invalid parameters");
        return false;
    }

    uint8_t request[UNI_ATTACH_FRAME_SIZE] = {0};
    const uint8_t seq = ++_sequence;

    request[0] = 0xA5;
    request[1] = 1;
    request[2] = command;
    request[3] = seq;
    request[4] = payloadLength;

    for (uint8_t i = 0; i < payloadLength; ++i)
        request[5 + i] = payload[i];

    request[15] = crc8(request, 15);

    TwoWire& wire = _bus.wire();

    //Serial.print("TX command: 0x");
    //Serial.print(command, HEX);
    //Serial.print(" seq: ");
    //Serial.println(seq);

    wire.beginTransmission(address);

    size_t written = wire.write(request, UNI_ATTACH_FRAME_SIZE);

    //Serial.print("TX bytes written: ");
    //Serial.println(written);

    uint8_t txError = wire.endTransmission();

    //Serial.print("TX result: ");
    //Serial.println(txError);

    if (written != UNI_ATTACH_FRAME_SIZE || txError != 0) {
        //Serial.println("ERROR: TX failed");
        return false;
    }

    delay(5);

    uint8_t received = wire.requestFrom(
        address,
        (uint8_t)UNI_ATTACH_FRAME_SIZE
    );

    //Serial.print("RX bytes: ");
    //Serial.println(received);

    if (received != UNI_ATTACH_FRAME_SIZE) {
        while (wire.available()) wire.read();
        //Serial.println("ERROR: RX size");
        return false;
    }

    uint8_t frame[UNI_ATTACH_FRAME_SIZE];

    for (uint8_t i = 0; i < UNI_ATTACH_FRAME_SIZE; ++i) {
        if (!wire.available()) {
            //Serial.println("ERROR: incomplete RX");
            return false;
        }

        frame[i] = (uint8_t)wire.read();
    }

    //Serial.print("RX frame: ");
    for (uint8_t i = 0; i < UNI_ATTACH_FRAME_SIZE; ++i) {
        // if (frame[i] < 0x10) Serial.print("0");
        //Serial.print(frame[i], HEX);
        //Serial.print(" ");
    }
    //Serial.println();

    if (frame[0] != 0xA5) {
        //Serial.println("ERROR: header");
        return false;
    }

    if (frame[1] != 1) {
        //Serial.println("ERROR: version");
        return false;
    }

    if (frame[2] != (uint8_t)(command | 0x80)) {
        //Serial.println("ERROR: command");
        return false;
    }

    if (frame[3] != seq) {
        //Serial.println("ERROR: sequence");
        return false;
    }

    if (frame[4] > 10) {
        //Serial.println("ERROR: length");
        return false;
    }

    uint8_t calculatedCrc = crc8(frame, 15);

    //Serial.print("CRC calculated: 0x");
    //Serial.println(calculatedCrc, HEX);

    //Serial.print("CRC received: 0x");
    //Serial.println(frame[15], HEX);

    if (calculatedCrc != frame[15]) {
        //Serial.println("ERROR: CRC");
        return false;
    }

    if (frame[5] != 0) {
        //Serial.print("ERROR: STM32 status ");
        //Serial.println(frame[5]);
        return false;
    }

    responseLength = frame[4];

    if (response) {
        for (uint8_t i = 0; i < 10; ++i)
            response[i] = frame[5 + i];
    }

    (void)timeoutMs;

    //Serial.println("TRANSACTION OK");
    return true;
}
