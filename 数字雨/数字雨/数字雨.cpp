
#include <iostream>
#include <windows.h>
#include <conio.h>
#include <stdio.h>
#include <graphics.h>
#include <time.h>

#define TEST

//字符串数量
#define MAX_LEN 20
//雨滴数量
#define MAX_NUM 128
//字符宽高
#define STR_WIDTH 15

//雨滴结构体
struct Rain
{
	char Str[MAX_LEN];  // 字符串
	int x, y;		    // 位置
	int speed;			// 速度
};

struct Game
{
	struct Rain rain[MAX_NUM];  // 雨滴数组
	//时间
	DWORD t1, t2;   // 当前时间
};

void InitRain(struct Rain* rain, int i);
void ShowRain(struct Rain* rain);

//随机生成字符 
char CreatCh();

void changeCh(struct Rain* rain);

void randFallDown(struct Rain* r);

//初始化数字雨字符串
void InitGame(struct Game* game);
//显示游戏界面
void ShowGame(struct Game* game);
//控制游戏
void CtolGame(struct Game* game);

void stop();

//初始化游戏
void InitGame(struct Game* game)
{
	//初始化窗口
	int w = GetSystemMetrics(SM_CXFULLSCREEN);
	int h = GetSystemMetrics(SM_CYSCREEN);
	//初始化窗口
	HWND hwnd = initgraph(w, h,1);
	//去掉标题栏
	SetWindowLong
	(
		hwnd,  //窗口句柄
		GWL_STYLE,  //扩展样式
		GetWindowLong(hwnd,GWL_STYLE)- WS_CAPTION  //去掉标题栏的样式
	);

	//设置窗口位置
	SetWindowPos(hwnd,HWND_TOPMOST, 0, 0, w, h, SWP_SHOWWINDOW);
	
	//rand 从随机数表中某个位置 来取数据
	//srand 把当前时间 设置为 随机数种子
	srand(time(NULL));

	//给数组赋值
	for (int i = 0; i < MAX_NUM; i++)
	{
		InitRain(&(game->rain[i]),i);
	}
	//获取初始时间
	game->t1 = game->t2 = GetTickCount();

}

//显示游戏界面
void ShowGame(struct Game* game)
{
	BeginBatchDraw();  //开始批处理绘图
	cleardevice();  //清屏
	setbkmode(TRANSPARENT);  //设置背景透明
	for (int i = 0; i < MAX_NUM; i++)	
	{
		ShowRain(&(game->rain[i]));  //显示雨滴
	}
	EndBatchDraw();  //结束批处理绘图
}

//控制游戏
void CtolGame(struct Game* game)
{
	//改变随机字符的值
	changeCh(game->rain);

	game->t2 = GetTickCount();  //获取当前时间
	if (game->t2 - game->t1 > 20)
	{
		randFallDown(game->rain);  //随机下落
	}
	//检测是否结束
	stop();  //结束程序
}

void stop()
{
	if (_kbhit())  //检测是否有键盘输入
	{
		if (' ' == _getch())  //暂停
		{
			exit(6);
		}
	}
}


char CreatCh()
{
	char temp = 'a';
	//大写字母 小写字母 数字
	int flag = rand() % 3;

	if (flag == 0)		   //大写字母
	{
		temp = 'A' + rand() % 26;
	}
	else if (flag == 1)    //小写字母
	{
		temp = 'a' + rand() % 26;
	}
	else if (flag == 2)	   //数字
	{
		temp = '0' + rand() % 10;
	}
	return temp;
}

void changeCh(struct Rain* r)
{
	//挑一个字符来重新生成
	for (int i = 0; i < MAX_NUM; i++)
	{
		//r[i].Str[rand() % MAX_NUM]. Str[rand() % MAX_LEN] = CreatCh();  //随机生成字符
		r[rand() % MAX_NUM].Str[rand() % MAX_LEN] = CreatCh();  //随机生成字符
	}
}

void randFallDown(Rain* r)
{
	for (int i = 0; i < MAX_NUM; i++)
	{
		r[i].y += r[i].speed/3;  //下落速度
		if (r[i].y >= GetSystemMetrics(SM_CYSCREEN))  //超出屏幕
		{
			r[i].y = 0;  //重置位置
		}
	}
}


//初始化雨滴
void InitRain(struct Rain* rain,int i)
{
	//随机生成字符串
	rain->x = i * STR_WIDTH;  //随机生成位置
	rain->y = rand() % GetSystemMetrics(SM_CYSCREEN);  //随机生成位置
	rain->speed = rand() % 5 + 5; //速度范围为1-5

	printf("%d-%d %d\n", rain->x, rain->y, rain->speed);

	for (int j = 0; j < MAX_LEN; j++)  //随机生成字符串
	{
		rain->Str[j] = CreatCh();  //随机生成字符
	}
	//ShowGame(NULL);
}

//显示雨滴
void ShowRain(struct Rain* rain)
{
	for (int i = 0; i < MAX_LEN; i++)
	{
		outtextxy(rain->x, rain->y - STR_WIDTH * i, rain->Str[i]);  //从上往下显示字符
		settextcolor(RGB(0, 255 - i * 13, 0));  //随机颜色
	}
}

int main()
{
   struct Game game;

   //初始化雨滴数组
   InitGame(&game);   //初始化游戏

   //显示游戏界面

   while (1)
   {
	   ShowGame(&game);   //显示雨滴
	   CtolGame(&game);   //控制雨滴
   }
	return 0;
}
