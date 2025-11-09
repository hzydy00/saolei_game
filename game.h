#pragma once


#include <stdio.h>
#include <time.h>
#include <stdlib.h>

#define ROW 9
#define COL 9

#define ROWS ROW+2
#define COLS COL+2

#define BOMB_NUM 10

void init(char board[ROWS][COLS], int rows, int cols,char set);

void display(char board[ROWS][COLS], int row, int col);

void setbomb(char board[ROWS][COLS], int row, int col);

void findbomb(char mine[ROWS][COLS], char show[ROWS][COLS], int row, int col);







