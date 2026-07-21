
#pragma once


typedef struct
{
    int x;
    int y;

}SnakeBody;


void SnakeInit();

void SnakeMove();

void SnakeGrow();

void SnakeChangeDirection(int x,int y);

int SnakeCheckSelf();

SnakeBody* SnakeGetBody();

int SnakeGetLength();
