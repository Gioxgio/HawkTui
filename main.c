#include "hawk_tui.h"
#include <stdbool.h>
#include <string.h>

struct text {
    int row, col;
    char *value;
};

struct tab_group {
    int row, col;
    int count;
    char **labels;
    bool maximize;
};

#define H_LINE_CHAR "─"
#define V_SEPARATOR "│"
#define TOP_LEFT_CORNER "┌"
#define TOP_RIGHT_CORNER "┐"
#define BOTTOM_LEFT_CORNER "└"
#define BOTTOM_RIGHT_CORNER "┘"
#define T_JUNCTION_DOWN "┬"
#define T_JUNCTION_UP "┴"

// Maximum buffer size (adjust based on expected screen width/tab count)
#define MAX_LINE_BUF_SIZE 1024

void print_tab_group_optimized(HawkTui ht, struct tab_group *tg) {
    if (!tg || tg->count <= 0)
        return;

    // --- 1. Calculate Total Width ---
    size_t total_chars = 0;
    size_t label_lengths[tg->count];

    if (tg->maximize) {
        total_chars = ht_get_row(ht);
    } else {
        for (int i = 0; i < tg->count; i++) {
            label_lengths[i] = strnlen(tg->labels[i], 100);
            // (space) + label + (space)
            total_chars += label_lengths[i] + 2;
        }
        total_chars += tg->count + 1;
    }

    char *line_buffer = calloc(total_chars * 3 + 1, sizeof(char));
    if (!line_buffer) {
        perror("Failed to allocate line buffer");
        return;
    }

    // --- 2. Draw the Top Border ---
    strcpy(line_buffer, TOP_LEFT_CORNER); // Start with top-left corner
    for (int i = 0; i < tg->count; i++) {
        // label length + 2 spaces
        for (int j = 0; j < label_lengths[i] + 2; j++) {
            strcat(line_buffer, H_LINE_CHAR);
        }
        if (i < tg->count - 1) {
            strcat(line_buffer, T_JUNCTION_DOWN);
        }
    }
    strcat(line_buffer, TOP_RIGHT_CORNER);
    set_cursor(tg->row - 1, tg->col);
    printf("%s", line_buffer);

    // --- 3. Draw the Tab Labels ---
    strcpy(line_buffer, V_SEPARATOR);
    for (int i = 0; i < tg->count; i++) {
        sprintf(line_buffer + strlen(line_buffer), " %s ", tg->labels[i]);
        strcat(line_buffer, V_SEPARATOR);
    }
    set_cursor(tg->row, tg->col);
    printf("%s", line_buffer);

    // --- 4. Draw the Bottom Border ---
    strcpy(line_buffer, BOTTOM_LEFT_CORNER);
    for (int i = 0; i < tg->count; i++) {
        // label length + 2 spaces
        for (int j = 0; j < label_lengths[i] + 2; j++) {
            strcat(line_buffer, H_LINE_CHAR);
        }
        if (i < tg->count - 1) {
            strcat(line_buffer, T_JUNCTION_UP);
        }
    }
    strcat(line_buffer, BOTTOM_RIGHT_CORNER);
    set_cursor(tg->row + 1, tg->col);
    printf("%s", line_buffer);

    // --- 5. Cleanup ---
    free(line_buffer);
}

void print_text(struct text *t) {
    set_cursor(t->row, t->col);
    printf("%s", t->value);
}

void print_tab_group(struct tab_group *tg) {
    int total_lenght;

    set_cursor(tg->row, tg->col);

    total_lenght = 1;

    for (int i = 0; i < tg->count; i++) {
        printf("| %s ", tg->labels[i]);
        total_lenght += strnlen(tg->labels[i], 100) + 3;
        printf("|");
    }

    set_cursor(tg->row - 1, tg->col);
    for (int i = 0; i < total_lenght; i++) {
        printf("-");
    }
    set_cursor(tg->row + 1, tg->col);
    for (int i = 0; i < total_lenght; i++) {
        printf("-");
    }
}

int main(void) {
    HawkTui ht;
    struct text t1, t2, t3;
    struct tab_group tg1;
    int rows;

    char *names[] = {"Giorgio", "Giacomo", "Gaia"};

    // init
    ht = ht_create(STDIN_FILENO);

    t1 = (struct text){10, 10, "Giorgio"};
    t2 = (struct text){20, 20, "Giacomo"};
    t3 = (struct text){25, 30, "Gaia"};
    tg1 = (struct tab_group){5, 5, 3, names};

    rows = ht_get_row(ht);

    // body
    print_tab_group_optimized(ht, &tg1);
    print_text(&t1);
    print_text(&t2);
    print_text(&t3);
    set_cursor(rows, 1);

    // free
    ht_destroy(&ht);

    return 0;
}
