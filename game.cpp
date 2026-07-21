#include "game.h"
#include "../BGM/BGM.h"
#include "../Snake/snake.h"
#include "../Food/food.h"
#include "../Render/render.h"
#include "../Score/score.h"
#include "../Player/player.h"
#include "../GameConfig.h/GameConfig.h"
#include "../Rank/Rank.h"

#include <graphics.h>
#include <conio.h>
#include <windows.h>
#include <mmsystem.h>
#include <time.h>
#include <stdlib.h>
#include <stdio.h>  
#include <algorithm>
#include <vector>
#include <string>


static int running;
static int scene;

int  gameSpeed = 100;


#define MENU 0
#define PLAY 1
#define SETTING 2
#define OVER 3
#define RANK 4

void Menu();
void GameOver();
void Setting();
void Ranking();

int settingSelect = 1; // 默认选择 Normal，与 gameSpeed 初始值 100 对应
bool editingName = false;
bool paused = false;
bool rankSaved = false;
int speedList[3] =
{
    200,
    100,
    50
};

void GameInit()
{
    initgraph(
        WINDOW_WIFTH,
        WINDOW_HEIGHT,
        EW_SHOWCONSOLE
    );

    srand((unsigned)time(NULL));

    ScoreLoad();

	PlayerInit();

	running = 1;

    scene = MENU;
}


void GameOver()
{
    // 停止背景音乐，游戏结束
    BGMStop();
    DeathSoundPlay();
    // 使用主菜单相同的背景并将文字背景设为透明
    cleardevice();

    setbkcolor(RGB(250,245,240));
    cleardevice();
    setbkmode(TRANSPARENT);

    // 装饰圆点与主菜单一致
    setfillcolor(RGB(255,120,120)); solidcircle(80,80,8);
    setfillcolor(RGB(120,200,120)); solidcircle(720,100,8);
    setfillcolor(RGB(120,180,255)); solidcircle(700,430,8);

    settextstyle(50, 0, "Arial");
    settextcolor(RED);
    outtextxy(240, 160, "GAME OVER");

    char text[64];
    wsprintf(text, "Score: %d", ScoreGet());

    settextstyle(30, 0, "Arial");
    settextcolor(BLACK);
    outtextxy(320, 220, text);

    if (!rankSaved)
    {
        SaveRank(PlayerGetName(), ScoreGet());
        rankSaved = true;
    }

    // 返回提示
    settextstyle(20, 0, "Consolas");
    outtextxy(280, 360, "Press any key or click to return");

    ExMessage msg;
    // 等待玩家按键或点击返回菜单
    while (true)
    {
        if (peekmessage(&msg))
        {
            if (msg.message == WM_KEYDOWN || msg.message == WM_LBUTTONDOWN)
            {
                scene = MENU;
                flushmessage();
                break;
            }
        }
        FlushBatchDraw();
        Sleep(50);
    }
}


void Input()
{
    ExMessage msg;


    while (peekmessage(&msg))
    {

        if (msg.message == WM_KEYDOWN)
        {

            switch (msg.vkcode)
            {

            case VK_ESCAPE:

                scene = MENU;
                flushmessage();

                break;

            case VK_SPACE:

                if (scene == PLAY)
                {
                    paused = !paused;
                }
                break;

            case VK_UP:

                SnakeChangeDirection(0, -1);

                break;


            case VK_DOWN:

                SnakeChangeDirection(0, 1);

                break;


            case VK_LEFT:

                SnakeChangeDirection(-1, 0);

                break;


            case VK_RIGHT:

                SnakeChangeDirection(1, 0);

                break;



            }

        }

    }
}


void CheckCollision()
{
    SnakeBody head=SnakeGetBody()[0];

    if (SnakeCheckSelf())
    {
        // 撞到自己：停止 BGM 并播放死亡音效，然后进入 GameOver
        BGMStop();
        // 异步播放 death.wav（请确保该文件位于可执行工作目录）
        PlaySound(TEXT("death.wav"), NULL, SND_FILENAME | SND_ASYNC);
        scene = OVER;
        return;
    }

    if(head.x<0 || head.x>=GAME_WIDTH ||
       head.y<0 || head.y>=GAME_HEIGHT)
    {
        // 撞墙：停止 BGM 并播放死亡音效，然后进入 GameOver
        BGMStop();
        PlaySound(TEXT("death.wav"), NULL, SND_FILENAME | SND_ASYNC);
        scene = OVER;
        return;
    }


    if(head.x==FoodGet().x &&
       head.y==FoodGet().y)
    {
        SnakeGrow();
        ScoreAdd(10);
        FoodGenerate();
    }
}



void GameRun()
{
    BeginBatchDraw();

    while(running)
    {
        // 音乐控制：仅当处于 PLAY 且未暂停时播放 BGM，其他状态停止
        if (scene == PLAY && !paused) {
            BGMPlay();
        } else {
            BGMStop();
        }
        switch (scene)
        {
		case MENU:
			Menu();
			break;

        case PLAY:
            Input();
            if (!paused)
            {
                SnakeMove();
                CheckCollision();
            }

            if (paused)
            {
                settextcolor(RED);
                settextstyle(40, 0, "Arial");
                outtextxy(250, 200, "已暂停");
            }
            if (scene == PLAY)
            {
                RenderDraw();
            }
			Sleep(gameSpeed);
			break;
		case SETTING:
			//printf("Entering settings scene\n");
			Setting();
			break;
		case OVER:
			GameOver();
            break;
        case RANK:
            Ranking();
            break;
        }
        FlushBatchDraw();
    }
}



void GameClose()
{
    ScoreSave();

    closegraph();
}

void Menu()
{
    cleardevice();

    setbkcolor(RGB(250,245,240));
    cleardevice();
    setbkmode(TRANSPARENT);

    // 装饰圆点
    setfillcolor(RGB(255,120,120)); solidcircle(80,80,8);
    setfillcolor(RGB(120,200,120)); solidcircle(720,100,8);
    setfillcolor(RGB(120,180,255)); solidcircle(700,430,8);

    // 标题
    settextcolor(RGB(220,70,70));
    settextstyle(55,0,"Arial");
    settextcolor(RGB(220,70,70));
    outtextxy(WINDOW_WIFTH/2 - 150,60,"贪吃蛇游戏");

    settextstyle(22,0,"Arial");
    settextcolor(RGB(120,120,120));
    outtextxy(WINDOW_WIFTH/2 - 160,130,"经典玩法 · 无尽乐趣");

    // 左侧小蛇
    setfillcolor(RGB(255,80,90));
    solidrectangle(80,230,180,500);
    setfillcolor(WHITE);
    solidcircle(105,250,25);
    solidcircle(155,250,25);
    setfillcolor(BLACK);
    solidcircle(110,255,10);
    solidcircle(150,255,10);

    // 按钮
    settextstyle(25,0,"Arial");
    setfillcolor(RGB(240,100,100));
    // START
    solidroundrect(300,200,520,250,15,15);
    settextcolor(WHITE);
    outtextxy(360,212,"开始游戏");

    // RANKING
    setfillcolor(RGB(250,190,70));
    solidroundrect(300,260,520,310,15,15);
    settextcolor(WHITE);
    outtextxy(370,272,"排行榜");

    // SETTING
    setfillcolor(RGB(120,170,240));
    solidroundrect(300,320,520,370,15,15);
    settextcolor(WHITE);
    outtextxy(370,332,"设置");

    // EXIT
    setfillcolor(RGB(110,200,120));
    solidroundrect(300,380,520,430,15,15);
    settextcolor(WHITE);
    outtextxy(370,392,"退出游戏");

    ExMessage msg;
    if(peekmessage(&msg,EM_MOUSE))
    {
        if(msg.message==WM_LBUTTONDOWN)
        {
                if(msg.x>300&&msg.x<520&&msg.y>200&&msg.y<250)
            {
                SnakeInit();
                FoodGenerate();
                ScoreReset();
                rankSaved=false;
                    scene=PLAY;
                    BGMPlay();
                flushmessage();
            }

            if(msg.x>300&&msg.x<520&&msg.y>260&&msg.y<310)
            {
                scene=RANK;
                flushmessage();
            }

            if(msg.x>300&&msg.x<520&&msg.y>320&&msg.y<370)
            {
                scene=SETTING;
                flushmessage();
            }

            if(msg.x>300&&msg.x<520&&msg.y>380&&msg.y<430)
            {
                BGMStop();
                running=0;
                flushmessage();
            }
        }
    }
}


void Setting()
{
    // 使用主菜单相同的背景与风格，并设置文字背景透明
    cleardevice();

    setbkcolor(RGB(250,245,240));
    cleardevice();
    setbkmode(TRANSPARENT);

    // 装饰圆点与左侧小蛇，参考主菜单样式
    setfillcolor(RGB(255,120,120)); solidcircle(80,80,8);
    setfillcolor(RGB(120,200,120)); solidcircle(720,100,8);
    setfillcolor(RGB(120,180,255)); solidcircle(700,430,8);

    // 左侧小蛇装饰
    setfillcolor(RGB(255,80,90));
    solidrectangle(80,230,180,500);
    setfillcolor(WHITE);
    solidcircle(105,250,25);
    solidcircle(155,250,25);
    setfillcolor(BLACK);
    solidcircle(110,255,10);
    solidcircle(150,255,10);

    settextcolor(BLACK);

    settextstyle(40, 0, NULL);
    settextstyle(20, 0, "Consolas");

    // 标题居中
    outtextxy(WINDOW_WIFTH/2 - 80, 60, "设置");

    // 左侧显示昵称（分布在中心轴左侧）
    outtextxy(100, 150, "昵称：");
    outtextxy(100, 180, PlayerGetName());
    outtextxy(100, 210, "按回车编辑昵称");

    char speedText[50];

    wsprintf(speedText,
        "当前速度：%d",
        gameSpeed);

    // 速度设置放在右侧信息区
    outtextxy(GAME_WIDTH + 40, 150, speedText);

    const char* speedName[3] =
    {
        "慢速",
        "中速",
        "快速"
    };

    for (int i = 0;i < 3;i++)
    {
        int y = 220 + i * 70;

        if (settingSelect == i)
        {
            settextcolor(RED);

        }
        else
        {
            settextcolor(BLACK);
        }

        // 在右侧信息区绘制速度选项
        rectangle(GAME_WIDTH + 40, y, GAME_WIDTH + 240, y + 50);

        outtextxy(GAME_WIDTH + 70, y + 12, speedName[i]);
    }

    settextcolor(BLACK);
    rectangle(GAME_WIDTH + 40, 440, GAME_WIDTH + 240, 490);
    outtextxy(GAME_WIDTH + 70, 452, "返回菜单");

    ExMessage msg;

    while (peekmessage(&msg))
    {
        if (msg.message == WM_CHAR && editingName) 
        {
            PlayerInput((char)msg.ch);
        }
        if (msg.message == WM_KEYDOWN)
        {
            switch (msg.vkcode)
            {
            case VK_RETURN:
                
                if (editingName)
                {
                    PlayerSave();
                    editingName = false;
                }
                else
                {
                    editingName= true;
                    PlayerClear();
                }

                break;
            case VK_UP:
                settingSelect--;
                if (settingSelect < 0)
                    settingSelect = 2;
                break;
            case VK_DOWN:
                settingSelect++;
                if (settingSelect > 2)
                    settingSelect = 0;
                break;
            case VK_SPACE:
                scene = MENU;
                break;
            case VK_ESCAPE:
                scene = MENU;
                break;
            }
        }

        if (msg.message == WM_LBUTTONDOWN)
        {
            int x = msg.x;
            int y = msg.y;

            for (int i = 0; i < 3; i++)
            {
                int by = 220 + i * 70;

                if (x > GAME_WIDTH + 40 && x < GAME_WIDTH + 240 &&
                    y > by && y < by + 50)
                {
                    settingSelect = i;
                    gameSpeed = speedList[i];
                }
            }

            if (x > GAME_WIDTH + 40 && x < GAME_WIDTH + 240 &&
                y>440 && y < 490)
            {
                scene = MENU;
            }

        }
        FlushBatchDraw();
    }
}

void Ranking()
{
    // 使用主菜单相同的背景与风格，并设置文字背景透明
    cleardevice();

    setbkcolor(RGB(250,245,240));
    cleardevice();
    setbkmode(TRANSPARENT);

    // 装饰圆点（与主菜单一致）
    setfillcolor(RGB(255,120,120)); solidcircle(80,80,8);
    setfillcolor(RGB(120,200,120)); solidcircle(720,100,8);
    setfillcolor(RGB(120,180,255)); solidcircle(700,430,8);

    RankShow();


    ExMessage msg;


    if (peekmessage(&msg, EM_MOUSE))
    {
        if (msg.message == WM_LBUTTONDOWN)
        {
            if (msg.x > 250 &&
                msg.x < 450 &&
                msg.y>350 &&
                msg.y < 400)
            {
                flushmessage();
                scene = MENU;
            }
        }
    }
}

