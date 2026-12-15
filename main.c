#include <stdio.h>
#include <locale.h>

#define MAX_LINE_LEN 128
#define H_MIN 0
#define H_MAX 23
#define M_MIN 0
#define M_MAX 59
#define MIN_VALUES 0
#define SAVING_AT 100
#define EVENTS_THRESHOLD 50
#define FILE_NAME "archive.txt"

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
int delete_copies(Event *buffer, int count);
void sort_events(Event *buffer, int count);
void find_events(Event *buffer, int count, int threshold);
int save_events(const char *name, Event *buffer, int count);


int main(){
    setlocale(LC_ALL, ".UTF8");

    Event buffer[SAVING_AT];
    Event item;
    char line[MAX_LINE_LEN];
    int count = 0, recorded = 0, save_count = 0, count_b = 0, deleted = 0, deleted_all = 0;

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

        if (count >= SAVING_AT) {
            printf("Набрано %d строк\n", count);
            count_b = count;
            count = delete_copies(buffer, count);
            deleted = count_b - count;
            deleted_all += deleted;
            sort_events(buffer, count);
            find_events(buffer, count, EVENTS_THRESHOLD);
            save_count += save_events(FILE_NAME, buffer, count);
            count = 0;
        }
    }

    if (count > 0) {
        printf("Ввод завершен. Свободных строк: %d. Они будут сохранены\n", count);
        count_b = count;
        count = delete_copies(buffer, count);
        deleted = count_b - count;
        deleted_all += deleted;
        sort_events(buffer, count);
        find_events(buffer, count, EVENTS_THRESHOLD);
        save_count += save_events(FILE_NAME, buffer, count);
        count = 0;
    }

    printf("Всего строк: %d\n", recorded);
    printf("Найдено копий в текущем вводе: %d\nВсего копий: %d\n", deleted, deleted_all);
    printf("Сохранено: %d\n", save_count);

    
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
        pattern.m < M_MIN || pattern.m > M_MAX || line[0] < '0' || line[0] > '9' || line[1] < '0' || 
        line[1] > '9' || line[2] != ':' || line[3] < '0' || line[3] > '9' || 
        line[4] < '0' || line[4] > '9') {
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


// Удаляет копии (Если node = events, а разница failures <= 1).
// Возвращает новое количество записей.
int delete_copies(Event *buffer, int count) {
    int variance;

    if (buffer == NULL || count <= 0) {
        return 0;
    }

    for (int i = 0; i < count; i++) {
        for (int j = i + 1; j < count; j++) {
            variance = buffer[i].failures - buffer[j].failures;
            if (variance < 0) {
                variance = -variance;
            }
            if (buffer[i].node == buffer[j].node &&
                buffer[i].events == buffer[j].events &&
                variance <= 1) {
                for (int g = j; g < count - 1; g++) {
                    buffer[g] = buffer[g + 1];
                }

                count--;
                j--;

                }
        }
    }


    return count;
}

// Сортирует записи по убыванию относительно failures
void sort_events(Event *buffer, int count) {
    Event temp;

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (buffer[j].failures < buffer[j + 1].failures) {
                temp = buffer[j];
                buffer[j] = buffer[j + 1];
                buffer[j + 1] = temp;
            }
        }
    }
}

// Выводит все event > threshold
void find_events(Event *buffer, int count, int threshold) {
    int i;
    int found = 0;

    printf("Записи events > %d:\n", threshold);
    if (buffer == NULL || count <= 0) {
        printf("  [Empty].\n");
        return;
    }

    for (i = 0; i < count; i++) {
        if (buffer[i].events > threshold) {
            printf("  %02d:%02d | node = %d | events = %d | failures = %d\n",
                buffer[i].h, buffer[i].m, buffer[i].node, buffer[i].events, buffer[i].failures);
            found = 1;
        }
    }

    if (found == 0) {
        printf("  Ничего не найдено.\n");
    }
}

// Сохраняет buffer в конец файла name
// Возвращает колличество сохраненных строк
int save_events(const char *name, Event *buffer, int count) {
    FILE *file;
    int saved = 0;

    if (name == NULL || buffer == NULL || count <= 0) {
        return 0;
    }

    file = fopen(name, "a");

    if (file == NULL) {
        printf("Не удалось открыть %s\n", name);
        return 0;
    }

    for (int i = 0; i < count; i++) {
        if (fprintf(file, "%02d:%02d %d %d %d\n", buffer[i].h, buffer[i].m, buffer[i].node, 
            buffer[i].events, buffer[i].failures) > 0) { 
                saved++;
            }
    }

    fclose(file);


    return saved;
}