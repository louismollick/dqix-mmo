#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

extern "C" int GetFontLoader_02094a00(void);
extern "C" void CancelFontLoad_02094ab0(void);
extern "C" void EnablePlayerControl_020397c0(void* object);
extern "C" void* func_020d6c00(void);

struct GlobalFlags_02038598_4;
extern "C" void ClearGlobalFlags_020466f4(struct GlobalFlags_02038598_4* globalFlags, unsigned int mask);

extern "C" int GetFollowCamera_020100f8(char* gameState);
extern "C" void EnableCameraTurning_020a27ac(void* camera);
extern "C" void DisableInputForDuration_020e1154(void* durationMs);

struct Struct_020e455c {
    unsigned char unknown_0_0_ : 2;
    unsigned char unknown_0_2_ : 6;
};

struct Struct_020e455c_2 {
    char unknown_0_[0x1];
    unsigned char isFinished_1_;
    char unknown_2_[0xc - 0x2];
    short loadTaskId_c_;
};

// USA: FinishGrottoBossIntro_020e455c
extern "C" ARM void FinishGrottoBossIntro_020e455c(struct Struct_020e455c_2* task) {
    GameState* gameState = GameState::GetInstance();
    GetFontLoader_02094a00();
    CancelFontLoad_02094ab0();
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    if (currentLeader != 0) {
        EnablePlayerControl_020397c0(currentLeader);
    }
    ClearGlobalFlags_020466f4((struct GlobalFlags_02038598_4*)func_020d6c00(), 2);

    unsigned int mask = 0x1000000;
    int i;
    for (i = 0; i < 4; i++) {
        GameObject* partyMember = gameState->GetPartyMemberByIndex(i);
        if (partyMember != 0) {
            ((Object3D*)((unsigned char*)partyMember))->DisableFlag(mask);
            ((struct Struct_020e455c*)((char*)partyMember + 0xc1))->unknown_0_0_ &= ~2;
        }
    }

    if (task->loadTaskId_c_ >= 0) {
        int loader = (int)BackgroundLoader::GetInstance();
        ((BackgroundLoader*)(loader))->RemoveTask((int)(task->loadTaskId_c_));
        task->loadTaskId_c_ = -1;
    }

    EnableCameraTurning_020a27ac((void*)GetFollowCamera_020100f8((char*)gameState));
    DisableInputForDuration_020e1154((void*)0x3e8);
    task->isFinished_1_ = 1;
}
