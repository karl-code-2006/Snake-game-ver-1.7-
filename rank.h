#ifndef RANK_H
#define RANK_H

#define MAX_RANK 100

struct RankData
{
	char name[20];
	int score;
};

void  SaveRank(const char name[], int score);
void  RankShow();


#endif
#include<stdio.h>
#include<string.h>
#include<graphics.h>



