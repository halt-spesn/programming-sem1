/*
 * Лабораторна робота №7, Варіант 1: Датчики метеорологічного комплексу
 * task3.c - пряма модифікація запису на носії через fseek()
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define DB_FILE      "database.bin"
#define LOCATION_LEN 32

typedef struct {
    uint32_t id;
    float    temperature;
    float    humidity;
    char     location[LOCATION_LEN];
    uint8_t  is_active;
} WeatherSensor;

static void print_sensor(const WeatherSensor *s)
{
    printf("  ID:          %u\n", (unsigned)s->id);
    printf("  Локація:     %s\n", s->location);
    printf("  Температура: %.1f °C\n", s->temperature);
    printf("  Вологість:   %.1f %%\n", s->humidity);
    printf("  Активний:    %s\n", s->is_active ? "так" : "ні");
}

/* Читає рядок із stdin; повертає 0 при помилці/EOF */
static int read_line(const char *prompt, char *buf, size_t size)
{
    printf("%s", prompt);
    if (fgets(buf, (int)size, stdin) == NULL) {
        return 0;
    }
    buf[strcspn(buf, "\r\n")] = '\0';
    return 1;
}

int main(void)
{
    FILE *file = fopen(DB_FILE, "rb+");
    if (file == NULL) {
        perror("Не вдалося відкрити файл у режимі rb+");
        return 1;
    }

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
    long count = file_size / (long)sizeof(WeatherSensor);
    if (count == 0) {
        printf("База порожня.\n");
        fclose(file);
        return 0;
    }

    char line[128];
    long index;
    printf("У базі %ld записів (індекси 0..%ld)\n", count, count - 1);
    if (!read_line("Введіть індекс запису для зміни: ", line, sizeof(line)) ||
        sscanf(line, "%ld", &index) != 1) {
        fprintf(stderr, "Некоректне введення\n");
        fclose(file);
        return 1;
    }
    if (index < 0 || index >= count) {
        fprintf(stderr, "Індекс поза межами файлу (0..%ld)\n", count - 1);
        fclose(file);
        return 1;
    }

    long offset = index * (long)sizeof(WeatherSensor);

    /* Читання старого запису */
    WeatherSensor sensor;
    if (fseek(file, offset, SEEK_SET) != 0) {
        perror("fseek");
        fclose(file);
        return 1;
    }
    if (fread(&sensor, sizeof(WeatherSensor), 1, file) != 1) {
        fprintf(stderr, "Помилка читання запису\n");
        fclose(file);
        return 1;
    }
    printf("\nПоточний запис №%ld (зміщення %ld байт):\n", index, offset);
    print_sensor(&sensor);

    /* Введення нових значень */
    WeatherSensor updated;
    memset(&updated, 0, sizeof(updated));
    updated.id = sensor.id; /* ID залишаємо незмінним */

    unsigned active_in;
    printf("\nВведіть нові значення (ID %u не змінюється):\n", (unsigned)sensor.id);
    if (!read_line("  Локація (до 31 символу): ", line, sizeof(line))) {
        fprintf(stderr, "Некоректне введення\n");
        fclose(file);
        return 1;
    }
    strncpy(updated.location, line, LOCATION_LEN - 1);

    if (!read_line("  Температура, °C: ", line, sizeof(line)) ||
        sscanf(line, "%f", &updated.temperature) != 1) {
        fprintf(stderr, "Некоректна температура\n");
        fclose(file);
        return 1;
    }
    if (!read_line("  Вологість, %: ", line, sizeof(line)) ||
        sscanf(line, "%f", &updated.humidity) != 1) {
        fprintf(stderr, "Некоректна вологість\n");
        fclose(file);
        return 1;
    }
    if (!read_line("  Активний (1 - так, 0 - ні): ", line, sizeof(line)) ||
        sscanf(line, "%u", &active_in) != 1) {
        fprintf(stderr, "Некоректний прапорець\n");
        fclose(file);
        return 1;
    }
    updated.is_active = active_in ? 1 : 0;

    /* Запис поверх старих даних */
    if (fseek(file, offset, SEEK_SET) != 0) {
        perror("fseek");
        fclose(file);
        return 1;
    }
    if (fwrite(&updated, sizeof(WeatherSensor), 1, file) != 1) {
        fprintf(stderr, "Помилка запису запису\n");
        fclose(file);
        return 1;
    }

    fclose(file);
    printf("\nЗапис №%ld успішно оновлено. Запустіть ./task2 для перевірки.\n", index);
    return 0;
}
