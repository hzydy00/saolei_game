#define  _CRT_SECURE_NO_WARNINGS

#include "game.h"



void init(char board[ROWS][COLS], int rows, int cols,char set)
{
	int i = 0;
	int j = 0;
	for (i = 0; i < ROWS; i++)
	{
		for (j = 0; j < COLS; j++)
		{
			board[i][j] = set;
		}
	}
}

void display(char board[ROWS][COLS], int row, int col)
{
	int i = 0;
	int j = 0;
	printf("------扫雷游戏-----\n");
	for (j = 0; j <= col; j++)
	{
		printf("%d ", j);
	}
	printf("\n");//列号
	for (i = 1; i<=row; i++)
	{
		printf("%d ", i);//行号
		for (j = 1; j <= col; j++)
		{
			printf("%c ", board[i][j]);
		}
		printf("\n");
	}
	printf("------扫雷游戏-----\n");
}

void setbomb(char board[ROWS][COLS], int row, int col)
{
	int count = BOMB_NUM;
	while (count)
	{
		int x = rand() % row + 1;
		int y = rand() % col + 1;
		if (board[x][y] == '0')
		{
			board[x][y] = '*';
			count--;
		}
	}
}


int get_around_bomb(char mine[ROWS][COLS], int x, int y)
{
	int count = 0;
	int i = 0, j = 0;
	for (i = x - 1; i <= x + 1; i++)
	{
		for (j = y - 1; j <= y + 1; j++)
		{
			if (mine[i][j] == '*')
			{
				count++;
			}
		}
	}
	return count;
}

void unflod(char mine[ROWS][COLS],char show[ROWS][COLS], int x, int y,int *win)
{
	if (x<1 || x>ROW || y<1 || y>COL)//边界
	{
		return;
	}
	if (show[x][y] != '#')//避免重复递归
	{
		return;
	}
	int bomb_count = get_around_bomb(mine, x, y);
	if (bomb_count > 0)
	{
		show[x][y] = bomb_count + '0';
		(*win)++;
	}
	else
	{
		show[x][y] = ' ';
		(*win)++;
		int i = x - 1;
		int j = y - 1;
		for (i = x - 1; i <= x + 1; i++)
		{
			for (j = y - 1; j <= y + 1; j++)
			{
				unflod(mine, show, i, j,win);////注意！！！！这里的win前面什么都没有！！！
			}
		}
	}
	
}

	




void findbomb(char mine[ROWS][COLS], char show[ROWS][COLS], int row, int col)
{
	int win = 0;
	while (win<ROW*COL- BOMB_NUM)
	{
		
		printf("请输入排查坐标：行 列\n");
		int x = 0, y = 0;
		scanf("%d %d", &x, &y);
		if (x >= 1 && x <= row && y >= 1 && y <= col)
		{
			if (mine[x][y] == '*')//雷
			{
				printf("  BOMB!\nGAME OVER!\n 雷图如下\n ");
				display(mine, ROW, COL);
				break;
			}
			else//不是雷
			{
				if (show[x][y]!='#')
				{
					printf("已排查，请重新输入");
					continue;
				}
				
				unflod(mine, show, x, y, &win);
				display(show, ROW, COL);
			}
		}
		else
		{
			printf("坐标非法，请重新输入：");
		}
	}
	if (win == ROW * COL - BOMB_NUM)
	{
		printf("游戏获胜！");
	}
	
}

