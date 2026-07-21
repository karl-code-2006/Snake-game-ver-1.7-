#include "snake.h"


#define SIZE 20


static SnakeBody snake[100];

static int length;

static int dx;
static int dy;



void SnakeInit()
{
    length=3;

    dx=1;
    dy=0;


    snake[0].x=320;
    snake[0].y=240;


    snake[1].x=300;
    snake[1].y=240;


    snake[2].x=280;
    snake[2].y=240;
}



void SnakeMove()
{
    int i;


    for(i=length-1;i>0;i--)
        snake[i]=snake[i-1];


    snake[0].x += dx * SIZE;
    snake[0].y += dy * SIZE;
}



void SnakeGrow()
{
    if (length < 100) {

		snake[length] = snake[length - 1]; // Add a new segment at the tail

        length++;
    }
}



void SnakeChangeDirection(int x,int y)
{
	if (x == -1 && dx == 1)
		return;
	if (x == 1 && dx == -1)
		return;
	if (y == -1 && dy == 1)
		return;
	if (y == 1 && dy == -1)
		return;
	dx = x;
	dy = y;

}



int SnakeCheckSelf()
{
    int i;

    for(i=1;i<length;i++)
    {
        if(snake[0].x==snake[i].x &&
           snake[0].y==snake[i].y)
            return 1;
    }

    return 0;
}


SnakeBody* SnakeGetBody()
{
    return snake;
}


int SnakeGetLength()
{
    return length;
}
