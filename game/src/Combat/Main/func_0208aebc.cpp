#include <globaldefs.h>

#if defined(jpn)
enum { Enum_0208aebc_1744 = 0x4c0 };
#else
enum { Enum_0208aebc_1744 = 0x6d0 };
#endif

#include "GameState/GameState.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_020482e0_2 {
    unsigned int statusFlags_0_;
    unsigned short currHP_4_;
};
struct Struct_020482e0 {
    char unknown_0_[0x130];
    struct Struct_020482e0_2* unknown_130_;
};
extern "C" int ReduceHP_020482e0(struct Struct_020482e0* member, int amount, int canKill);

extern "C" void SetPanelShownOnStatsChange_02026f08(unsigned char* subScreenDisplay, int memberIndex, int isShown);
extern "C" void MarkPartyMemberStatsChanged_02026f20(int subScreenDisplay, int memberIndex);

extern "C" void* func_0202ae18(void);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(int memberIndex, int updateDeathState, int recalculateStats, int redrawPanels);

// USA: func_0208aebc
extern "C" ARM void func_0208aebc(void* arg0, int arg1) {
    GameState* var0 = GameState::GetInstance();
    char* var1 = (char*)GetGameResources() + 0x3000;
    struct Struct_020482e0* var2;
    void* var3;
    int* var4;
    unsigned short var5;

    var4 = *(int**)(var1 + Enum_0208aebc_1744);
    var2 = (struct Struct_020482e0*)var0->GetPartyMemberByIndex(arg1);
    var3 = func_0202ae18();
    var5 = var2->unknown_130_->currHP_4_;

    if (IsNotLocalWirelessGuest_0202c508(var3) == 0) {
        var2->unknown_130_->currHP_4_ = 1;
    } else {
        unsigned char var6 = ((unsigned char*)arg0)[5];
        ReduceHP_020482e0(var2, var6, 0);
    }

    unsigned short var7 = var2->unknown_130_->currHP_4_;
    if (var5 != var7) {
        SetPanelShownOnStatsChange_02026f08((unsigned char*)var4, arg1, 1);
        MarkPartyMemberStatsChanged_02026f20((int)var4, arg1);
    }

    if (IsLocalWirelessOn_0202b7d8((int*)var3)) {
        QueuePartyMemberStatusPacket_ov017_021c9e00(arg1, 1, 0, 1);
    }
}
