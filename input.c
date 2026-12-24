#include "event.h"

#include <stdio.h>
#include <string.h>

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