/*
 * Лабораторна робота №7, Варіант 1: Датчики метеорологічного комплексу
 * task2.c - зчитування, фільтрація та аналіз бінарної бази
 * Завдання: вивести всі датчики з вологістю > 80% та
 *           знайти сенсор із мінімальною температурою.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define DB_FILE        "database.bin"
#define LOCATION_LEN   32
#define HUMIDITY_LIMIT 80.0f

typedef struct {
    uint32_t id;
    float    temperature;
    float    humidity;
    char     location[LOCATION_LEN];
    uint8_t  is_active;
} WeatherSensor;

static void print_header(void)
{
    printf("+------+--------------------------+--------+--------+--------+\n");
    printf("| ID   | Локація                  | T, °C  | Волог%% | Актив. |\n");
    printf("+------+--------------------------+--------+--------+--------+\n");
}

static void print_row(const WeatherSensor *s)
{
    printf("| %-4u | %-24s | %6.1f | %6.1f | %s |\n",
           (unsigned)s->id, s->location, s->temperature, s->humidity,
           s->is_active ? "так   " : "ні    ");
}

int main(void)
{
    FILE *file = fopen(DB_FILE, "rb");
    if (file == NULL) {
        perror("Не вдалося відкрити файл для читання");
        return 1;
    }

    /* Визначаємо розмір файлу */
    if (fseek(file, 0, SEEK_END) != 0) {
        perror("fseek");
        fclose(file);
        return 1;
    }
    long file_size = ftell(file);
    if (file_size < 0) {
        perror("ftell");
        fclose(file);
        return 1;
    }

    size_t count = (size_t)file_size / sizeof(WeatherSensor);
    printf("Розмір файлу: %ld байт, розмір структури: %zu байт, записів: %zu\n",
           file_size, sizeof(WeatherSensor), count);

    if ((size_t)file_size % sizeof(WeatherSensor) != 0) {
        fprintf(stderr, "Попередження: розмір файлу не кратний розміру структури!\n");
    }
    if (count == 0) {
        printf("База порожня.\n");
        fclose(file);
        return 0;
    }

    WeatherSensor *sensors = malloc(count * sizeof(WeatherSensor));
    if (sensors == NULL) {
        fprintf(stderr, "Помилка виділення пам'яті\n");
        fclose(file);
        return 1;
    }

    rewind(file);
    size_t read = fread(sensors, sizeof(WeatherSensor), count, file);
    if (read != count) {
        fprintf(stderr, "Помилка читання: прочитано %zu з %zu записів\n", read, count);
        free(sensors);
        sensors = NULL;
        fclose(file);
        return 1;
    }

    /* Уся база */
    printf("\n=== Усі датчики ===\n");
    print_header();
    for (size_t i = 0; i < count; i++) {
        print_row(&sensors[i]);
    }
    printf("+------+--------------------------+--------+--------+--------+\n");

    /* Фільтр: вологість > 80% */
    printf("\n=== Датчики з вологістю > %.0f%% ===\n", HUMIDITY_LIMIT);
    print_header();
    int found = 0;
    for (size_t i = 0; i < count; i++) {
        if (sensors[i].humidity > HUMIDITY_LIMIT) {
            print_row(&sensors[i]);
            found++;
        }
    }
    printf("+------+--------------------------+--------+--------+--------+\n");
    if (found == 0) {
        printf("Таких датчиків не знайдено.\n");
    } else {
        printf("Знайдено: %d\n", found);
    }

    /* Сенсор із мінімальною температурою */
    size_t min_idx = 0;
    for (size_t i = 1; i < count; i++) {
        if (sensors[i].temperature < sensors[min_idx].temperature) {
            min_idx = i;
        }
    }
    printf("\n=== Сенсор із мінімальною температурою ===\n");
    print_header();
    print_row(&sensors[min_idx]);
    printf("+------+--------------------------+--------+--------+--------+\n");

    free(sensors);
    sensors = NULL;
    fclose(file);
    return 0;
}
