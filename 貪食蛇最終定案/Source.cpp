#include <iostream>
#include <Windows.h>
#include <conio.h>
#include <deque>
#include <ctime>
#pragma warning(disable:4996)
using namespace std;
HANDLE hOut;
COORD pos;


//1.實現gotoxy函式
void gotoxy(short x, short y)
{
	hOut = GetStdHandle(STD_OUTPUT_HANDLE); //獲取控制代碼
	pos = { x,y };
	SetConsoleCursorPosition(hOut, pos);  //移動游標到指定位置
}
void HideCursor() //隱藏游標
{
	HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_CURSOR_INFO CursorInfo;
	GetConsoleCursorInfo(handle, &CursorInfo);//獲取控制檯游標資訊
	CursorInfo.bVisible = false;    //隱藏控制檯游標
	SetConsoleCursorInfo(handle, &CursorInfo);//設定控制檯游標狀態
}


//2.蛇的結構體
struct Snake
{
	char body;
	short position_x, position_y;    //蛇的座標
};
//3.遊戲執行類
class Game
{
private:
	char image;
	enum mapSize { width = 60, height = 30 }; //遊戲地圖
	deque<Snake> snake; //裝蛇的身體
	int score = 0;
	int upgrate = 0;//遊戲分數
	char hit = 'w';       //按鍵輸入
	bool eat_Food = false;//是否吃到食物
	bool eat_waza = false;
	bool eat_ban = false;
	short food_x, food_y;//食物座標
	short waza_x, waza_y;
	short ban_x, ban_y;
	int speed = 400;       //蛇的速度
	bool snake_state = true;     //蛇的狀態
	int level = 1;        //遊戲關卡
public:
	Game();
	void draw_Frame()  //畫邊框
	{
		for (int i = 0; i < height; i++)
		{
			gotoxy(0, i);
			cout << "■";
			gotoxy(width, i);
			cout << "■";
		}
		for (int i = 0; i <= width; i += 2) //■ 這個符號佔兩個字元位置，所以是+2
		{
			gotoxy(i, 0);
			cout << "■";
			gotoxy(i, height);
			cout << "■";
		}
	}
	void init_snake()  //初始化蛇
	{
		snake.push_back({ '@',width / 2,static_cast<short>(height / 2) }); //新增蛇頭
		for (int i = 0; i < 3; i++) //蛇的初始身體節數，可自定
			snake.push_back({ char('o'),static_cast<short>((height / 2) + 1 + i) });
		snake.push_back({ ' ',static_cast<short>((height / 2) + 4) }); //新增蛇尾，先放空，以便於後面新增節數時操作
	}
	void draw_Snake() //畫蛇
	{
		for (int k = 0; k < snake.size(); k++)
		{
			gotoxy(snake[k].position_x, snake[k].position_y);
			cout << snake[k].body;
		}
	}
	void clear_Tail() //清除蛇尾
	{
		int k = snake.size() - 1;
		gotoxy(snake[k].position_x, snake[k].position_y);
		cout << " "; //蛇每移動一次（即一格），就把上一次畫出來的蛇尾擦掉
	}
	void draw_Food() //畫食物
	{
		while (1)
		{
			food_x = rand() % (width - 4) + 2; //食物要在地圖中，不能再地圖邊框上，地圖的符號在x方向佔兩個字元位置所以+2，而-4則是減去邊框
			food_y = rand() % (height - 2) + 1; //與上同理
			if (wrong_Location() && food_x % 2 == 0)
				break;
		}
		gotoxy(food_x, food_y);
		cout << "*";
	}
	void draw_waza() 
	{
		while (1)
		{
			waza_x = rand() % (width - 4) + 2; //食物要在地圖中，不能再地圖邊框上，地圖的符號在x方向佔兩個字元位置所以+2，而-4則是減去邊框
			waza_y = rand() % (height - 2) + 1; //與上同理
			if (wrong_Location1() && waza_x % 2 == 0)
				break;
		}
		gotoxy(waza_x, waza_y);
		cout << "$";
	}
	void draw_ban() //畫陷阱
	{
		while (1)
		{
			ban_x = rand() % (width - 4) + 2; //食物要在地圖中，不能再地圖邊框上，地圖的符號在x方向佔兩個字元位置所以+2，而-4則是減去邊框
			ban_y = rand() % (height - 2) + 1; //與上同理
			if (wrong_Location2() && ban_x % 2 == 0)
				break;
		}
		gotoxy(ban_x, ban_y);
		cout << "!";
	}

	bool wrong_Location() //判斷食物的座標是否合理
	{
		for (auto i : snake) //c++11的基於範圍的迴圈
		{
			if (food_x == i.position_x && food_y == i.position_y) //食物不能出現在蛇的身體上
				return 0;
		}
		return 1;

	}
	bool wrong_Location1() //判斷食物的座標是否合理
	{
		for (auto i : snake) //c++11的基於範圍的迴圈
		{
			if (waza_x == i.position_x && waza_y == i.position_y) //食物不能出現在蛇的身體上
				return 0;
		}
		return 1;

	}
	bool wrong_Location2() //判斷食物的座標是否合理
	{
		for (auto i : snake) //c++11的基於範圍的迴圈
		{
			if (ban_x == i.position_x && ban_y == i.position_y) //食物不能出現在蛇的身體上
				return 0;
		}
		return 1;

	}

	void judge_eatFood() //判斷是否吃到食物
	{
		if (food_x == snake[0].position_x && food_y == snake[0].position_y)
			eat_Food = true;
	}
	void judge_eatwaza()
	{
		if (waza_x == snake[0].position_x && waza_y == snake[0].position_y)
			eat_waza = true;
	}
	void judge_eatban()
	{
		if (ban_x == snake[0].position_x && ban_y == snake[0].position_y)
			eat_ban = true;
	}
	void judge_state() //判斷蛇是否撞牆或撞身體
	{
		if (snake.size() >= 2)
		{
			deque<Snake>::iterator iter = snake.begin() + 1; //實際就是把snake容器裡第一個（即蛇頭）存在iter裡
			int x = (iter - 1)->position_x, y = (iter - 1)->position_y;
			for (; iter != snake.end(); ++iter)
			{
				if (iter->position_x == x && iter->position_y == y) //蛇頭不能撞自身
					snake_state = false;
			}
		}
		if (snake[0].position_x == 1 ||
			snake[0].position_x == 59 ||
			snake[0].position_y == 0 ||
			snake[0].position_y == 30) //蛇頭不能撞邊框
			snake_state = false;
	}
	void key_Down() //按鍵響應
	{
		char key = hit;
		if (_kbhit()) //接受按鍵
			hit = _getch();
		for (int i = snake.size() - 1; i > 0; i--) //蛇的移動方法，每移動一次，後面一節的身體到了它的前一節身體上
		{
			snake[i].position_x = snake[i - 1].position_x;
			snake[i].position_y = snake[i - 1].position_y;
		}
		if ((hit == 'a' || hit == 'A') && hit != 'd')
		{
			hit = 'a'; snake[0].position_x--;
		}
		else if ((hit == 'd' || hit == 'D') && hit != 'a')
		{
			hit = 'd'; snake[0].position_x++;
		}
		else if ((hit == 'w' || hit == 'W') && hit != 's')
		{
			hit = 'w'; snake[0].position_y--;
		}
		else if ((hit == 's' || hit == 'S') && hit != 'w')
		{
			hit = 's'; snake[0].position_y++;
		}
	}
	void show()
	{

		gotoxy(65, 0);
		cout << "你的得分是:" << score;;
		gotoxy(65, 1);
		cout << "Level:" << level;
		gotoxy(65, 2);
		cout << "===============================";
		gotoxy(76, 4);
		cout << "遊戲規則" << endl;
		gotoxy(65, 6);
		cout << "1.吃到道具將得到分數，每得五分將";
		gotoxy(65, 7);
		cout << " 進入下一個level";
		gotoxy(65, 9);
		cout << "2.Level上升將會提升速度，小心不";
		gotoxy(65, 10);
		cout << " 要失速出車禍XD";

		gotoxy(65, 12);
		cout << "3.撞牆跟吃到自己的蛇肉以及踩到地";
		gotoxy(65, 13);
		cout << "  雷都會死翹翹喔!";
		gotoxy(76, 15);
		cout << "道具一覽";
		gotoxy(65, 17);
		cout << "*:得一分";
		gotoxy(65, 19);
		cout << "!:這個是地雷，吃到會直接死";
		gotoxy(65, 21);
		cout << "$:超級錢幣，吃了可以加三分，但是";
		gotoxy(65, 22);
		cout << "  吃了會在地圖上生成一個新的地雷!";
		gotoxy(65, 23);
		cout << "  舊的地雷雖將會變成啞雷，但是圖";
		gotoxy(65, 24);
		cout << "  案並-不會消失!";
		gotoxy(76, 26);
		cout << "請盡情享受遊戲吧!";
		gotoxy(80, 28);
		cout << "主製作人:董兆豐";
		gotoxy(80, 29);
		cout << "合作夥伴:林益安";

	}
};

Game::Game()
{
	HideCursor();
	srand(static_cast<unsigned int>(time(NULL))); //隨機數種子
	init_snake();
	draw_Food();
	draw_waza();
	draw_ban();
	Snake tail; //蛇尾
	while (1)
	{
		draw_Frame();
		tail = snake.back();
		if (eat_Food)
		{
			snake.back().body = 'o'; //把初始化蛇的空尾顯示化為o，看到的效果就是加了一節
			snake.push_back(tail); //再新增一節空尾，便於下次操作
			gotoxy(food_x, food_y);
			cout << " "; //食物被吃後要在原來的位置畫空，否則游標會退位，導致邊框錯位
			draw_Food();

			score++;
			upgrate++;
			if (upgrate >= 5)
			{
				speed *= 0.8;
				level++;
				upgrate = upgrate - 5;

			}
			eat_Food = false;
		}
		if (eat_ban)
		{
			snake_state = false;

		}
		if (eat_waza)
		{
			snake.back().body = 'o'; //把初始化蛇的空尾顯示化為o，看到的效果就是加了一節
			snake.push_back(tail);
			snake.back().body = 'o'; //把初始化蛇的空尾顯示化為o，看到的效果就是加了一節
			snake.push_back(tail);//再新增一節空尾，便於下次操作
			snake.back().body = 'o'; //把初始化蛇的空尾顯示化為o，看到的效果就是加了一節
			snake.push_back(tail);//再新增一節空尾，便於下次操作
			gotoxy(waza_x, waza_y);
			cout << " "; //食物被吃後要在原來的位置畫空，否則游標會退位，導致邊框錯位
			draw_waza();
			draw_ban();
			score++;
			score++;
			score++;
			upgrate++;
			upgrate++;
			upgrate++;
			if (upgrate >= 5)
			{
				speed *= 0.8;
				level++;
				upgrate = upgrate - 5;

			}
			eat_waza = false;
		}
		if (level == 10)
			break;
		key_Down();
		draw_Snake();
		judge_state();
		if (!snake_state)
			break;
		judge_eatFood();
		judge_eatwaza();
		judge_eatban();
		Sleep(speed);
		clear_Tail();
		show();

	}
}

int main()
{
	system("mode con cols=100 lines=40"); //設定開啟視窗大小
	system("color 02"); //設定背景色和前景色
	system("title 貪吃蛇 v1.0");
	Game game;
	gotoxy(0, 32);
	cout << "Game over!" << endl;

}
