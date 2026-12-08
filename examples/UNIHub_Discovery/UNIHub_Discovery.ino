#include <UNI.h>

// В текущей тестовой прошивке STM32 задан DEVICE_ID = 0x0001.
// Если в таблице устройств библиотеки этот ID будет закреплён за UNISens,
// оставьте значение без изменений.
static const uint16_t UNISENS_DEVICE_ID = 0x0001;

UniAttachmentBus attachmentBus;
UniAttachmentManager attachmentManager(attachmentBus);
UniHub unisens(attachmentManager, UNISENS_DEVICE_ID);

void setup() {
  Serial.begin(115200);
  delay(300);

  // Отдельная шина насадок: SDA=15, SCL=14.
  // Основная шина UNI (Wire, SDA=21, SCL=22) не перенастраивается.
  if (!attachmentManager.begin(15, 14, 100000)) {
    Serial.println("Не удалось запустить I2C-шину насадок");
    return;
  }

  uint8_t found = attachmentManager.discover();
  Serial.print("Найдено насадок: ");
  Serial.println(found);

  for (uint8_t i = 0; i < found; ++i) {
    const UniAttachmentInfo* info = attachmentManager.device(i);
    if (!info) continue;

    Serial.print("Адрес: 0x"); Serial.println(info->address, HEX);
    Serial.print("Device ID: 0x"); Serial.println(info->deviceId, HEX);
    Serial.print("HW revision: "); Serial.println(info->hardwareRevision);
    Serial.print("FW: ");
    Serial.print(info->firmwareMajor);
    Serial.print('.');
    Serial.println(info->firmwareMinor);
  }

  if (unisens.begin()) {
    Serial.print("UNISens подключён по адресу 0x");
    Serial.println(unisens.address(), HEX);
  } else {
    Serial.println("Насадка с указанным Device ID не найдена");
  }
}

void loop() {
  // Пример после подключения:
  // unisens.pinMode(1, 1);        // pin 1 в режим OUTPUT
  // unisens.digitalWrite(1, true);
  // bool state = false;
  // if (unisens.digitalRead(1, state)) Serial.println(state);
  delay(1000);
}
