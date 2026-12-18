#include <UNI.h>

UniBase robot;
UniLight light;

void setup() {
  Serial.begin(115200);
  Serial.println();
  Serial.println("===== UNILIGHT TEST =====");

  // Инициализация UNI и автоматическое обнаружение насадок
  robot.begin();

  if (!light.isConnected()) {
    Serial.println("UNILight NOT FOUND!");
    while (true) {
      delay(1000);
    }
  }

  Serial.println("UNILight FOUND!");
  Serial.println("Starting tests...");

  delay(1000);
}

void loop() {
  // 1. Все светодиоды — красный
  Serial.println("1. ALL RED");
  light.all(100, 0, 0);
  delay(1500);
  light.clear();
  delay(500);

  // 2. Один светодиод
  Serial.println("2. SINGLE PIXEL");
  light.pixel(0, 100, 0, 0);
  light.pixel(35, 0, 100, 0);
  light.pixel(71, 0, 0, 100);
  delay(1500);
  light.clear();
  delay(500);

  // 3. Отдельный столбец
  Serial.println("3. COLUMN");
  light.column(0, 100, 0, 0);
  light.column(12, 0, 100, 0);
  light.column(23, 0, 0, 100);
  delay(1500);
  light.clear();
  delay(500);

  // 4. Яркость столбца
  Serial.println("4. COLUMN BRIGHTNESS");
  light.columnBrightness(5, 100, 0, 0, 25);
  light.columnBrightness(10, 0, 100, 0, 50);
  light.columnBrightness(15, 0, 0, 100, 100);
  delay(1500);
  light.clear();
  delay(500);

  // 5. Регулировка общей яркости
  Serial.println("5. BRIGHTNESS");
  light.brightness(10);
  light.all(100, 100, 100);
  delay(1000);

  light.brightness(50);
  delay(1000);

  light.brightness(100);
  delay(1000);

  light.clear();
  light.brightness(100);
  delay(500);

  // 6. Радуга
  Serial.println("6. RAINBOW");
  light.rainbow(100, 3000);
  delay(500);

  // 7. Бегущий столбец
  Serial.println("7. RUNNING");
  light.running(100, 100, 0, 3000);
  light.clear();
  delay(500);

  // 8. Дыхание
  Serial.println("8. BREATHING");
  light.breathing(100, 0, 0, 3000);
  light.clear();
  delay(500);

  // 9. Заполнение и очистка
  Serial.println("9. FILL");
  light.fill(0, 100, 0, 3000);
  light.clear();
  delay(500);

  // 10. Искры
  Serial.println("10. SPARKLE");
  light.sparkle(100, 100, 100, 3000, 20);
  light.clear();
  delay(500);

  // 11. Вращающийся сегмент
  Serial.println("11. ROTATING");
  light.rotating(100, 0, 100, 3000, 3, 3);
  light.clear();
  delay(500);

  // 12. Кольцо 0
  Serial.println("12. RING 0");
  light.ring(0, 0, 100, 100);
  delay(1000);

  // 13. Кольцо 1
  Serial.println("13. RING 1");
  light.ring(1, 100, 0, 100);
  delay(1000);

  // 14. Кольцо 2
  Serial.println("14. RING 2");
  light.ring(2, 100, 100, 0);
  delay(1000);

  // 15. Очистка колец
  Serial.println("15. RING CLEAR");
  light.ringClear(0);
  delay(500);

  light.ringClear(1);
  delay(500);

  light.ringClear(2);
  delay(500);

  // 16. Загрузка
  Serial.println("16. LOADING");
  light.loading(100, 100, 100, 3000, 3);
  light.clear();
  delay(500);

  // 17. Стрелка вверх
  Serial.println("17. ARROW UP");
  light.arrowUp(100, 0, 0);
  delay(1500);
  light.clear();
  delay(500);

  // 18. Стрелка вниз
  Serial.println("18. ARROW DOWN");
  light.arrowDown(0, 100, 0);
  delay(1500);
  light.clear();
  delay(500);

  // 19. Стрелка влево
  Serial.println("19. ARROW LEFT");
  light.arrowLeft(0, 0, 100);
  delay(1500);
  light.clear();
  delay(500);

  // 20. Стрелка вправо
  Serial.println("20. ARROW RIGHT");
  light.arrowRight(100, 100, 0);
  delay(1500);
  light.clear();
  delay(500);

  // 21. Улыбающийся смайлик
  Serial.println("21. SMILE");
  light.smile(0, 100, 0);
  delay(2000);
  light.clear();
  delay(500);

  // 22. Верхний сектор
  Serial.println("25. SECTOR 1");
  light.sector(1, 100, 0, 0);
  delay(1500);
  light.clear();
  delay(500);

  // 23. Левый сектор
  Serial.println("26. SECTOR 2");
  light.sector(2, 0, 100, 0);
  delay(1500);
  light.clear();
  delay(500);

  // 24. Нижний сектор
  Serial.println("27. SECTOR 3");
  light.sector(3, 0, 0, 100);
  delay(1500);
  light.clear();
  delay(500);

  // 25. Правый сектор
  Serial.println("28. SECTOR 4");
  light.sector(4, 100, 100, 0);
  delay(1500);
  light.clear();
  delay(500);

  // 26. Три сектора одновременно
  Serial.println("29. THREE SECTORS");
  light.sectors(3, 100, 0, 100);
  delay(2000);
  light.clear();
  delay(500);

  Serial.println("===== ALL TESTS COMPLETED =====");

  delay(3000);
}