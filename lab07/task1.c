/*
 * Лабораторна робота №7, Варіант 1: Датчики метеорологічного комплексу
 * task1.c - проектування структури та бінарне збереження бази
 */
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

#define DB_FILE      "database.bin"
#define LOCATION_LEN 32

/*
 * Поля впорядковані за спаданням вирівнювання/розміру:
 * 4-байтові типи -> масив char -> 1-байтовий прапорець.
 * Покажчиків у структурі немає.
 */
typedef struct {
    uint32_t id;                     /* ID датчика           offset 0  */
    float    temperature;            /* температура, °C      offset 4  */
    float    humidity;               /* вологість, %         offset 8  */
    char     location[LOCATION_LEN]; /* локація              offset 12 */
    uint8_t  is_active;              /* прапорець активності offset 44 */
} WeatherSensor;                     /* + 3 байти padding наприкінці  */

static WeatherSensor make_sensor(uint32_t id, const char *location,
                                 float temp, float hum, uint8_t active)
{
    WeatherSensor s;
    memset(&s, 0, sizeof(s)); /* обнуляє і байти вирівнювання */
    s.id = id;
    strncpy(s.location, location, LOCATION_LEN - 1);
    s.temperature = temp;
    s.humidity = hum;
    s.is_active = active;
    return s;
}

int main(void)
{
    WeatherSensor sensors[] = {
        make_sensor(1001, "Kyiv-Central",    18.5f, 65.0f, 1),
        make_sensor(1002, "Lviv-Airport",    12.3f, 84.5f, 1),
        make_sensor(1003, "Odesa-Port",      21.7f, 88.2f, 1),
        make_sensor(1004, "Kharkiv-North",    5.1f, 72.4f, 0),
        make_sensor(1005, "Carpathians-Peak", -4.8f, 91.0f, 1),
        make_sensor(1006, "Zhytomyr-Park",   14.0f, 79.9f, 1),
        make_sensor(1007, "Dnipro-Bridge",   19.2f, 55.3f, 0),
    };
    size_t count = sizeof(sensors) / sizeof(sensors[0]);

    printf("sizeof(WeatherSensor) = %zu байт\n", sizeof(WeatherSensor));
    printf("Зміщення полів: id=%zu, temperature=%zu, humidity=%zu, "
           "location=%zu, is_active=%zu\n",
           offsetof(WeatherSensor, id),
           offsetof(WeatherSensor, temperature),
           offsetof(WeatherSensor, humidity),
           offsetof(WeatherSensor, location),
           offsetof(WeatherSensor, is_active));
    printf("Сума розмірів полів = %zu байт, padding = %zu байт\n",
           sizeof(uint32_t) + 2 * sizeof(float) + LOCATION_LEN + sizeof(uint8_t),
           sizeof(WeatherSensor) -
               (sizeof(uint32_t) + 2 * sizeof(float) + LOCATION_LEN + sizeof(uint8_t)));

    FILE *file = fopen(DB_FILE, "wb");
    if (file == NULL) {
        perror("Не вдалося відкрити файл для запису");
        return 1;
    }

    size_t written = fwrite(sensors, sizeof(WeatherSensor), count, file);
    if (written != count) {
        fprintf(stderr, "Помилка запису: записано %zu з %zu елементів\n",
                written, count);
        fclose(file);
        return 1;
    }

    fclose(file);
    printf("Успішно записано %zu записів у файл %s (%zu байт)\n",
           written, DB_FILE, written * sizeof(WeatherSensor));
    return 0;
}
