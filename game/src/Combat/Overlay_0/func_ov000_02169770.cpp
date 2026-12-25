#include <globaldefs.h>

#if defined(jpn)
#define REGION_OFFSET_0 0x218
#define REGION_OFFSET_1 0x7000
#define REGION_OFFSET_2 0x2c
#define REGION_OFFSET_3 0x30
#define REGION_OFFSET_4 0xb40
#define REGION_OFFSET_5 0x21c
#else
#define REGION_OFFSET_0 0x29c
#define REGION_OFFSET_1 0x6000
#define REGION_OFFSET_2 0xe3c
#define REGION_OFFSET_3 0xe40
#define REGION_OFFSET_4 0x950
#define REGION_OFFSET_5 0x2a0
#endif

#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Util/Random.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif



extern "C" void func_0202ae18(void);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void SeedBattleRandom_ov000_0215faa4(struct Random* random, unsigned int stateHi, unsigned int stateLo);
extern "C" void func_ov000_02169850(void* arg0);
extern "C" void ProcessCombatTurn(void* arg0, void* arg1);
extern "C" void EndBattleRound_ov000_0215e6e8(void* battle);
extern "C" void ClearBattleSceneFlags_ov000_02160fbc(void* battleScene, int flags);
extern "C" void QueueActionDisplayLoad_ov000_02160e48(void* battleScene);
extern "C" void* func_0205ec34(void);
extern "C" void SetFlag_0206df6c(void* flagManager, unsigned char* flags, int flagIndex, int isSet);
extern "C" void* GetParty_02010828(GameState* gameState);
extern "C" void SendReturnZone_ov017_021d0d58(void);

// USA: ProcessBattleTurn_ov000_02169770
extern "C" ARM void ProcessBattleTurn_ov000_02169770(unsigned char* battleScene) {
    GameState* gameState = GameState::GetInstance();
    func_0202ae18();
    void* battle = *(void**)(battleScene + REGION_OFFSET_0);
    GetProtagonistObjectIndex_020100a8(gameState);
    SeedBattleRandom_ov000_0215faa4((struct Random*)battle,
        *(unsigned int*)(battleScene + REGION_OFFSET_1 + REGION_OFFSET_2),
        *(unsigned int*)(battleScene + REGION_OFFSET_1 + REGION_OFFSET_3));
    func_ov000_02169850(battleScene);
    ((class SafeAllocator*)(battleScene + 0x30))->Reset();

    if (*(unsigned char*)(battleScene + 0x5000 + REGION_OFFSET_4) != 2) {
        ProcessCombatTurn(battle, battleScene + 0x30);
        EndBattleRound_ov000_0215e6e8(battle);
    }

    ((class SafeAllocator*)(battleScene + 0x30))->Reset();
    *(unsigned char*)(battleScene + 0x5000 + REGION_OFFSET_4) = 1;
    ClearBattleSceneFlags_ov000_02160fbc(battleScene, 0x800000);
    QueueActionDisplayLoad_ov000_02160e48(battleScene);

    if (*(int*)((char*)*(int**)(battleScene + REGION_OFFSET_5) + 0xc) == 0x19 &&
        *(signed char*)((char*)*(void**)(battleScene + REGION_OFFSET_0) + 0x8e00 + 0x14) == 1) {
        void* flagManager = func_0205ec34();
        SetFlag_0206df6c(flagManager, (unsigned char*)flagManager + 0x8c, 3, 1);
        *(int*)((char*)GetParty_02010828(gameState) + 0x2000 + 0xc94) = 0x6d;
        SendReturnZone_ov017_021d0d58();
    }
}
