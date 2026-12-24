#include "event.h"

#include <stdio.h>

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