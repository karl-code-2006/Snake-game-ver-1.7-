#define _CRT_SECURE_NO_WARNINGS

#include "score.h"
#include "../Player/player.h"

#include <stdio.h>
#include<string.h>

#include<fstream>
#include<iostream>

static int score=0;
static int highScore=0;


void ScoreLoad()
{
    FILE* fp=fopen("highscore.txt","r");

    if(fp)
    {
        if (fscanf(fp, "%d", &highScore) != 1)
        {
			highScore = 0; 
        }

        fclose(fp);
    }
    else
    {
		highScore = 0;
    }
}



void ScoreAdd(int value)
{
    score+=value;

    if (score > highScore)
    {
        highScore = score;
    }
}
void ScoreReset()
{
	score = 0;
}


void ScoreSave()
{
	//printf("score: %d high=%d\n", score, highScore);
    if (score>highScore)
    {
        highScore = score;
    }
    FILE* fp=fopen("highscore.txt","w");
    
    if(fp!=NULL)
    {
       fprintf(fp,"%d",highScore);
       fclose(fp);
     }
}


int ScoreGet()
{
    return score;
}


int HighScoreGet()
{
    return highScore;
}

