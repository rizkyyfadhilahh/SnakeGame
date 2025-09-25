#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_HEIGHT 15
#define MAP_WIDTH 30
#define MAX_TAIL 10

char snake_map[MAP_HEIGHT][MAP_WIDTH];
char tail = 'O';
int tail_x[10];
int tail_y[10];
int tail_amount = 1;

char snake_food = '*';
int food_x;
int food_y;

void map(char player, int player_x, int player_y)
{
	for (int i = 0 ; i < MAP_HEIGHT ; i++)
	{
		for (int j = 0 ;  j < MAP_WIDTH ; j++)
		{
			if (i == 0 || i == MAP_HEIGHT - 1)
			{
				snake_map[i][j] = '#';
			} else if (j == 0 || j == MAP_WIDTH - 1)
			{
				snake_map[i][j] = '#';
			} else 
			{
				snake_map[i][j] = ' ';
			}
		}
	}
	
	snake_map[player_y][player_x] = player;
	snake_map[food_y][food_x] = snake_food;
	for (int i = 0 ; i < tail_amount ; i++)
	{
		snake_map[tail_y[i]][tail_x[i]] = tail;
	}
	
	for (int i = 0 ; i < MAP_HEIGHT ; i++)
	{
		for (int j = 0 ; j < MAP_WIDTH ; j++)
		{
			printf("%c", snake_map[i][j]);
		}
		
		printf("\n");
	}
}

int hitWall_eatTail(int player_x, int player_y)
{
	if (player_x <= 0 || player_x >= MAP_WIDTH - 1 || player_y <= 0 || player_y >= MAP_HEIGHT || snake_map[player_y][player_x] == '#')
		return 1;
			for (int i = 0 ; i < tail_amount ; i++){
				if (player_y == tail_y[i] && player_x == tail_x[i])
					return 1;
			}
			return 0;
}

void inst(int score)
{
	printf("wasd (not capital) to move\n");
	printf("Your Score = %d\n", score);
}

int main()
{
	char player = '0';

	int player_x = 7;
	int player_y = 7;
	
	int gameover = 0;
	
	time_t t;
	srand((unsigned) time(&t));
	do
	{
		food_y = rand() % (MAP_HEIGHT - 2) + 1;
	} while (food_y == 0);
	
	do
	{
		food_x = rand() % (MAP_WIDTH - 2) + 1;
	} while (food_x == 0);
	
	
	int score = 0;
	
	tail_y[0] = player_y + 1;
	tail_x[0] = player_x;

	do 
	{
		system("cls");
		map(player, player_x, player_y);
		inst(score);
		char movement = getch();
		switch(movement)
		{
			
			case 'w':
				if (player_y - 1 > 0)
				{
					tail_y[0] = player_y;
					tail_x[0] = player_x;
					player_y--;
				}
				break;
				
			case 'a':
				if (player_x - 1 > 0)
				{
					tail_y[0] = player_y;
					tail_x[0] = player_x;
					player_x--;
				}
				break;
				
			case 's':
				if (player_y + 1 < MAP_HEIGHT - 1)
				{
					tail_y[0] = player_y;
					tail_x[0] = player_x;
					player_y++;
				}
				break;
				
			case 'd':
				if (player_x + 1 < MAP_WIDTH - 1)
				{
					tail_y[0] = player_y;
					tail_x[0] = player_x;
					player_x++;
				}
				break;
		}
		
		
		if (player_y == food_y && player_x == food_x)
		{
			snake_map[player_y][player_x] = player;
			score++;
			
			do
			{
				food_y = rand() % (MAP_HEIGHT - 2) + 1;
			} while (food_y == 0);
	
			do
			{
				food_x = rand() % (MAP_WIDTH - 2) + 1;
			} while (food_x == 0);
	
	
			if (tail_amount < MAX_TAIL)
			{
				tail_amount++;
			}
		}
			for (int i = MAX_TAIL - 1 ; i > 0 ; i--)
			{
				tail_y[i] = tail_y[i - 1];
				tail_x[i] = tail_x[i - 1];
			}
	
			if (hitWall_eatTail(player_x, player_y)){
				gameover = 1;
			}
			
	} while (score < 10 && gameover == 0);
	
	if (score == 10 && gameover == 0)
	{
		printf("YOU WIN!\n");
	} else if (gameover == 1)
	{
		printf("YOU LOSE!\n");
	}
	
	return 0;
}
