#ifndef GAME_OF_LIFE_H
#define GAME_OF_LIFE_H

#define HEIGHT 25
#define WIDTH 80
#define ALIVE '#'
#define DEAD '.'

struct Field {
    char **field;
};

struct Field* StartingField();
char** MallocMatrix();
void FillOutField(struct Field *our_field);
void FreeField(struct Field *our_field);
void DrawField(struct Field *our_field, int speed);
int AliveNearbyThings(struct Field *our_field, int x, int y);
void MakeAliveDead(struct Field *our_field, struct Field *new_field);
void ExchangeFields(struct Field **first, struct Field **second);

#endif