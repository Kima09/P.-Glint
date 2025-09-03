#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include<windows.h>
#include <conio.h>

int screen_index;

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

#define SIZE 100000

void load_render(const char* file_name, int x, int y)
{
	FILE* file = fopen(file_name, "r");

	char buffer[SIZE] = { 0, };
	fread(buffer, 1, SIZE, file);
	fclose(file);

	char* context = NULL;
	char* line = strtok_s(buffer, "\n", &context);
	int linechange = 0;
	while (line)
	{
		render(x, y + linechange, line);

		line = strtok_s(NULL, "\n", &context);
		linechange++;
	}
}

void m_render(const char* a)
{
	render(5, 2, a);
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

int main()
{

	int infoMode = 0;

	initialize();
	int turn = 1;

	player.head = 25;
	player.body = 50;
	player.arms = 30;
	player.legs = 50;

	enemy.head = 25;
	enemy.body = 50;
	enemy.arms = 30;
	enemy.legs = 50;

	while (1)
	{
		flip();
		clear();
		if (infoMode == 0)
		{
			load_render("Player.txt", 15, 15);
			if (turn == 1)
			{
				int key = 0;

				if (_kbhit()) {
					key = _getch();  // 키 입력 받기 (즉시 반환, 엔터 필요 없음)

					if (key == 224) { // 방향키는 2바이트: 224 + 방향코드
						key = _getch();

						if (key == 75) { // ←


						}
						else if (key == 77) { // →

						}
						else if (key == 72) { // ↑

						}
						else if (key == 80) { // ↓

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
					load_render("Player.txt", 15, 15);


				}
			}
			else
			{
				m_render("상대의 턴");
				flip();
				clear();
				load_render("Player.txt", 15, 15);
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
	}
	release();

	return 0;
}