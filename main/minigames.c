#include <stdio.h>


#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#define BOARD_SIZE 16
#define SNAKE_MAX_LEN (BOARD_SIZE * BOARD_SIZE)
typedef enum { UP, DOWN, LEFT, RIGHT } Direction;
typedef struct { int x, y; } Point;
static int board[BOARD_SIZE][BOARD_SIZE];
static Point snake[SNAKE_MAX_LEN];
static int snake_len = 3;
static Direction dir = RIGHT;
static Point food;

void spawn_food() {
	int x, y;
	do {
		x = rand() % BOARD_SIZE;
		y = rand() % BOARD_SIZE;
	} while (board[y][x] != 0);
	food.x = x;
	food.y = y;
	board[y][x] = 2;
}

void snake_init() {
	memset(board, 0, sizeof(board));
	snake[0] = (Point){2, 8};
	snake[1] = (Point){1, 8};
	snake[2] = (Point){0, 8};
	snake_len = 3;
	dir = RIGHT;
	for (int i = 0; i < snake_len; ++i) {
		board[snake[i].y][snake[i].x] = 1;
	}
	spawn_food();
}

void print_board() {
	for (int y = 0; y < BOARD_SIZE; ++y) {
		for (int x = 0; x < BOARD_SIZE; ++x) {
			if (board[y][x] == 1) {
				printf("O");
			} else if (board[y][x] == 2) {
				printf("*");
			} else {
				printf(".");
			}
		}
		printf("\n");
	}
	printf("\n");
}

int snake_move() {
	Point head = snake[0];
	Point new_head = head;
	switch (dir) {
		case UP:    new_head.y -= 1; break;
		case DOWN:  new_head.y += 1; break;
		case LEFT:  new_head.x -= 1; break;
		case RIGHT: new_head.x += 1; break;
	}
	if (new_head.x < 0 || new_head.x >= BOARD_SIZE || new_head.y < 0 || new_head.y >= BOARD_SIZE || board[new_head.y][new_head.x] == 1) {
		return 0;
	}
	int grow = (new_head.x == food.x && new_head.y == food.y);
	if (!grow) {
		Point tail = snake[snake_len - 1];
		board[tail.y][tail.x] = 0;
	} else {
		snake_len++;
	}
	for (int i = snake_len - 1; i > 0; --i) {
		snake[i] = snake[i - 1];
	}
	snake[0] = new_head;
	board[new_head.y][new_head.x] = 1;
	if (grow) {
		spawn_food();
	}
	return 1;
}

void app_main(void)
{
	srand((unsigned)time(NULL));
	snake_init();
	print_board();
	printf("输入方向: w(上) s(下) a(左) d(右) 回车确认\n");
	char input[16];
	while (1) {
		if (scanf("%15s", input) == 1) {
			char c = input[0];
			if (c == 'w' && dir != DOWN) dir = UP;
			else if (c == 's' && dir != UP) dir = DOWN;
			else if (c == 'a' && dir != RIGHT) dir = LEFT;
			else if (c == 'd' && dir != LEFT) dir = RIGHT;
		}
		if (!snake_move()) {
			print_board();
			printf("Game Over!\n");
			break;
		}
		print_board();
        vTaskDelay(pdMS_TO_TICKS(1000));
	}
}
