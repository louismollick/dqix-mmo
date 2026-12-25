#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Combat/MapDisplay.h"
#include "Combat/CombatantRecovery.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_02046708 func_02047528
#endif

struct Struct_020fdcb0_3 {
    int currHP_0_;
    int currMP_4_;
    int maxHP_8_;
    int maxMP_c_;
    int vocation_10_;
    unsigned char level_14_;
    unsigned char unknown_15_[3];
    int statusFlags_18_;
    unsigned char hasStatsChanged_1c_;
    unsigned char hasLabelChanged_1d_;
    unsigned char isNextChangeIgnored_1e_;
    unsigned char unknown_1f_;
};
struct Struct_020fdc60_3 { unsigned char unknown_0_[0x14]; };
struct Struct_02022dc8 {
#if defined(jpn)
    unsigned char unknown_0_[0x8b8];
#else
    unsigned char unknown1_0_[0x950];
#endif
    int vocation_950_;
};
struct Struct_02022dc8_2 : GameObject {
#if defined(jpn)
    unsigned char unknown_13c_[0x144 - 0x13c];
#else
    unsigned char unknown1_13c_[0x150 - 0x13c];
#endif
    Struct_02022dc8* pPartyMemberData_150_;
    unsigned char unknown_154_[0x38];
    unsigned int memberFlags_18c_;
};
struct GlobalFlags_02012de8;
struct Struct_020214f0;
extern Struct_020fdcb0_3 gPartyStatsCache_020fdcb0[4];
extern Struct_020fdc60_3 gPartyMemberPanels_020fdc60[4];
extern "C" void func_0201f9b8(Struct_020fdcb0_3*);
extern "C" void func_0201f9e8(Struct_020fdc60_3*);
extern "C" unsigned short GetLevel_0202053c(void*);
extern "C" GlobalFlags_02012de8* func_020d6c00(void);
extern "C" int func_02046708(GlobalFlags_02012de8*, unsigned int);
#if defined(jpn)
extern "C" void func_02022644(Struct_02020554*);
#else
extern "C" void func_02022bb0(Struct_02020554*);
#endif
extern "C" void UpdateTreasureMapInfoMinimapLoad_020e0688(Struct_02020554*);
extern "C" void func_02026694(Struct_02020554*);
extern "C" void UpdateMapDisplayLoad_020214f0(Struct_020214f0*);
extern "C" void UpdatePartyMapIcons_02026bdc(Struct_02020554*, int);

// USA: UpdateSubScreenDisplay_02022dc8
extern "C" ARM void UpdateSubScreenDisplay_02022dc8(Struct_02020554* subScreenDisplay) {
    GameState* gameState = GameState::GetInstance();
    for (int i = 0; i < 4; ++i) {
        if (!gameState->GetPartyMemberByIndex(i)) func_0201f9b8(&gPartyStatsCache_020fdcb0[i]);
    }
    int partyCount = subScreenDisplay->partyCount_75c_;
    if (partyCount) {
        for (int i = partyCount; i < 4; ++i) func_0201f9e8(&gPartyMemberPanels_020fdc60[i]);
    }
    for (int i = 0; i < subScreenDisplay->partyCount_75c_; ++i) {
        int memberIndex = subScreenDisplay->partyOrder_758_[i];
        unsigned char memberBit = 1 << memberIndex;
        Struct_020fdcb0_3* stats = &gPartyStatsCache_020fdcb0[memberIndex];
        Struct_02022dc8_2* member = (Struct_02022dc8_2*)gameState->GetPartyMemberByIndex(memberIndex);
        if (!member || !(subScreenDisplay->panelUpdateMask_55d_ & memberBit)) continue;
        int currHP = member->unknown_ac_.unknown_84_->unknown_4_;
        int maxHP = member->baseStats_->primaryStats.maxHP;
        int currMP = member->unknown_ac_.unknown_84_->unknown_6_;
        int maxMP = member->baseStats_->primaryStats.maxMP;
        int vocation = member->pPartyMemberData_150_->vocation_950_;
        unsigned char level = GetLevel_0202053c(member);
        int statusFlags = member->unknown_ac_.unknown_84_->unknown_0_;
        stats->hasLabelChanged_1d_ |= stats->vocation_10_ != vocation;
        stats->hasLabelChanged_1d_ |= stats->level_14_ != level;
        stats->hasLabelChanged_1d_ |= stats->statusFlags_18_ != statusFlags;
        if (stats->currHP_0_ >= 0) {
            stats->hasStatsChanged_1c_ |= stats->hasLabelChanged_1d_;
            stats->hasStatsChanged_1c_ |= stats->currHP_0_ != currHP;
            stats->hasStatsChanged_1c_ |= stats->currMP_4_ != currMP;
            stats->hasStatsChanged_1c_ |= stats->maxHP_8_ != maxHP;
            stats->hasStatsChanged_1c_ |= stats->maxMP_c_ != maxMP;
        }
        stats->currHP_0_ = currHP;
        stats->currMP_4_ = currMP;
        stats->maxHP_8_ = maxHP;
        stats->maxMP_c_ = maxMP;
        stats->vocation_10_ = vocation;
        stats->level_14_ = level;
        stats->statusFlags_18_ = statusFlags;
        if (stats->currHP_0_ > 0) member->memberFlags_18c_ &= ~1;
        if (stats->isNextChangeIgnored_1e_) {
            stats->hasStatsChanged_1c_ = 0;
            stats->isNextChangeIgnored_1e_ = 0;
        }
    }
    if (func_02046708(func_020d6c00(), 1)) {
#if defined(jpn)
        func_02022644(subScreenDisplay);
#else
        func_02022bb0(subScreenDisplay);
#endif
    } else {
        if (subScreenDisplay->isMinimapLoadPending_9c5_ && subScreenDisplay->isTreasureMapInfoVisible_764_) UpdateTreasureMapInfoMinimapLoad_020e0688(subScreenDisplay);
        if (subScreenDisplay->isTreasureMarkerLoadPending_9b8_) func_02026694(subScreenDisplay);
        if (subScreenDisplay->isLoading_9c3_) UpdateMapDisplayLoad_020214f0((Struct_020214f0*)subScreenDisplay);
        else UpdatePartyMapIcons_02026bdc(subScreenDisplay, 1);
    }
}
