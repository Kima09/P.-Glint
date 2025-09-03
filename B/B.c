#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include<windows.h>
#include <conio.h>

int screen_index;

#define WIDTH 30
#define HEIGHT 25

#define SIZE 100000

struct mech
{
	int head;
	int body;
	int arms;
	int legs;
	int right;
	int left;
	int sholder;
	int rightdmg;
	int leftdmg;
	int sholderdmg;
	int rightRange;
	int leftRange;
	int sholderRange;
};

HANDLE screen[2];

int e1x = 3;
int e1y = 3;

enum COLOR
{
	BLACK,
	DARKBLUE,
	DARKGREEN,
	DARKSKYBLUE,
	DARKRED,
	DARKVIOLET,
	DARKYELLOW,
	GRAY,
	DARKGRAY,
	BLUE,
	GREEN,
	SKYBLUE,
	RED,
	VIOLET,
	YELLOW,
	WHITE
};

char map[HEIGHT][WIDTH] = {
		{'0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0'},
		{'0','3','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','0'},
		{'0','3','3','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','0'},
		{'0','3','3','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','0'},
		{'0','1','3','1','3','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','0'},
		{'0','1','1','1','3','3','3','3','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','0'},
		{'0','1','1','1','1','3','3','3','3','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','0'},
		{'0','1','1','1','1','1','1','1','3','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','0'},
		{'0','1','1','1','1','1','1','1','1','1','1','3','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','0'},
		{'0','1','1','1','1','1','1','1','1','1','1','3','3','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','0'},
		{'0','1','1','1','1','1','1','1','1','1','1','3','3','3','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','0'},
		{'0','1','1','1','1','1','1','1','1','1','1','1','1','3','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','0'},
		{'0','1','1','1','1','1','1','1','1','1','1','1','1','3','3','1','1','1','1','1','1','1','1','1','1','1','1','1','1','0'},
		{'0','1','1','1','1','1','1','1','1','1','1','1','1','3','3','3','1','1','1','1','1','1','1','1','1','1','1','1','1','0'},
		{'0','1','1','1','1','1','1','1','1','1','1','1','1','1','1','3','3','3','1','1','1','1','1','1','1','1','1','1','1','0'},
		{'0','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','3','3','3','1','1','1','1','1','1','1','1','1','1','0'},
		{'0','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','3','3','1','1','1','1','1','1','1','1','1','1','0'},
		{'0','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','3','3','1','1','1','1','1','1','1','1','1','0'},
		{'0','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','3','3','3','3','1','3','1','1','1','1','0'},
		{'0','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','3','3','3','1','3','3','1','1','1','0'},
		{'0','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','3','3','3','1','1','0'},
		{'0','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','3','3','3','1','0'},
		{'0','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','3','3','3','0'},
		{'0','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','3','3','0'},
		{'0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0'}
};

void initialize()
{
	CONSOLE_CURSOR_INFO cursor;


	//화면 버퍼를 2개 생성합니다.

	screen[0] = CreateConsoleScreenBuffer
	(
		GENERIC_READ | GENERIC_WRITE, 0, NULL,
		CONSOLE_TEXTMODE_BUFFER, NULL
	);

	screen[1] = CreateConsoleScreenBuffer
	(
		GENERIC_READ | GENERIC_WRITE, 0, NULL,
		CONSOLE_TEXTMODE_BUFFER, NULL
	);

	cursor.dwSize = 1;
	cursor.bVisible = FALSE;

	SetConsoleCursorInfo(screen[0], &cursor);
	SetConsoleCursorInfo(screen[1], &cursor);

}

void flip()
{
	SetConsoleActiveScreenBuffer(screen[screen_index]);

	// 1 <- 0
	// 0 <- 1

	screen_index = !screen_index;
}

void clear()
{
	COORD position = { 0,0 };
	DWORD dword;
	CONSOLE_SCREEN_BUFFER_INFO console;
	HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
	GetConsoleScreenBufferInfo(handle, &console);

	int width = console.srWindow.Right - console.srWindow.Left + 1;
	int height = console.srWindow.Bottom - console.srWindow.Top + 1;

	FillConsoleOutputCharacter(screen[screen_index], ' ', width * height, position, &dword);
}

void release()
{
	CloseHandle(screen[0]);
	CloseHandle(screen[1]);
}

void render(int x, int y, const char* text)
{
	DWORD dword;
	COORD position = { x * 2,y };

	SetConsoleCursorPosition(screen[screen_index], position);
	WriteFile(screen[screen_index], text, strlen(text), &dword, NULL);

}

void move(int x, int y)
{
	// x와 y축을 설정하는 구조체입니다.
	COORD position = { x, y };

	// 콘솔 커서의 좌표를 설정하는 함수입니다.
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), position);
}

void p1_render(x, y)
{

	SetConsoleTextAttribute(screen[screen_index], 10);
	render(x, y, "●");
	SetConsoleTextAttribute(screen[screen_index], 15);

}

void e_render(x, y)
{

	SetConsoleTextAttribute(screen[screen_index], 12);
	render(x, y, "▲");
	SetConsoleTextAttribute(screen[screen_index], 15);

}

void map_render()
{

	for (int i = 0;i < HEIGHT;i++)
	{
		for (int j = 0;j < WIDTH;j++)
		{
			if (map[i][j] == '0')
			{
				render(j, i, "■");
			}
			else if (map[i][j] == '3')
			{
				SetConsoleTextAttribute(screen[screen_index], 9);
				render(j, i, "◆");
				SetConsoleTextAttribute(screen[screen_index], 15);
			}

		}
	}

}

void m_render(const char* a)
{
	render(5, HEIGHT + 2, a);
}

struct mech player;

struct mech enemy;

void renderTextInt(int x, int y, const char* text, int value)
{
	char buffer[128];
	wsprintfA(buffer, "%s %d", text, value);
	render(x, y, buffer);
}

void statusRender()
{
	render(1, 1, "부위  내구도");
	renderTextInt(1, 3, "머리   ", player.head);
	renderTextInt(1, 5, "동체   ", player.body);
	renderTextInt(1, 7, "완부   ", player.arms);
	renderTextInt(1, 9, "각부   ", player.legs);
	render(1, 11, "무장   피해");
	renderTextInt(1, 13, "강선포 ", player.rightdmg);
	renderTextInt(1, 15, "기관포 ", player.leftdmg);
	renderTextInt(1, 17, "미사일 발사기 ", player.sholderdmg);

	SetConsoleTextAttribute(screen[screen_index], 12);
	render(15, 1, "▲");
	SetConsoleTextAttribute(screen[screen_index], 15);
	renderTextInt(13, 3, "머리   ", enemy.head);
	renderTextInt(13, 5, "동체   ", enemy.body);
	renderTextInt(13, 7, "완부   ", enemy.arms);
	renderTextInt(13, 9, "각부   ", enemy.legs);
}

void attack()
{
	int xdistance = abs(e1x - x);
	int ydistance = abs(e1y - y);
	if (xdistance <= player.sholderRange && ydistance <= player.sholderRange)
	{
		pattack = 1;
	}
}

void enemyAI(px, py)
{
	int right = 1;
	int left = 1;
	int up = 1;
	int down = 1;

	while (1)
	{
		srand(time(NULL));
		int random = rand() % 2;
		if (random == 0)
		{
			if (e1x < px)
			{
				if (map[e1y][e1x + 1] == '1')
				{
					e1x++;
					break;
				}
				else if (map[e1y + 1][e1x] == '1')
				{
					e1y++;
					break;
				}
				else if (map[e1y - 1][e1x] == '1')
				{
					e1y--;
					break;
				}
			}
			else
			{
				if (map[e1y][e1x - 1] == '1')
				{
					e1x--;
					break;
				}
				else if (map[e1y - 1][e1x] == '1')
				{
					e1y--;
					break;
				}
				else if (map[e1y + 1][e1x] == '1')
				{
					e1y++;
					break;
				}
			}
		}
		else
		{
			if (e1y < py)
			{
				if (map[e1y + 1][e1x] == '1')
				{
					e1y++;
					break;
				}
				else if (map[e1y][e1x + 1] == '1')
				{
					e1x++;
					break;
				}
				else if (map[e1y][e1x - 1] == '1')
				{
					e1x--;
					break;
				}
			}
			else
			{
				if (map[e1y - 1][e1x] == '1')
				{
					e1y--;
					break;
				}
				else if (map[e1y][e1x - 1] == '1')
				{
					e1x--;
					break;
				}
				else if (map[e1y][e1x + 1] == '1')
				{
					e1x++;
					break;
				}
			}
		}
	}
}

int main()
{

	int infoMode = 0;
	int pattack = 0;

	int x = 13;
	int y = 23;
	initialize();
	int turn = 1;

	player.head = 25;
	player.body = 50;
	player.arms = 30;
	player.legs = 50;

	player.sholderRange = 6;

	enemy.head = 25;
	enemy.body = 50;
	enemy.arms = 30;
	enemy.legs = 50;

	while (1)
	{
		flip();
		clear();
		if (infoMode == 0 && pattack == 0)
		{
			map_render();
			p1_render(x, y);
			e_render(e1x, e1y);
			if (turn == 1)
			{
				int key = 0;

				if (_kbhit()) {
					key = _getch();  // 키 입력 받기 (즉시 반환, 엔터 필요 없음)

					if (key == 224) { // 방향키는 2바이트: 224 + 방향코드
						key = _getch();

						if (key == 75) { // ←
							if (map[y][x - 1] == '1') x--;
							//turn = 0;

						}
						else if (key == 77) { // →
							if (map[y][x + 1] == '1') x++;
							//turn = 0;
						}
						else if (key == 72) { // ↑
							if (map[y - 1][x] == '1') y--;
							//turn = 0;
						}
						else if (key == 80) { // ↓
							if (map[y + 1][x] == '1') y++;
							//turn = 0;
						}
						turn = 0;
					}
					else if (key == 9) { // tab

						infoMode = 1;
					}
				}
				if (turn == 0)
				{
					flip();
					clear();
					map_render();
					p1_render(x, y);
					e_render(e1x, e1y);

					int xdistance = abs(e1x - x);
					int ydistance = abs(e1y - y);
					if (xdistance <= player.sholderRange && ydistance <= player.sholderRange)
					{
						pattack = 1;
					}
				}
			}
			else
			{
				m_render("상대의 턴");
				enemyAI(x, y);
				flip();
				clear();
				map_render();
				p1_render(x, y);
				e_render(e1x, e1y);
				Sleep(500);
				turn = 1;
			}
		}
		else if (infoMode == 1)
		{
			statusRender();
			if (_kbhit())
			{
				int key = _getch();
				if (key == 9)
				{
					infoMode = 0;
				}
			}
		}
		else if (infoMode == 0 && pattack == 1)
		{
			attack();
		}
	}
	release();

	return 0;
}