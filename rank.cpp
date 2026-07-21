#define MAX_RANK 100

#include <stdio.h>
#include <string.h>
#include <graphics.h>
#include "rank.h"


void SaveRank(const char name[], int score)
{
    RankData rank[MAX_RANK];

    int count = 0;


    FILE* fp = fopen("rank.txt", "r");


    if (fp)
    {
        while (count < MAX_RANK &&
            fscanf(fp, "%19s %d",
                rank[count].name,
                &rank[count].score) == 2)
        {
            count++;
        }

        fclose(fp);
    }


    bool found = false;


    for (int i = 0; i < count; i++)
    {
        if (strcmp(rank[i].name, name) == 0)
        {
            found = true;


            if (score > rank[i].score)
            {
                rank[i].score = score;
            }

            break;
        }
    }


    if (!found && count < MAX_RANK)
    {
        strcpy(rank[count].name, name);
        rank[count].score = score;
        count++;
    }



    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            if (rank[j].score < rank[j + 1].score)
            {
                RankData temp = rank[j];
                rank[j] = rank[j + 1];
                rank[j + 1] = temp;
            }
        }
    }



    fp = fopen("rank.txt", "w");


    if (fp)
    {
        for (int i = 0; i < count; i++)
        {
            fprintf(fp,
                "%s %d\n",
                rank[i].name,
                rank[i].score);
        }

        fclose(fp);
    }
}
void RankShow()
{
    RankData rank[100];

    int count = 0;

    FILE* fp = fopen("rank.txt", "r");

    if (fp)
    {
        while (count < 100 &&
            fscanf(fp, "%19s %d",
                rank[count].name,
                &rank[count].score) == 2)
        {
            count++;
        }

        fclose(fp);
    }


    settextcolor(BLACK);
    settextstyle(30, 0, "Arial");

    outtextxy(250, 50, "排行榜");


    if (count == 0)
    {
        settextstyle(20, 0, "Arial");
        outtextxy(250, 150, "暂无记录");
        return;
    }


    settextstyle(20, 0, "Arial");


    for (int i = 0;i < count;i++)
    {
        char text[100];

        sprintf(text,
            "%d. %s   %d",
            i + 1,
            rank[i].name,
            rank[i].score
        );


        outtextxy(
            200,
            120 + i * 40,
            text
        );
    }


    rectangle(250, 350, 450, 400);

    outtextxy(280, 365, "返回");
}