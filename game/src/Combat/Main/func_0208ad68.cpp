#include <globaldefs.h>

#if defined(jpn)
enum { Enum_0208ad68_1744 = 0x4c0 };
#else
enum { Enum_0208ad68_1744 = 0x6d0 };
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
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(int memberIndex, int updateDeathState, int recalculateStats, int redrawPanels);

// USA: func_0208ad68
extern "C" ARM void func_0208ad68(void* arg0, int arg1) {
    GameState* var0 = GameState::GetInstance();
    char* var1 = (char*)GetGameResources() + 0x3000;
    int* var2 = *(int**)(var1 + Enum_0208ad68_1744);
    struct Struct_020482e0* var3 = (struct Struct_020482e0*)var0->GetPartyMemberByIndex(arg1);
    unsigned char var4 = ((unsigned char*)arg0)[5];
    unsigned short var5 = var3->unknown_130_->currHP_4_;
    ReduceHP_020482e0(var3, var4, 0);
    unsigned short var6 = var3->unknown_130_->currHP_4_;
    if (var5 != var6) {
        SetPanelShownOnStatsChange_02026f08((unsigned char*)var2, arg1, 1);
        MarkPartyMemberStatsChanged_02026f20((int)var2, arg1);
    }
    if (IsLocalWirelessOn_0202b7d8((int*)func_0202ae18())) {
        QueuePartyMemberStatusPacket_ov017_021c9e00(arg1, 1, 0, 1);
    }
}
