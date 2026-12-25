#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "GameState/GameState.h"
#include "Resource/GameResources.h"


#define BATTLE_BUFFER_FIELD 0x48c

// USA: FreeTreasureMapLanguageData_020a39d8
extern "C" ARM void FreeTreasureMapLanguageData_020a39d8(SafeAllocator* allocator) {
    GameState* gameState = GameState::GetInstance();
    int gameResources = ((int)GetGameResources());
    int languageData = (int)gameState->GetTreasureMapLanguageData();
    allocator->Free(*(void**)(gameResources + 0x4000 + BATTLE_BUFFER_FIELD));
    allocator->Free((void*)languageData);
    gameState->SetTreasureMapLanguageDataPtr(0);
    *(void**)(gameResources + 0x4000 + BATTLE_BUFFER_FIELD) = NULL;
}

