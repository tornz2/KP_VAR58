#include "event.h"

#include <locale.h>
#include <stdio.h>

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