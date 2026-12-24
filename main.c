#include <stdio.h>
#include <string.h>
#include <locale.h>

#define MAX_LINE_LEN 128
#define H_MIN 0
#define H_MAX 23
#define M_MIN 0
#define M_MAX 59
#define MIN_VALUES 0
#define SAVING_AT 100
#define EVENTS_THRESHOLD 50
#define E 1
#define DEFAULT_INPUT_FILE "input.txt"
#define ARCHIVE_FILE "archive.txt"

// Структура для хранения 1 события системы контроля доступа
typedef struct {
    int h;
    int m;
    int node;
    int events;
    int failures;
} Event;

// Объявление существующих функций
Event parsing_event(const char *line);
int delete_copies(const Event *buffer, int buffer_count, Event *new_buffer, int e);
void sort_events(Event *buffer, int count);
int find_events(const Event *buffer, int count, int threshold, Event *found, int max_found);
int save_events(const char *name, const Event *buffer, int count);
void buffer_processing(const Event *buffer, int count, const char *file_name, int threshold, int e,
    int *deleted, int *saved);
void manual_input(Event *buffer, int *count, int *recorded, const char *archive_file_name, int *save_count,
    int *deleted, int *deleted_all);
void auto_input(int choice, Event *buffer, int *count, int *recorded, const char *archive_file_name,
    int *save_count, int *deleted, int *deleted_all);

int main(void){
    setlocale(LC_ALL, ".UTF8");

    Event buffer[SAVING_AT];
    char line[MAX_LINE_LEN];
    int count = 0;
    int recorded = 0;
    int save_count = 0;
    int deleted = 0;
    int deleted_all = 0;

    printf("Система контроля доступа (вариант 58).\nВведите номер действия:");

    while (1 == 1){
        printf("\n1 - Ввод через терминал\n");
        printf("2 - Данные из файла %s\n", DEFAULT_INPUT_FILE);
        printf("3 - Данные из другого файла (ВВод дальше)\n");
        printf("Пустая строка - выход\n");

        if (fgets(line, MAX_LINE_LEN, stdin) == NULL){
            break;
        }
        if (line[0] == '\n' || line[0] == '\r'){
            break;
        }

        int choice = 0;
        sscanf(line, "%d", &choice);

        switch (choice){
            case 1:
                manual_input(buffer, &count, &recorded, ARCHIVE_FILE, &save_count, &deleted, &deleted_all);
                break;
            case 2:
            case 3:
                auto_input(choice, buffer, &count, &recorded, ARCHIVE_FILE, &save_count, &deleted, &deleted_all);
                break;
            default:
                printf("Неправильный ввод.\n");
                break;
        }
    }

    if (count > 0){
        int saved = 0;
        printf("Ввод завершен. Свободных строк: %d. Они будут сохранены\n", count);
        buffer_processing(buffer, count, ARCHIVE_FILE, EVENTS_THRESHOLD, E, &deleted, &saved);
        if (saved < 0){
            printf("Не удалось открыть %s\n", ARCHIVE_FILE);
        } else {
            save_count += saved;
        }
        deleted_all += deleted;
        count = 0;
    } else {
        deleted = 0;
    }

    printf("Всего строк: %d\n", recorded);
    printf("Найдено копий в текущем вводе: %d\nВсего копий: %d\n", deleted, deleted_all);
    printf("Сохранено: %d\n", save_count);

    return 0;
}

// Функция для заполения buffer через терминал (ручной ввод)
void manual_input(Event *buffer, int *count, int *recorded,
    const char *archive_file_name, int *save_count, int *deleted, int *deleted_all){
    char line[MAX_LINE_LEN];
    Event item;

    printf("Введите строку: HH:MM node events failures. Пустая строка - выход\n");

    while (fgets(line, MAX_LINE_LEN, stdin) != NULL){
        if (line[0] == '\n' || line[0] == '\r'){
            break;
        }

        item = parsing_event(line);

        if (item.h < 0 || item.m < 0){
            printf("Дата записывается в формате HH:MM, " 
                "также дата не может быть отрицательной и должна лежать в 24-часовом формате (Например 12:01)\n");
        }
        if (item.node < 0 || item.events < 0 || item.failures < 0){
            printf("Node, Events, Failures не могут быть отрицательными "
                "и их количество всегда 3 (Например 12 9 58)\n");
        }
        if (item.h >= 0 && item.m >= 0 && item.node >= 0 && item.events >= 0 && item.failures >= 0){
            buffer[*count] = item;
            (*count)++;
            (*recorded)++;
            printf("Введите строку: HH:MM node events failures. Пустая строка - выход\n");
        } else {
            printf("Введите строку: HH:MM node events failures (Строго 5 элеметов). Пустая строка - выход\n");
        }

        if (*count >= SAVING_AT){
            int saved = 0;
            printf("Набрано %d строк\n", *count);
            buffer_processing(buffer, *count, archive_file_name, EVENTS_THRESHOLD, E, deleted, &saved);
            if (saved < 0){
                printf("Не удалось открыть %s\n", archive_file_name);
            } else {
                *save_count += saved;
            }
            *deleted_all += *deleted;
            *count = 0;
        }
    }
}

// Функция для заполения buffer через файл (При выборе 2 – input.txt, При выборе 3 – "Пользовательское имя")
void auto_input(int choice, Event *buffer, int *count, int *recorded, const char *archive_file_name,
    int *save_count, int *deleted, int *deleted_all){
    char data_name[MAX_LINE_LEN];
    char line[MAX_LINE_LEN];
    FILE *data;

    if (choice == 2){
        snprintf(data_name, sizeof(data_name), "%s", DEFAULT_INPUT_FILE);
    } else if (choice == 3){
        printf("Введите имя файла: ");
        fgets(data_name, sizeof(data_name), stdin);
        data_name[strcspn(data_name, "\r\n")] = '\0';
    } else {
        return;
    }

    data = fopen(data_name, "r");
    if (data == NULL){
        printf("Не удалось открыть файл %s\n", data_name);
        return;
    }

    while (fgets(line, MAX_LINE_LEN, data) != NULL){
        if (line[0] == '\n' || line[0] == '\r'){
            break;
        }

        Event item = parsing_event(line);
        if (item.h >= 0 && item.m >= 0 &&
            item.node >= 0 && item.events >= 0 && item.failures >= 0){
            buffer[*count] = item;
            (*count)++;
            (*recorded)++;
        }

        if (*count >= SAVING_AT){
            int saved = 0;
            printf("Набрано %d строк\n", *count);
            buffer_processing(buffer, *count, archive_file_name, EVENTS_THRESHOLD, E, deleted, &saved);
            if (saved < 0){
                printf("Не удалось открыть %s\n", archive_file_name);
            } else {
                *save_count += saved;
            }
            *deleted_all += *deleted;
            *count = 0;
        }
    }

    fclose(data);
}

// Обрабатывает накопленный буфер без изменения исходного массива buffer
void buffer_processing(const Event *buffer, int count, const char *file_name,
                       int threshold, int e, int *deleted, int *saved){
    Event archive_buffer[SAVING_AT];
    Event found[SAVING_AT];
    int filtered_count;
    int found_count;

    if (deleted != NULL){
        *deleted = 0;
    }
    if (saved != NULL){
        *saved = 0;
    }
    if (buffer == NULL || count <= 0){
        printf("Записи events > %d:\n  [Empty].\n", threshold);
        return;
    }

    filtered_count = delete_copies(buffer, count, archive_buffer, e);
    if (deleted != NULL){
        *deleted = count - filtered_count;
    }

    sort_events(archive_buffer, filtered_count);

    found_count = find_events(archive_buffer, filtered_count, threshold, found, SAVING_AT);
    printf("Записи events > %d:\n", threshold);
    if (found_count <= 0){
        printf("  Ничего не найдено.\n");
    } else {
        for (int i = 0; i < found_count; i++){
            printf("  %02d:%02d | node = %d | events = %d | failures = %d\n",
                   found[i].h, found[i].m, found[i].node,
                   found[i].events, found[i].failures);
        }
    }

    if (saved != NULL){
        *saved = save_events(file_name, archive_buffer, filtered_count);
    }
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

    if (line == NULL){
        return pattern;
    }

    count_of_values = sscanf(line, "%d:%d %d %d %d", &pattern.h, &pattern.m,
                           &pattern.node, &pattern.events, &pattern.failures);

    if (count_of_values != 5){
        pattern.h = -1;
        pattern.m = -1;
        pattern.node = -1;
        pattern.events = -1;
        pattern.failures = -1;
        return pattern;
    }

    if (pattern.h < H_MIN || pattern.h > H_MAX ||
        pattern.m < M_MIN || pattern.m > M_MAX ||
        line[0] < '0' || line[0] > '9' ||
        line[1] < '0' || line[1] > '9' ||
        line[2] != ':' ||
        line[3] < '0' || line[3] > '9' ||
        line[4] < '0' || line[4] > '9'){
        pattern.h = -1;
        pattern.m = -1;
    }

    if (pattern.node < MIN_VALUES || pattern.events < MIN_VALUES || pattern.failures < MIN_VALUES){
        pattern.node = -1;
        pattern.events = -1;
        pattern.failures = -1;
    }

    return pattern;
}

// Копирует уникальные записи из buffer в new_buffer
int delete_copies(const Event *buffer, int buffer_count, Event *new_buffer, int e){
    int new_buffer_count = 0;

    if (buffer == NULL || new_buffer == NULL || buffer_count <= 0 || e < 0){
        return 0;
    }

    for (int i = 0; i < buffer_count; i++){
        int is_copy = 0;
        for (int j = 0; j < new_buffer_count; j++){
            int variance = new_buffer[j].failures - buffer[i].failures;
            if (variance < 0){
                variance = -variance;
            }
            if (new_buffer[j].node == buffer[i].node &&
                new_buffer[j].events == buffer[i].events &&
                variance <= e){
                is_copy = 1;
                break;
            }
        }
        if (!is_copy){
            new_buffer[new_buffer_count] = buffer[i];
            new_buffer_count++;
        }
    }

    return new_buffer_count;
}

// Сортирует записи по убыванию относительно failures
void sort_events(Event *buffer, int count){
    Event temp;

    if (buffer == NULL || count <= 1){
        return;
    }

    for (int i = 0; i < count - 1; i++){
        for (int j = 0; j < count - i - 1; j++){
            if (buffer[j].failures < buffer[j + 1].failures){
                temp = buffer[j];
                buffer[j] = buffer[j + 1];
                buffer[j + 1] = temp;
            }
        }
    }
}

// Записывает в found все events > threshold и возвращает их количество
int find_events(const Event *buffer, int count, int threshold, Event *found, int max_found){
    int found_count = 0;

    if (buffer == NULL || found == NULL || count <= 0 || max_found <= 0){
        return 0;
    }

    for (int i = 0; i < count && found_count < max_found; i++){
        if (buffer[i].events > threshold){
            found[found_count] = buffer[i];
            found_count++;
        }
    }

    return found_count;
}

// Сохраняет buffer в конец файла name; возвращает число записанных строк или -1 при ошибке открытия
int save_events(const char *name, const Event *buffer, int count){
    FILE *file;
    int saved = 0;

    if (name == NULL || buffer == NULL || count <= 0){
        return 0;
    }

    file = fopen(name, "a");
    if (file == NULL){
        return -1;
    }

    for (int i = 0; i < count; i++){
        if (fprintf(file, "%02d:%02d %d %d %d\n", buffer[i].h, buffer[i].m,
                    buffer[i].node, buffer[i].events, buffer[i].failures) > 0){
            saved++;
        }
    }

    fclose(file);
    return saved;
}