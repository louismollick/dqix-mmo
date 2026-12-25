#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

extern "C" void* func_0202ae24(void);
extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState* gameState, int index);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

struct Struct_ov017_021c9e00 {
    unsigned char memberIndex_0_0_ : 3;
    unsigned char updateDeathState_0_3_ : 1;
    unsigned char recalculateStats_0_4_ : 1;
    unsigned char redrawPanels_0_5_ : 1;
    unsigned char unknown_1_;
    unsigned short currHP_2_;
    unsigned short maxHP_4_;
    unsigned short currMP_6_;
    unsigned short maxMP_8_;
    int statusFlags_c_;
};

struct Struct_ov017_021c9e00_2 {
    unsigned char unknown_0_;
    unsigned char unknown_1_[3];
    struct Struct_ov017_021c9e00 unknown_4_;
};

// USA: QueuePartyMemberStatusPacket_ov017_021c9e00
extern "C" ARM void QueuePartyMemberStatusPacket_ov017_021c9e00(int memberIndex, int updateDeathState, int recalculateStats, int redrawPanels) {
    void* var0 = func_0202ae24();
    GameState* var1 = GameState::GetInstance();

    int var2 = (memberIndex >= 0) && (memberIndex <= 3);
    if (!var2) {
        return;
    }

    GameObject* var3 = GetPartyMemberBaseByIndex_0200ff1c(var1, memberIndex);
    if (var3 == NULL) {
        return;
    }

    struct Struct_ov017_021c9e00_2 var4;
    struct Struct_ov017_021c9e00* var5 = &var4.unknown_4_;
    var4.unknown_0_ = 4;
    var5->memberIndex_0_0_ = memberIndex;
    var5->currHP_2_ = *(unsigned short*)(*(char**)((char*)var3 + 0x130) + 4);
    var5->currMP_6_ = *(unsigned short*)(*(char**)((char*)var3 + 0x130) + 6);
    var5->maxHP_4_ = *(unsigned short*)(*(char**)((char*)var3 + 0x134) + 0x30);
    var5->maxMP_8_ = *(unsigned short*)(*(char**)((char*)var3 + 0x134) + 0x32);
    var5->unknown_1_ = *(unsigned char*)(*(char**)((char*)var3 + 0x130) + 8);
    var5->statusFlags_c_ = *(int*)(*(char**)((char*)var3 + 0x130));
    var5->updateDeathState_0_3_ = updateDeathState;
    var5->recalculateStats_0_4_ = recalculateStats;
    var5->redrawPanels_0_5_ = redrawPanels;

    QueueOutgoingPacket_0205e330(var0, &var4, 0);
}
