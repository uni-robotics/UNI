
#include "UniLight.h"
#include "UniBoard.h"

UniLight::UniLight()
    : _pixels(
          UNI_LIGHT_NUM_PIXELS,
          UNI_LIGHT_PIN,
          NEO_GRB + NEO_KHZ800),
      _initialized(false),
      _brightnessBaseSaved(false)
{
}

bool UniLight::ensureReady()
{
    if (!_initialized)
    {
        if (uniAttachmentManager().findById(UNI_LIGHT_DEVICE_ID) < 0)
        {
            return false;
        }

        _pixels.setPin(UniBoard::pins().ports[6]);
        _pixels.begin();
        _pixels.setBrightness(UNI_LIGHT_MAX_BRIGHTNESS);
        _pixels.clear();
        _pixels.show();

        _initialized = true;
    }

    return uniAttachmentManager().findById(UNI_LIGHT_DEVICE_ID) >= 0;
}

bool UniLight::isConnected() const
{
    return uniAttachmentManager().findById(UNI_LIGHT_DEVICE_ID) >= 0;
}

UniLightRGB UniLight::convertPercentToRGB(int r, int g, int b)
{
    r = constrain(r, 0, 100);
    g = constrain(g, 0, 100);
    b = constrain(b, 0, 100);

    UniLightRGB result;

    result.r = r * UNI_LIGHT_MAX_BRIGHTNESS / 100;
    result.g = g * UNI_LIGHT_MAX_BRIGHTNESS / 100;
    result.b = b * UNI_LIGHT_MAX_BRIGHTNESS / 100;

    return result;
}

void UniLight::brightness(int value)
{
    if (!ensureReady())
        return;

    value = constrain(value, 0, 100);

    // Сохраняем исходные цвета только один раз
    if (!_brightnessBaseSaved)
    {
        for (int i = 0; i < UNI_LIGHT_NUM_PIXELS; i++)
        {
            _brightnessBase[i] = _pixels.getPixelColor(i);
        }

        _brightnessBaseSaved = true;
    }

    // Восстанавливаем исходные цвета
    for (int i = 0; i < UNI_LIGHT_NUM_PIXELS; i++)
    {
        _pixels.setPixelColor(i, _brightnessBase[i]);
    }

    // Устанавливаем новую яркость
    uint8_t pixelBrightness =
        (value * UNI_LIGHT_MAX_BRIGHTNESS) / 100;

    _pixels.setBrightness(pixelBrightness);
    _pixels.show();
}

void UniLight::all(int r, int g, int b)
{
    if (!ensureReady())
        return;

    UniLightRGB color = convertPercentToRGB(r, g, b);

    _pixels.fill(
        _pixels.Color(color.r, color.g, color.b));

    _pixels.show();
}

void UniLight::clear()
{
    if (!ensureReady())
        return;

    _pixels.clear();
    _pixels.show();
}

void UniLight::pixel(int index, int r, int g, int b)
{
    if (!ensureReady())
        return;
    if (index < 0 || index >= UNI_LIGHT_NUM_PIXELS)
        return;

    UniLightRGB color = convertPercentToRGB(r, g, b);

    _pixels.setPixelColor(
        index,
        _pixels.Color(color.r, color.g, color.b));

    _pixels.show();
}

void UniLight::setColumn(int column, uint32_t color)
{
    if (column < 0 || column >= UNI_LIGHT_COLUMNS)
        return;

    int index = column * UNI_LIGHT_LEDS_PER_COLUMN;

    for (int i = 0; i < UNI_LIGHT_LEDS_PER_COLUMN; i++)
    {
        _pixels.setPixelColor(index + i, color);
    }
}

void UniLight::clearColumnInternal(int column)
{
    if (column < 0 || column >= UNI_LIGHT_COLUMNS)
        return;

    int index = column * UNI_LIGHT_LEDS_PER_COLUMN;

    for (int i = 0; i < UNI_LIGHT_LEDS_PER_COLUMN; i++)
    {
        _pixels.setPixelColor(index + i, 0);
    }
}

void UniLight::column(int column, int r, int g, int b)
{
    if (!ensureReady())
        return;
    if (column < 0 || column >= UNI_LIGHT_COLUMNS)
        return;

    UniLightRGB color = convertPercentToRGB(r, g, b);

    setColumn(
        column,
        _pixels.Color(color.r, color.g, color.b));

    _pixels.show();
}

void UniLight::columnClear(int column)
{
    if (!ensureReady())
        return;

    clearColumnInternal(column);
    _pixels.show();
}

void UniLight::setColumnBrightnessInternal(
    int column,
    int r,
    int g,
    int b,
    int value)
{

    if (column < 0 || column >= UNI_LIGHT_COLUMNS)
        return;

    value = constrain(value, 0, 100);

    int index = column * UNI_LIGHT_LEDS_PER_COLUMN;

    r = constrain(r, 0, 100) * UNI_LIGHT_MAX_BRIGHTNESS / 100;
    g = constrain(g, 0, 100) * UNI_LIGHT_MAX_BRIGHTNESS / 100;
    b = constrain(b, 0, 100) * UNI_LIGHT_MAX_BRIGHTNESS / 100;

    r = r * value / 100;
    g = g * value / 100;
    b = b * value / 100;

    uint32_t color = _pixels.Color(r, g, b);

    for (int i = 0; i < UNI_LIGHT_LEDS_PER_COLUMN; i++)
    {
        _pixels.setPixelColor(index + i, color);
    }
}

void UniLight::columnBrightness(
    int column,
    int r,
    int g,
    int b,
    int value)
{

    if (!ensureReady())
        return;

    setColumnBrightnessInternal(column, r, g, b, value);
    _pixels.show();
}

void UniLight::rainbow(int speed, int duration)
{
    if (!ensureReady())
        return;

    speed = constrain(speed, 0, 100);

    int delayTime = 50 - (speed * 49 / 100);

    unsigned long startTime = millis();
    uint16_t firstPixelHue = 0;

    _pixels.clear();

    while (millis() - startTime < (unsigned long)duration)
    {
        for (int column = 0; column < UNI_LIGHT_COLUMNS; column++)
        {
            uint16_t pixelHue =
                firstPixelHue +
                (column * 65536L / UNI_LIGHT_COLUMNS);

            uint32_t color = _pixels.ColorHSV(
                pixelHue,
                255,
                UNI_LIGHT_MAX_BRIGHTNESS);

            setColumn(column, color);
        }

        _pixels.show();
        delay(delayTime);

        firstPixelHue += 256;
    }

    _pixels.clear();
    _pixels.show();
}

void UniLight::running(int r, int g, int b, int duration)
{
    if (!ensureReady())
        return;

    UniLightRGB color = convertPercentToRGB(r, g, b);

    uint32_t pixelColor =
        _pixels.Color(color.r, color.g, color.b);

    int delayTime = max(1, duration / UNI_LIGHT_COLUMNS);

    for (int column = 0; column < UNI_LIGHT_COLUMNS; column++)
    {
        _pixels.clear();

        setColumn(column, pixelColor);

        _pixels.show();
        delay(delayTime);
    }
}

void UniLight::breathing(int r, int g, int b, int duration)
{
    if (!ensureReady())
        return;

    const int STEPS = 51;
    int delayTime = max(1, duration / (STEPS * 2));

    r = constrain(r, 0, 100);
    g = constrain(g, 0, 100);
    b = constrain(b, 0, 100);

    for (int value = 0; value <= 100; value += 2)
    {
        UniLightRGB color = convertPercentToRGB(
            r * value / 100,
            g * value / 100,
            b * value / 100);

        _pixels.fill(
            _pixels.Color(color.r, color.g, color.b));

        _pixels.show();
        delay(delayTime);
    }

    for (int value = 100; value >= 0; value -= 2)
    {
        UniLightRGB color = convertPercentToRGB(
            r * value / 100,
            g * value / 100,
            b * value / 100);

        _pixels.fill(
            _pixels.Color(color.r, color.g, color.b));

        _pixels.show();
        delay(delayTime);
    }
}

void UniLight::fill(int r, int g, int b, int duration)
{
    if (!ensureReady())
        return;

    UniLightRGB color = convertPercentToRGB(r, g, b);

    uint32_t pixelColor =
        _pixels.Color(color.r, color.g, color.b);

    int totalSteps = UNI_LIGHT_COLUMNS * 2;
    int delayTime = max(1, duration / totalSteps);

    _pixels.clear();

    for (int column = 0; column < UNI_LIGHT_COLUMNS; column++)
    {
        setColumn(column, pixelColor);
        _pixels.show();
        delay(delayTime);
    }

    for (int column = 0; column < UNI_LIGHT_COLUMNS; column++)
    {
        clearColumnInternal(column);
        _pixels.show();
        delay(delayTime);
    }
}

void UniLight::sparkle(
    int r,
    int g,
    int b,
    int duration,
    int count)
{

    if (!ensureReady())
        return;
    if (count <= 0)
        return;

    UniLightRGB color = convertPercentToRGB(r, g, b);

    uint32_t pixelColor =
        _pixels.Color(color.r, color.g, color.b);

    int delayTime = max(1, duration / count);

    _pixels.clear();
    _pixels.show();

    for (int i = 0; i < count; i++)
    {
        int randomColumn = random(UNI_LIGHT_COLUMNS);

        setColumn(randomColumn, pixelColor);

        _pixels.show();
        delay(delayTime);

        clearColumnInternal(randomColumn);

        _pixels.show();
    }
}

void UniLight::rotating(
    int r,
    int g,
    int b,
    int duration,
    int segmentLength,
    int rotations)
{

    if (!ensureReady())
        return;

    segmentLength = constrain(segmentLength, 1, UNI_LIGHT_COLUMNS);
    rotations = max(rotations, 1);

    UniLightRGB color = convertPercentToRGB(r, g, b);

    uint32_t pixelColor =
        _pixels.Color(color.r, color.g, color.b);

    int totalSteps = rotations * UNI_LIGHT_COLUMNS;
    int delayTime = max(1, duration / totalSteps);

    for (int rotation = 0; rotation < rotations; rotation++)
    {
        for (int startColumn = 0;
             startColumn < UNI_LIGHT_COLUMNS;
             startColumn++)
        {

            _pixels.clear();

            for (int i = 0; i < segmentLength; i++)
            {
                int column =
                    (startColumn + i) % UNI_LIGHT_COLUMNS;

                setColumn(column, pixelColor);
            }

            _pixels.show();
            delay(delayTime);
        }
    }
}

void UniLight::ring(int ring, int r, int g, int b)
{
    if (!ensureReady())
        return;
    if (ring < 0 || ring >= UNI_LIGHT_RINGS)
        return;

    UniLightRGB color = convertPercentToRGB(r, g, b);

    uint32_t pixelColor =
        _pixels.Color(color.r, color.g, color.b);

    for (int column = 0; column < UNI_LIGHT_COLUMNS; column++)
    {
        int index = column * UNI_LIGHT_RINGS + ring;
        _pixels.setPixelColor(index, pixelColor);
    }

    _pixels.show();
}

void UniLight::ringClear(int ring)
{
    if (!ensureReady())
        return;
    if (ring < 0 || ring >= UNI_LIGHT_RINGS)
        return;

    for (int column = 0; column < UNI_LIGHT_COLUMNS; column++)
    {
        int index = column * UNI_LIGHT_RINGS + ring;
        _pixels.setPixelColor(index, 0);
    }

    _pixels.show();
}

void UniLight::loading(
    int r,
    int g,
    int b,
    int duration,
    int rotations)
{

    if (!ensureReady())
        return;

    rotations = constrain(rotations, 1, 10);

    const int tail[] = {
        100, 65, 40, 25, 15, 8, 4};

    const int TAIL_LENGTH =
        sizeof(tail) / sizeof(tail[0]);

    int totalSteps = UNI_LIGHT_COLUMNS * rotations;
    int delayTime = max(1, duration / totalSteps);

    for (int step = 0; step < totalSteps; step++)
    {
        int currentColumn = step % UNI_LIGHT_COLUMNS;

        _pixels.clear();

        for (int i = 0; i < TAIL_LENGTH; i++)
        {
            int column =
                (currentColumn - i + UNI_LIGHT_COLUMNS) % UNI_LIGHT_COLUMNS;

            setColumnBrightnessInternal(
                column,
                r,
                g,
                b,
                tail[i]);
        }

        _pixels.show();
        delay(delayTime);
    }

    _pixels.clear();
    _pixels.show();
}

// -----------------------------------------------------------------------------
// Графические символы для круглой матрицы 24 x 3.
// column 0 находится сверху; номера столбцов увеличиваются против часовой стрелки.
// ring 0 — внутреннее кольцо, ring 2 — внешнее кольцо.
// -----------------------------------------------------------------------------

void UniLight::drawArrowAt(int tipColumn, int r, int g, int b)
{
    UniLightRGB color = convertPercentToRGB(r, g, b);
    uint32_t pixelColor = _pixels.Color(color.r, color.g, color.b);

    _pixels.clear();

    // Стрелка: 3 ряда по радиусу и 5 колонок по окружности.
    // 0 0 1 0 0
    // 0 1 1 1 0
    // 1 1 1 1 1

    const uint8_t arrow[3][5] = {
        {1, 1, 1, 1, 1},
        {0, 1, 1, 1, 0},
        {0, 0, 1, 0, 0}};

    for (int ring = 0; ring < 3; ring++)
    {
        for (int offset = -2; offset <= 2; offset++)
        {
            if (arrow[ring][offset + 2])
            {
                int column = (tipColumn + offset + UNI_LIGHT_COLUMNS) % UNI_LIGHT_COLUMNS;
                int index = column * UNI_LIGHT_RINGS + ring;
                _pixels.setPixelColor(index, pixelColor);
            }
        }
    }
    _pixels.show();
}

void UniLight::arrowUp(int r, int g, int b)
{
    if (!ensureReady())
        return;
    drawArrowAt(6, r, g, b);
}

void UniLight::arrowDown(int r, int g, int b)
{
    if (!ensureReady())
        return;
    drawArrowAt(18, r, g, b);
}

void UniLight::arrowRight(int r, int g, int b)
{
    if (!ensureReady())
        return;
    drawArrowAt(0, r, g, b);
}

void UniLight::arrowLeft(int r, int g, int b)
{
    if (!ensureReady())
        return;
    drawArrowAt(12, r, g, b);
}

void UniLight::smile(int r, int g, int b)
{
    if (!ensureReady())
        return;

    UniLightRGB color = convertPercentToRGB(r, g, b);
    uint32_t c = _pixels.Color(color.r, color.g, color.b);
    _pixels.clear();

    // Глаза: два светодиода среднего кольца.
    _pixels.setPixelColor(3 * UNI_LIGHT_RINGS + 1, c);
    _pixels.setPixelColor(9 * UNI_LIGHT_RINGS + 1, c);

    // Улыбка в нижней части лица.
    const int mouthColumns[] = {
        14, 15, 16, 17, 18, 19, 20, 21, 22};

    const int mouthRings[] = {
        0, 0, 0, 0, 0, 0, 0, 0, 0};

    for (int i = 0; i < 9; i++)
    {
        _pixels.setPixelColor(
            mouthColumns[i] * UNI_LIGHT_RINGS + mouthRings[i], c);
    }

    _pixels.show();
}


void UniLight::sector(int number, int r, int g, int b)
{
    if (!ensureReady())
        return;

    if (number < 1 || number > 4)
        return;

    UniLightRGB color = convertPercentToRGB(r, g, b);
    uint32_t c = _pixels.Color(color.r, color.g, color.b);

    // Центры секторов: верх, лево, низ, право.
    const int sectorCenters[] = {6, 12, 18, 0};

    int centerColumn = sectorCenters[number - 1];

    for (int offset = -2; offset <= 2; offset++)
    {
        int columnIndex =
            (centerColumn + offset + UNI_LIGHT_COLUMNS) % UNI_LIGHT_COLUMNS;

        setColumn(columnIndex, c);
    }

    _pixels.show();
}



void UniLight::sectors(int count, int r, int g, int b)
{
    if (!ensureReady())
        return;

    count = constrain(count, 0, 4);
    _pixels.clear();

    UniLightRGB color = convertPercentToRGB(r, g, b);
    uint32_t c = _pixels.Color(color.r, color.g, color.b);

    const int sectorCenters[] = {6, 12, 18, 0};

    for (int sectorNumber = 1; sectorNumber <= count; sectorNumber++)
    {
        int centerColumn = sectorCenters[sectorNumber - 1];

        for (int offset = -2; offset <= 2; offset++)
        {
            int columnIndex =
                (centerColumn + offset + UNI_LIGHT_COLUMNS) % UNI_LIGHT_COLUMNS;

            setColumn(columnIndex, c);
        }
    }

    _pixels.show();
}


void UniLight::clock(int hours, int minutes, int r, int g, int b)
{
    if (!ensureReady())
        return;

    hours = ((hours % 12) + 12) % 12;
    minutes = constrain(minutes, 0, 59);

    UniLightRGB color = convertPercentToRGB(r, g, b);
    uint32_t c = _pixels.Color(color.r, color.g, color.b);
    _pixels.clear();

    // Циферблат: метки каждые 5 минут на внешнем кольце.
    for (int mark = 0; mark < 12; mark++)
    {
        int columnIndex = (mark * 2) % UNI_LIGHT_COLUMNS;
        _pixels.setPixelColor(columnIndex * UNI_LIGHT_RINGS + 2, c);
    }

    // Минутная стрелка — от внутреннего кольца к внешнему.
    int minuteColumn = (UNI_LIGHT_COLUMNS -
                        (minutes * UNI_LIGHT_COLUMNS + 30) / 60) %
                       UNI_LIGHT_COLUMNS;
    for (int ringIndex = 0; ringIndex < UNI_LIGHT_RINGS; ringIndex++)
    {
        _pixels.setPixelColor(minuteColumn * UNI_LIGHT_RINGS + ringIndex, c);
    }

    // Часовая стрелка короче минутной.
    int hourColumn = (UNI_LIGHT_COLUMNS - (hours * 2 + minutes / 30)) % UNI_LIGHT_COLUMNS;
    _pixels.setPixelColor(hourColumn * UNI_LIGHT_RINGS + 0, c);
    _pixels.setPixelColor(hourColumn * UNI_LIGHT_RINGS + 1, c);

    _pixels.show();
}

void UniLight::stopwatchStart()
{
    if (!ensureReady())
        return;
    if (_stopwatchRunning)
        return;

    _stopwatchStartedAt = millis();
    _stopwatchRunning = true;
}

void UniLight::stopwatchStop()
{
    if (!ensureReady())
        return;
    if (!_stopwatchRunning)
        return;

    _stopwatchElapsed += (unsigned long)(millis() - _stopwatchStartedAt);
    _stopwatchRunning = false;
}

void UniLight::stopwatchReset()
{
    if (!ensureReady())
        return;

    _stopwatchElapsed = 0;
    if (_stopwatchRunning)
    {
        _stopwatchStartedAt = millis();
    }
    _pixels.clear();
    _pixels.show();
}

unsigned long UniLight::stopwatchElapsed() const
{
    if (_stopwatchRunning)
    {
        return _stopwatchElapsed + (unsigned long)(millis() - _stopwatchStartedAt);
    }
    return _stopwatchElapsed;
}

void UniLight::stopwatchDisplay(int r, int g, int b)
{
    if (!ensureReady())
        return;

    unsigned long elapsedSeconds = stopwatchElapsed() / 1000UL;
    unsigned long seconds = elapsedSeconds % 60UL;
    unsigned long minutes = (elapsedSeconds / 60UL) % 60UL;
    unsigned long hours = (elapsedSeconds / 3600UL) % 24UL;

    UniLightRGB color = convertPercentToRGB(r, g, b);
    uint32_t c = _pixels.Color(color.r, color.g, color.b);
    _pixels.clear();

    // Внешнее кольцо — секунды, среднее — минуты, внутреннее — часы.
    int secondCount = (int)(seconds * UNI_LIGHT_COLUMNS / 60UL);
    int minuteCount = (int)(minutes * UNI_LIGHT_COLUMNS / 60UL);
    int hourCount = (int)(hours * UNI_LIGHT_COLUMNS / 24UL);

    for (int i = 0; i < secondCount; i++)
    {
        int columnIndex = (24 - i) % UNI_LIGHT_COLUMNS;
        _pixels.setPixelColor(columnIndex * UNI_LIGHT_RINGS + 2, c);
    }
    for (int i = 0; i < minuteCount; i++)
    {
        int columnIndex = (24 - i) % UNI_LIGHT_COLUMNS;
        _pixels.setPixelColor(columnIndex * UNI_LIGHT_RINGS + 1, c);
    }
    for (int i = 0; i < hourCount; i++)
    {
        int columnIndex = (24 - i) % UNI_LIGHT_COLUMNS;
        _pixels.setPixelColor(columnIndex * UNI_LIGHT_RINGS, c);
    }

    _pixels.show();
}
