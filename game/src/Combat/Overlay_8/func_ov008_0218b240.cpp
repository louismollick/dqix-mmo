#if defined(jpn)
#define R(j,u) (j)
#define func_ov013_021864f0 func_ov013_02187820
#define func_ov013_0218678c func_ov013_02187ab8
#define func_ov013_0218683c func_ov013_02187b68
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

struct TextWindowManager_0205d6a0;
extern "C" void CloseTextWindows_0205d6a0(TextWindowManager_0205d6a0*, int);
extern "C" void* func_020d6c00();
struct GlobalFlags_02038598_4;
extern "C" void ClearGlobalFlags_020466f4(GlobalFlags_02038598_4*, unsigned int);

struct Struct_ov008_0218b240 {
    char unknown_0_[R(0xe95,0xe99)];
    unsigned char state_e99_;
    unsigned char step_e9a_;
    unsigned char viewState_e9b_;
    unsigned char viewStep_e9c_;
    char unknown_e9d_[0xea0 - 0xe9d];
    int stringLoadTaskId_ea0_;
    int bgLoadTaskId_ea4_;
    int spriteLoadTaskId_ea8_;
    char unknown_eac_[R(4,0xeb4 - 0xeac)];
    int accoladeNamesLoadTaskId_eb4_;
    char unknown_eb8_[0xec0 - 0xeb8];
    unsigned char isBattleRecordsVisible_ec0_0_ : 1;
    unsigned char unknown_ec0_1_ : 1;
    unsigned char unknown_ec0_2_ : 1;
    unsigned char isForceClosed_ec0_3_ : 1;
    unsigned char unknown_ec0_4_ : 4;
};

// USA: ForceCloseBattleRecordsDialog_ov008_0218b240
extern "C" ARM void ForceCloseBattleRecordsDialog_ov008_0218b240(Struct_ov008_0218b240* battleRecordsDialog) {
    if (battleRecordsDialog->isForceClosed_ec0_3_) return;

    GameState::GetInstance();
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();

    battleRecordsDialog->isBattleRecordsVisible_ec0_0_ = 0;
    CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)((char*)battleRecordsDialog + 0x18), 1);

    battleRecordsDialog->state_e99_ = 2;
    battleRecordsDialog->step_e9a_ = 0;
    battleRecordsDialog->viewState_e9b_ = 2;
    battleRecordsDialog->viewStep_e9c_ = 0;

    void* globalFlags = func_020d6c00();
    ClearGlobalFlags_020466f4((GlobalFlags_02038598_4*)globalFlags, 0x2f);
    ClearFlags00(GetGameResources(), 0x10);

    backgroundLoader->RemoveTask(battleRecordsDialog->stringLoadTaskId_ea0_);
    backgroundLoader->RemoveTask(battleRecordsDialog->accoladeNamesLoadTaskId_eb4_);
    backgroundLoader->RemoveTask(battleRecordsDialog->bgLoadTaskId_ea4_);
    backgroundLoader->RemoveTask(battleRecordsDialog->spriteLoadTaskId_ea8_);

    battleRecordsDialog->stringLoadTaskId_ea0_ = -1;
    battleRecordsDialog->accoladeNamesLoadTaskId_eb4_ = -1;
    battleRecordsDialog->bgLoadTaskId_ea4_ = -1;
    battleRecordsDialog->spriteLoadTaskId_ea8_ = -1;

    battleRecordsDialog->isForceClosed_ec0_3_ = 1;
}
