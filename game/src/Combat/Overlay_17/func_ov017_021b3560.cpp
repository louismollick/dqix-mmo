#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct Struct_020534ac;
extern "C" int func_02053c6c(unsigned char* arg0);
struct Struct_02082828_2;
extern "C" void func_02083508(struct Struct_02082828_2* arg0);
extern "C" int func_020deef4(int arg0, int arg1, int arg2, short* arg3, short arg4);

extern "C" {
    void GetPartyMemberModelParts_02072afc(int memberIndex, int* partObjectIndices, short* partModelIds);
    void SetEquippedItem_02052d7c(void* gameObject, int slot, int itemId);
}

struct Struct_ov017_021d6b74 { int slot_0_; int unknown_4_; };
extern struct Struct_ov017_021d6b74 data_ov017_021d6b78[];
extern struct Struct_ov017_021d6b74 gEquipmentSlotPartSlotPairs_ov017_021d6b74[];

struct Struct_ov017_021b3560 {
    unsigned char unknown_0_[8];
    short memberIndex_8_;
    char unknown_a_[6];
    int loadTaskId_10_;
};

// USA: LoadPartyMemberEquipmentData_ov017_021b3560
extern "C" ARM int LoadPartyMemberEquipmentData_ov017_021b3560(struct Struct_ov017_021b3560* task) {
    GameState* gameState = GameState::GetInstance();
    int loader = (int)BackgroundLoader::GetInstance();
    if (!((BackgroundLoader*)(loader))->GetTaskStatus((int)(task->loadTaskId_10_))) {
        return 0;
    }

    GameObject* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, task->memberIndex_8_);
    if (!partyMemberBase) {
        return 0;
    }

    void* memberData = (void*)func_02053c6c((unsigned char*)partyMemberBase);
    if (!memberData) {
        return 0;
    }

    int partObjectIndices[11];
    short partModelIds[12];
    GetPartyMemberModelParts_02072afc(task->memberIndex_8_, partObjectIndices, partModelIds);

    int fileData, fileSize;
    ((BackgroundLoader*)((struct Struct_020534ac*)loader))->GetLoadedFileByID((int)(task->loadTaskId_10_), (void**)(&fileData), (unsigned int*)(&fileSize));
    func_02083508((struct Struct_02082828_2*)memberData);
    func_020deef4((int)((char*)memberData + 0x194), fileData, fileSize, partModelIds, 11);
    ((BackgroundLoader*)(loader))->RemoveTask((int)(task->loadTaskId_10_));
    task->loadTaskId_10_ = -1;

    int i;
    for (i = 0; gEquipmentSlotPartSlotPairs_ov017_021d6b74[i].slot_0_ >= 0; i++) {
        int partSlot = data_ov017_021d6b78[i].slot_0_;
        short loadedItemId = *(short*)((char*)memberData + partSlot * 0x20 + 0x1ac);
        if (loadedItemId != partModelIds[partSlot]) {
            SetEquippedItem_02052d7c(partyMemberBase, gEquipmentSlotPartSlotPairs_ov017_021d6b74[i].slot_0_, -1);
        }
    }
    return 1;
}
