#ifndef EVENT_H
#define EVENT_H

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

// Обработка событий
Event parsing_event(const char *line);
int delete_copies(const Event *buffer, int buffer_count, Event *new_buffer, int e);
void sort_events(Event *buffer, int count);
int find_events(const Event *buffer, int count, int threshold, Event *found, int max_found);
int save_events(const char *name, const Event *buffer, int count);

// Ввод и конвейер обработки буфера
void buffer_processing(const Event *buffer, int count, const char *file_name,
                       int threshold, int e, int *deleted, int *saved);
void manual_input(Event *buffer, int *count, int *recorded,
                  const char *archive_file_name, int *save_count,
                  int *deleted, int *deleted_all);
void auto_input(int choice, Event *buffer, int *count, int *recorded,
                const char *archive_file_name, int *save_count,
                int *deleted, int *deleted_all);

#endif // EVENT_H