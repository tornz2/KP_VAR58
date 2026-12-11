#include <stdio.h>
#include <locale.h>

#define MAX_LINE_LEN 128
#define H_MIN 0
#define H_MAX 23
#define M_MIN 0
#define M_MAX 59
#define MIN_VALUES 0
#define SAVING_AT 100

// Структура для хранения 1 события системы контроля доступа
typedef struct {
    int h;
    int m;
    int node;
    int events;
    int failures;
} Event;

// Объявление функций
Event parsing_event(const char *line);


int main(){
    setlocale(LC_ALL, ".UTF8");

    Event buffer[SAVING_AT];
    Event item;
    char line[MAX_LINE_LEN];
    int count = 0, recorded = 0;

    printf("Система контроля доступа (вариант 58).\n");
    printf("Введите строку: HH:MM node events failures. Пустая строка - выход\n");

    while (fgets(line, MAX_LINE_LEN, stdin) != NULL) {
        if (line[0] == '\n' || line[0] == '\r') {
            break;
        }

        item = parsing_event(line);

        if (item.h < 0 || item.m < 0) {
            printf("Дата записывается в формате HH:MM, "
                   "также дата не может быть отрицательной и должна лежать в 24-часовом формате (Например 12:01)\n");
        }
        if (item.node < 0 || item.events < 0 || item.failures < 0) {
            printf("Node, Events, Failures не могут быть отрицательными"
                   " и их количество всегда 3 (Например 12 9 58)\n");
        }
        if (item.h >= 0 && item.m >= 0 && item.node >= 0 && item.events >= 0 && item.failures >= 0) {
            buffer[count] = item;
            count++;
            recorded++;
            printf("Введите строку: HH:MM node events failures. Пустая строка - выход\n");
        } else {
            printf("Введите строку: HH:MM node events failures (Строго 5 элеметов). Пустая строка - выход\n");
        }
    }

    if (count >= SAVING_AT) {
            printf("Набрано %d строк", count);
            count = 0;
        }

    if (count > 0) {
        printf("Ввод завершен. Свободных строк: %d. Они будут сохранены\n", count);
        count = 0;
    }

    printf("Всего строк: %d\n", recorded);


    return 0;
}

// Функция для разбора строки
Event parsing_event(const char *line){
    Event pattern;

    int count_of_values;

    pattern.h = 0;
    pattern.m = 0;
    pattern.node = 0;
    pattern.events = 0;
    pattern.failures = 0;

    if (line == NULL) {
        return pattern;
    }

    count_of_values = sscanf(line, "%d:%d %d %d %d",
                    &pattern.h, &pattern.m, &pattern.node, &pattern.events, &pattern.failures);

    if (count_of_values != 5) {
        pattern.h = -1;
        pattern.m = -1;
        pattern.node = -1;
        pattern.events = -1;
        pattern.failures = -1;
        return pattern;
    }

    if (pattern.h < H_MIN || pattern.h > H_MAX ||
        pattern.m < M_MIN || pattern.m > M_MAX || line[0] < '0' || line[0] > '9' || line[1] < '0' || line[1] > '9' ||
        line[2] != ':' || line[3] < '0' || line[3] > '9' || line[4] < '0' || line[4] > '9') {
        pattern.h = -1;
        pattern.m = -1;
        }

    if (pattern.node < MIN_VALUES || pattern.events < MIN_VALUES || pattern.failures < MIN_VALUES) {
        pattern.node = -1;
        pattern.events = -1;
        pattern.failures = -1;
    }

    return pattern;
}