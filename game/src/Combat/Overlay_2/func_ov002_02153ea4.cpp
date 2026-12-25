#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Party_02048150;

extern "C" int *func_0202ae18(void);
extern "C" int IsInParty_02086ef0(Party_02048150 *party, int objectIndex);
extern "C" int IsLocalWirelessOn_0202b7d8(int *wireless);
extern "C" int HasPartyMemberHP_ov002_02154a34(void *actionContext, int memberIndex);
extern "C" int IsPartyMemberInBattle_ov002_02154b94(void *arg0, int memberIndex);

struct Struct_ov002_02153ea4 {
    unsigned char result_0_;
    unsigned char unknown_1_;
    unsigned short unknown_2_;
    unsigned char unknown_4_;
    unsigned char unknown_5_;
};

struct Struct_ov002_02153ea4_2 {
    unsigned char unknown_0_[2];
    signed char unknown_2_;
    unsigned char unknown_3_;
    signed char unknown_4_[4];
    Struct_ov002_02153ea4 unknown_8_[4];
    Struct_ov002_02153ea4 unknown_20_[4];
};

extern "C" void func_ov002_02153e90(Struct_ov002_02153ea4 *arg0);
extern "C" int ArePartyMembersInSameZone_ov002_02154a6c(void *arg0, int targetIndex, int casterIndex);
extern "C" unsigned short func_ov002_021549c8(void *arg0, int arg1, int arg2, Struct_ov002_02153ea4 *arg3);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(int memberIndex, int updateDeathState, int recalculateStats, int redrawPanels);

// USA: func_ov002_02153ea4
extern "C" ARM int func_ov002_02153ea4(void *arg0, Struct_ov002_02153ea4_2 *arg1, int arg2, int arg3) {
    if (arg1 == 0) return 0;
    if (arg2 == 0) return 0;
    Party_02048150 *var0 = (Party_02048150 *)GetParty_02010828(GameState::GetInstance());
    int *var1                         = func_0202ae18();
    int var2                    = 0;
    Struct_ov002_02153ea4 *var3         = arg1->unknown_8_;
    if (arg3) var3 = arg1->unknown_20_;
    for (int var4 = 0; var4 < 4; var4++) {
        func_ov002_02153e90(&var3[var4]);
    }
    for (int var5 = 0; var5 < arg1->unknown_3_; var5++) {
        Struct_ov002_02153ea4 *var6 = &var3[var5];
        int var7           = arg1->unknown_4_[var5];
        if (!IsInParty_02086ef0(var0, var7)) var6->unknown_4_ = 1;
        if (!ArePartyMembersInSameZone_ov002_02154a6c(arg0, var7, arg1->unknown_2_)) {
            var6->result_0_ = 1;
            continue;
        }
        if (IsPartyMemberInBattle_ov002_02154b94(arg0, var7)) {
            var6->result_0_ = 2;
            continue;
        }
        if (!HasPartyMemberHP_ov002_02154a34(arg0, var7)) continue;
        if (var6->unknown_4_) {
            var6->unknown_2_ = 1;
            var6->result_0_ = 3;
        } else {
            var6->unknown_2_ = func_ov002_021549c8(arg0, var7, 2, var6);
        }
        if (var6->result_0_ == 0) continue;
        if (IsLocalWirelessOn_0202b7d8(var1) && IsInParty_02086ef0(var0, var7)) {
            QueuePartyMemberStatusPacket_ov017_021c9e00(var7, 0, 0, 1);
        }
        var2 = 1;
    }
    return var2;
}
