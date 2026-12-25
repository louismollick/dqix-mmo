#include <globaldefs.h>
#include "GameState/GameState.h"

extern GameState data_020f33d8;

GameState* GameState::GetInstance()
{
	return &data_020f33d8;
}