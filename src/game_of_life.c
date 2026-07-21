#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include "game_of_life.h"

int main() {
    struct Field *our_field = StartingField();
    struct Field *new_field = StartingField();

    if (our_field == NULL || new_field == NULL) {
        fprintf(stderr, "Не смогли выделить память под поле.\n");
        FreeField(our_field);
        FreeField(new_field);
        our_field = NULL;
        new_field = NULL;

        return 1;
    }

    FillOutField(our_field);

    if (freopen("/dev/tty", "r", stdin) == NULL) {
        fprintf(stderr, "Не смогли перенаправить ввод на терминал.\n");
        FreeField(our_field);
        FreeField(new_field);
        our_field = NULL;
        new_field = NULL;

        return 1;
    }

    initscr();
    cbreak();
    noecho();
    nodelay(stdscr, TRUE);
    curs_set(0);

    int speed = 100;
    int working = 1;
    while (working) {
        int curr_input = getch();
        if (curr_input == ' ') {
            working = 0;
        } else if ((curr_input == 'a' || curr_input == 'A') && speed > 10) {
            speed -= 10;
        } else if ((curr_input == 'z' || curr_input == 'Z') && speed < 1000) {
            speed += 10;
        }

        DrawField(our_field, speed);
        MakeAliveDead(our_field, new_field);
        ExchangeFields(&our_field, &new_field);
        napms(speed);
    }

    endwin();

    FreeField(our_field);
    FreeField(new_field);
    our_field = NULL;
    new_field = NULL;

    return 0;
}

struct Field* StartingField() {
    struct Field *starting_field = malloc(sizeof(struct Field));
    if (starting_field != NULL) {
        starting_field->field = MallocMatrix();
        if (starting_field->field == NULL) {
            free(starting_field);
            starting_field = NULL;
        }
    }

    return starting_field;
}

char** MallocMatrix() {
    int flag = 1;
    char **matrix = malloc(HEIGHT * sizeof(char *));
    if (matrix == NULL) {
        flag = 0;
    }

    for (int i = 0; i < HEIGHT && flag == 1; i++) {
        matrix[i] = malloc(WIDTH * sizeof(char));
        if (matrix[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(matrix[j]);
            }

            free(matrix);
            matrix = NULL;
            flag = 0;
        }
    }

    return matrix;
}

void FillOutField(struct Field *our_field) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            our_field->field[i][j] = DEAD;
        }
    }

    int y = -1, x = -1;
    while (scanf("%d %d", &y, &x) == 2) {
        if (y >= 0 && y < HEIGHT && x >= 0 && x < WIDTH) {
            our_field->field[y][x] = ALIVE;
        }
    }
}

void FreeField(struct Field *our_field) {
    if (our_field != NULL) {
        for (int i = 0; i < HEIGHT; i++) {
            free(our_field->field[i]);
            our_field->field[i] = NULL;
        }

        free(our_field->field);
        our_field->field = NULL;

        free(our_field);
    }
}

void DrawField(struct Field *our_field, int speed) {
    clear(); // из ncurses

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            mvaddch(i, j, our_field->field[i][j]);
        }
    }

    mvprintw(HEIGHT, 0, "Current speed is %dms.", speed);
    mvprintw(HEIGHT + 1, 0, "Buttons: A/a - speed up, Z/z - speed down, space - exit.");

    refresh(); // из ncurses
}

int AliveNearbyThings(struct Field *our_field, int x, int y) {
    int dx[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
    int dy[8] = {-1, 0, 1, 1, -1, -1, 0, 1};
    int count = 0;

    for (int i = 0; i < 8; i++) {
        int curr_x = (x + dx[i] + WIDTH) % WIDTH; // плюс WIDTH для того чтобы в минус не уйти
        int curr_y = (y + dy[i] + HEIGHT) % HEIGHT;
        if (our_field->field[curr_y][curr_x] == ALIVE) {
            count++;
        }
    }

    return count;
}

void MakeAliveDead(struct Field *our_field, struct Field *new_field) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int curr_count = AliveNearbyThings(our_field, j, i);

            if (our_field->field[i][j] == ALIVE && (curr_count < 2 || curr_count > 3)) {
                new_field->field[i][j] = DEAD;
            } else if (our_field->field[i][j] == DEAD && curr_count == 3) {
                new_field->field[i][j] = ALIVE;
            } else {
                new_field->field[i][j] = our_field->field[i][j];
            }
        }
    }
}

void ExchangeFields(struct Field **first, struct Field **second) {
    struct Field *temp = *first;
    *first = *second;
    *second = temp;
}