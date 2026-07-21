#include "BGM.h"

#include <windows.h>
#include <mmsystem.h>

#pragma comment(lib,"winmm.lib")

bool bgmPlaying = false;

void BGMPlay()
{
	if (bgmPlaying) {
		return;
	}

	mciSendString(
		"open main_theme.mp3 alias gamebgm",
		NULL,
		0,
		NULL
	);

	mciSendString(
		"play gamebgm repeat",
		NULL,
		0,
		NULL
	);

	bgmPlaying = true;
}

void BGMStop()
{
	mciSendString(
		"stop gamebgm",
		NULL,
		0,
		NULL
	);

	mciSendString(
		"close gamebgm",
		NULL,
		0,
		NULL
	);

	bgmPlaying = false;
}

void DeathSoundPlay()
{
	mciSendString(
		"open death.wav alias deathsound",
		NULL,
		0,
		NULL
	);

	mciSendString(
		"play deathsound",
		NULL,
		0,
		NULL
	);
}