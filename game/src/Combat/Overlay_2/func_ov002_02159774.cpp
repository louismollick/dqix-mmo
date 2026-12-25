#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Combat/CombatantRecovery.h"

extern "C" int IsPartyMemberReachable_020dc920(int memberIndex, int isWirelessStatusChecked, int isPairedZoneAllowed, int isBenediction);
extern "C" int func_ov017_0218b628(signed char arg0);
extern int gPartyStatsCache_020fdcb0[][8];

struct Struct_ov002_02159774 {
#if defined(jpn)
    unsigned char unknown_0_[0x10];
#else
    unsigned char unknown1_0_[0x34];
#endif
    unsigned short currHP_34_;
    unsigned short maxHP_36_;
    unsigned char unknown_38_[4];
};

// USA: GetPartyMemberTextColor_ov002_02159774
extern "C" ARM int GetPartyMemberTextColor_ov002_02159774(char *menu, int memberIndex, int isTargetWindow, int isWirelessStatusChecked, unsigned char isPairedZoneAllowed) {
#if defined(jpn)
    enum { Enum_ov002_02159774_7206 = 0x1aee, Enum_ov002_02159774_9340 = 0x22ac, Enum_ov002_02159774_7096 = 0x1a80, Enum_ov002_02159774_6832 = 0x1a08 };
#else
    enum { Enum_ov002_02159774_7206 = 0x1c26, Enum_ov002_02159774_9340 = 0x247c, Enum_ov002_02159774_7096 = 0x1bb8, Enum_ov002_02159774_6832 = 0x1ab0 };
#endif
    GameObject *member;
    float currHP, maxHP, hpRatio;
    int color;
    member = GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), memberIndex);
    if (member == 0) return 3;
    if (isTargetWindow) {
        int isBenediction = 0;
        if (*(short *) (menu + Enum_ov002_02159774_7206) == 0xd1) isBenediction = 1;
        if (IsPartyMemberReachable_020dc920(memberIndex & 0xff, isWirelessStatusChecked, isPairedZoneAllowed, isBenediction) == 0) return 3;
    }
    int *stats = gPartyStatsCache_020fdcb0[member->obj3D_.unknown_4_];
    currHP    = (float) stats[0];
    maxHP    = (float) stats[2];
    if ((*(int *) (menu + Enum_ov002_02159774_9340) & 1) || *(int *) (menu + Enum_ov002_02159774_7096) == 4) {
        if (func_ov017_0218b628(memberIndex)) {
            currHP = (float) (int) member->unknown_ac_.unknown_84_->unknown_4_;
            maxHP = (float) (int) member->baseStats_->primaryStats.maxHP;
        } else {
            Struct_ov002_02159774 *entry = &((Struct_ov002_02159774 *) (menu + Enum_ov002_02159774_6832))[member->obj3D_.unknown_4_];
            currHP             = (float) (unsigned int) entry->currHP_34_;
            maxHP             = (float) (unsigned int) entry->maxHP_36_;
        }
    }
    hpRatio = 0.0f;
    if (currHP > 0.0f && maxHP > 0.0f) hpRatio = currHP / maxHP;
    color = 0xf;
    if (hpRatio <= 0.0f)
        color = 9;
    else if (hpRatio <= 0.08f)
        color = 0xb;
    else if (hpRatio <= 0.25f)
        color = 0xd;
    return color;
}
