#include "render.h"

#include "../Snake/snake.h"
#include "../Food/food.h"
#include "../Score/score.h"
#include "../Player/player.h"
#include "../GameConfig.h/gameconfig.h"

#include <graphics.h>

char playerText[64];


void DrawBox(int x1,int y1,int x2,int y2)
{
    setlinecolor(RGB(192,192,192));
    setlinestyle(PS_SOLID,2);
    rectangle(x1,y1,x2,y2);
}

void RenderDraw()
{
    cleardevice();

    // 游戏背景 - 使用与主菜单一致的浅色调并启用透明文字背景
    setbkcolor(RGB(250,245,240));
    cleardevice();
    setbkmode(TRANSPARENT);

    // 装饰圆点（风格与主菜单一致）
    setfillcolor(RGB(255,120,120)); solidcircle(80,80,8);
    setfillcolor(RGB(120,200,120)); solidcircle(720,100,8);
    setfillcolor(RGB(120,180,255)); solidcircle(700,430,8);

    // 游戏可视区域（左侧）保持清晰背景
    setfillcolor(RGB(235, 235, 235));
    solidrectangle(
        0,
        0,
        GAME_WIDTH,
        GAME_HEIGHT
    );

    // 右侧信息栏使用圆角面板以契合主菜单风格
    setfillcolor(RGB(245,245,245));
    setlinecolor(RGB(200,200,200));
    solidroundrect(
        GAME_WIDTH + 10,
        10,
        WINDOW_WIFTH - 10,
        WINDOW_HEIGHT - 10,
        16,
        16
    );

    // 内部分隔线
    setlinestyle(PS_SOLID, 1);

    // 食物
    Food food=FoodGet();
    setfillcolor(RGB(50,200,80));
    solidcircle(food.x+BLOCK_SIZE/2,
                food.y+BLOCK_SIZE/2,
                BLOCK_SIZE/2);

    // snake
    SnakeBody* body = SnakeGetBody();

    for (int i = 0;i < SnakeGetLength();i++)
    {
        if (i == 0)
        {
            setfillcolor(RGB(220, 50, 50));
            solidrectangle(body[i].x, body[i].y,
                body[i].x + BLOCK_SIZE,
                body[i].y + BLOCK_SIZE);

            // eyes
            setfillcolor(BLACK);
            solidcircle(body[i].x + 6, body[i].y + 6, 2);
            solidcircle(body[i].x + 14, body[i].y + 6, 2);
        }
        else
        {
            setfillcolor(RGB(200, 80, 80));
            solidrectangle(body[i].x, body[i].y,
                body[i].x + BLOCK_SIZE,
                body[i].y + BLOCK_SIZE);
        }
    }


    // 右侧信息栏
    setfillcolor(RGB(245,245,245));
    solidrectangle(
        GAME_WIDTH,
        0,
        WINDOW_WIFTH,
        WINDOW_HEIGHT
    );


    settextcolor(RGB(40, 40, 40));
    settextstyle(
        30,
        0,
        "Arial"
    );

    settextcolor(RGB(40, 40, 40));

    outtextxy(GAME_WIDTH+45,
        35,
        "游戏状态");


    char text[64];

    // 分数放大，避免看不清
    settextstyle(
        26,
        0,
        "Arial");
    outtextxy(
        GAME_WIDTH+40,
        100,
        "当前得分"
    );

    wsprintf(
        playerText,
        "    %s",
        PlayerGetName()
    );

    DrawBox(GAME_WIDTH+30,120,760,190);

    wsprintf(text,"%d",ScoreGet());

    settextstyle(32,0,"Arial");
    settextcolor(RGB(40,40,0));
    outtextxy(GAME_WIDTH+70,130,text);

    // 最高得分模块（下方，留出更大间距）
    DrawBox(GAME_WIDTH+30,205,760,275);
    settextstyle(20,0,"Arial");
    settextcolor(RGB(80,80,80));
    outtextxy(GAME_WIDTH+40,210,"最高得分");
    wsprintf(text, "%d", HighScoreGet());
    settextstyle(28,0,"Arial");
    settextcolor(RGB(40,40,0));
    outtextxy(GAME_WIDTH+70,235,text);

    // 玩家信息模块（继续往下，保证行距）
    settextstyle(20,0,"Arial");
    settextcolor(RGB(40,40,40));
    outtextxy(GAME_WIDTH+40,290,"玩家名");
    wsprintf(playerText, "    %s", PlayerGetName());
    outtextxy(GAME_WIDTH+40,320, PlayerGetName());

    // 操作提示（放置于信息栏下部，增大行距）
    outtextxy(GAME_WIDTH+40,360,"操作");
    settextstyle(20,0,"Arial");
    outtextxy(GAME_WIDTH+40,395,"方向键：移动");
    outtextxy(GAME_WIDTH+40,425,"空格：暂停");
    outtextxy(GAME_WIDTH+40,455,"Esc：菜单");


    FlushBatchDraw();
}
