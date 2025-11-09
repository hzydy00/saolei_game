#define  _CRT_SECURE_NO_WARNINGS
#include "game.h"




void menu()
{
	printf("****************************\n");
	printf("*********  1.play  *********\n");
	printf("*********  0.exit  *********\n");
	printf("****************************\n");
}


void game()
{
	char mine[ROWS][COLS] = { 0 };//看不见的
	char show[ROWS][COLS] = { 0 };
	//初始化
	init(mine, ROWS, COLS,'0');
	init(show, ROWS, COLS,'#');
	setbomb(mine, ROW, COL);
	/*display(mine, ROW, COL);*/
	display(show, ROW, COL);
	findbomb(mine, show, ROW, COL);
	
}




int main()
{
	int input = 0;
	srand((unsigned int)time(NULL));//设置随机数生成起点
	do
	{
		
		menu();
		printf("请选择：");
		scanf("%d", &input);
		switch (input)
		{
		case 1:
			printf("开始\n");
			game();
			break;
		case 0:
			printf("退出\n");
			break;
		default:
			printf("输入错误\n");
		}


	} while (input);
	return 0;
}