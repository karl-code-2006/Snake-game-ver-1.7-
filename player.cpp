#include<cstring>
#include<graphics.h>
#include"player.h"
#include<fstream>

char playerName[20] = "Player";

void PlayerInit()
{
	Playerload();
}

const char* PlayerGetName()
{
	return playerName;
}

void PlayerInput(char c)
{
	static bool firstInput = true;

			////回车结束输入
	if (c == '\r')
		{
			PlayerSave();
			firstInput = true;
			return;
		}

	if (c == '\b')
		{
			int	len = strlen(playerName);
			if (len > 0)
				{
					playerName[len - 1] = '\0';
				}
		}
	else
		{
			int	len = strlen(playerName);
			if (len < sizeof(playerName) - 1)
				{
					playerName[len] = c;
					playerName[len + 1] = '\0';
				}
		}
}

void PlayerDraw()
{
	outtextxy(
		50,
		50,
		playerName
	);
}

void PlayerSave()
{
	std::ofstream file("player.txt");
	if (file)
	{
		file << playerName;
	}
}

void Playerload()
{
	std::ifstream file("player.txt");
	if (file)
	{
		file >> playerName;
	}
}


void PlayerClear()
{
	playerName[0] = '\0';
}