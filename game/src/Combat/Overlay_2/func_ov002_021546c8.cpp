#include "GameState/GameState.h"
#include <globaldefs.h>

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void *func_0202ae18(void);
extern "C" void func_ov002_02153e90(void *arg0);
extern "C" int ArePartyMembersInSameZone_ov002_02154a6c(void *arg0, int targetIndex, int casterIndex);
extern "C" int IsPartyMemberInBattle_ov002_02154b94(void *arg0, int memberIndex);
extern "C" GameObject *GetPartyMemberBaseByIndex_0200ff1c(GameState *gameState, int index);
extern "C" short ApplySeed_02084a64(void *memberData, int actionId);
extern "C" void CalculatePartyMemberStats_02083e28(void *memberData, int outStats);
extern "C" int IsLocalWirelessOn_0202b7d8(int *wireless);
extern "C" void QueuePartyMemberSeedBonusesPacket_ov017_021cf078(int memberIndex, unsigned char vocation, int recalculateStats);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(int memberIndex, int updateDeathState, int recalculateStats, int redrawPanels);

struct Struct_ov002_021546c8 {
    unsigned char unknown_0_;
    char unknown_1_;
    short unknown_2_;
    char unknown_4_[2];
};

struct Struct_ov002_021546c8_2 {
    short unknown_0_;
    signed char unknown_2_;
    unsigned char unknown_3_;
    signed char unknown_4_[4];
    struct Struct_ov002_021546c8 unknown_8_[4];
    struct Struct_ov002_021546c8 unknown_20_[4];
};

// USA: func_ov002_021546c8
extern "C" ARM int func_ov002_021546c8(void *arg0, struct Struct_ov002_021546c8_2 *arg1, void *arg2, int arg3) {
#if defined(jpn)
    enum { Enum_ov002_021546c8_336 = 0x144, Enum_ov002_021546c8_2384 = 0x8b8 };
#else
    enum { Enum_ov002_021546c8_336 = 0x150, Enum_ov002_021546c8_2384 = 0x950 };
#endif
    if (arg1 == NULL) return 0;
    if (arg2 == NULL) return 0;

    GameState *var0              = GameState::GetInstance();
    void *var1                    = func_0202ae18();
    int var2                    = 0;
    struct Struct_ov002_021546c8 *var3 = arg1->unknown_8_;
    if (arg3) var3 = arg1->unknown_20_;

    int var4;
    for (var4 = 0; var4 < 4; var4++) {
        func_ov002_02153e90(&var3[var4]);
    }

    for (var4 = 0; var4 < arg1->unknown_3_; var4++) {
        struct Struct_ov002_021546c8 *var5 = &var3[var4];
        int var6                  = arg1->unknown_4_[var4];
        if (!ArePartyMembersInSameZone_ov002_02154a6c(arg0, var6, arg1->unknown_2_)) {
            var5->unknown_0_ = 1;
            continue;
        }
        if (IsPartyMemberInBattle_ov002_02154b94(arg0, var6)) {
            var5->unknown_0_ = 2;
            continue;
        }
        GameObject *var7 = GetPartyMemberBaseByIndex_0200ff1c(var0, var6);
        if (var7 == NULL) continue;
        var5->unknown_2_ = ApplySeed_02084a64(*(void **) ((char *) var7 + Enum_ov002_021546c8_336), arg1->unknown_0_);
        if (var5->unknown_2_ <= 0) continue;
        var5->unknown_0_ = 3;
        CalculatePartyMemberStats_02083e28(*(void **) ((char *) var7 + Enum_ov002_021546c8_336), 0);
        if (IsLocalWirelessOn_0202b7d8((int *) var1)) {
            QueuePartyMemberSeedBonusesPacket_ov017_021cf078(var6, *(int *) (*(char **) ((char *) var7 + Enum_ov002_021546c8_336) + Enum_ov002_021546c8_2384) & 0xff, 1);
            QueuePartyMemberStatusPacket_ov017_021c9e00(var6, 0, 0, 1);
        }
        var2 = 1;
    }
    return var2;
}
