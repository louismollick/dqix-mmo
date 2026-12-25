#if defined(jpn)
enum { Enum_ov017_021b3780_336 = 0x144 };
#else
enum { Enum_ov017_021b3780_336 = 0x150 };
#endif

#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "std_library_functions.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

extern "C" int func_02053c6c(unsigned char* arg0);

struct Struct_020534ac;
extern "C" void* func_02099ff0(void* arg0);

struct Struct_0209a088_2;
struct Struct_0209a088 {
    char unknown_0_[0xc];
};
extern "C" void func_0209a088(struct Struct_0209a088* arg0, struct Struct_0209a088_2* arg1);

extern "C" void* func_0209a004(void* arg0, int arg1);

extern "C" void CalculatePartyMemberStats_02083e28(void* memberData, int outStats);

extern unsigned char gBattleParamPartSlots_ov017_021d6b20;

struct Struct_ov017_021b3780 {
    unsigned int params_0_[10];
    short itemId_28_;
    char unknown_2a_[2];
};

struct Struct_ov017_021b3780_2 {
    char unknown_0_[0x8];
    short memberIndex_8_;
    char unknown_a_[6];
    int loadTaskId_10_;
};

// USA: LoadPartyMemberItemBattleParams_ov017_021b3780
extern "C" ARM int LoadPartyMemberItemBattleParams_ov017_021b3780(struct Struct_ov017_021b3780_2* task) {
    GameState* gameState = GameState::GetInstance();
    int loader = (int)BackgroundLoader::GetInstance();
    if (!((BackgroundLoader*)(loader))->GetTaskStatus((int)(task->loadTaskId_10_))) {
        return 0;
    }
    GameObject* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, task->memberIndex_8_);
    if (!partyMemberBase) {
        return 0;
    }
    int memberData = func_02053c6c((unsigned char*)partyMemberBase);
    if (!memberData) {
        return 0;
    }

    int loadTaskId = task->loadTaskId_10_;
    int fileData;
    volatile int fileSize;
    ((BackgroundLoader*)((struct Struct_020534ac*)loader))->GetLoadedFileByID((int)(loadTaskId), (void**)(&fileData), (unsigned int*)((int*)&fileSize));

    struct Struct_0209a088 battleParamTable;
    func_02099ff0(&battleParamTable);
    int fileSizeCopy = fileSize;
    func_0209a088(&battleParamTable, (struct Struct_0209a088_2*)fileData);

    struct Struct_ov017_021b3780* battleParams = (struct Struct_ov017_021b3780*)(*(char**)((char*)partyMemberBase + Enum_ov017_021b3780_336) + 0x2f4);
    unsigned char* partSlots = &gBattleParamPartSlots_ov017_021d6b20;
    int i;
    for (i = 0; i < 8; i++, partSlots++, battleParams++) {
        battleParams->params_0_[0] = 0;
        battleParams->params_0_[1] = 0;
        battleParams->params_0_[2] = 0;
        battleParams->params_0_[3] = 0;
        battleParams->params_0_[4] = 0;
        battleParams->params_0_[5] = 0;
        battleParams->params_0_[6] = 0;
        battleParams->params_0_[7] = 0;
        battleParams->params_0_[8] = 0;
        battleParams->params_0_[9] = 0;
        battleParams->itemId_28_ = -1;

        unsigned char partSlot = *partSlots;
        short itemId = *(short*)((char*)memberData + partSlot * 0x20 + 0x100 + 0xac);
        if (itemId > 0) {
            void* itemBattleParams = func_0209a004(&battleParamTable, itemId);
            if (itemBattleParams) {
                memcpy(battleParams, itemBattleParams, 0x2c);
            }
        }
    }

    ((BackgroundLoader*)(loader))->RemoveTask((int)(loadTaskId));
    task->loadTaskId_10_ = -1;
    CalculatePartyMemberStats_02083e28((void*)memberData, 0);
    return 1;
}
