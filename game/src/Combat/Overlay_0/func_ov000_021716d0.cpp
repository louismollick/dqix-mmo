#define LOW_REGION(j, u) (u)
#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/StringList.h"

struct Struct_0201099c_3;
struct Struct_0203c108_3;

struct Struct_ov000_021716d0 {
    char unknown_0_[4];
    unsigned int id_4_0_ : 12;
    unsigned int unknown_5_4_ : 20;
    unsigned int mpCost_8_0_ : 8;
    unsigned int unknown_9_0_ : 24;
    char unknown_c_[0x2c - 0xc];
    unsigned int unknown_2c_0_ : 10;
    unsigned int afterEffectType_2d_2_ : 4;
    unsigned int unknown_2d_6_ : 18;
    char unknown_30_[2];
    short goldCost_32_;
};

struct Struct_ov000_021716d0_2 {
    char unknown_0_[6];
    short currMP_6_;
    signed char windowStack_8_[8];
    signed char windowStackTop_10_;
    char unknown_11_[0x15 - 0x11];
    unsigned char enemyTargetSlot_15_;
    short abilityIndex_16_;
    char unknown_18_[0x1e - 0x18];
    unsigned short actionId_1e_;
};

struct Struct_ov000_021716d0_3 {
    char unknown_0_[0xf6c];
    int gold_f6c_;
};

struct Struct_ov000_021716d0_4 {
    char unknown_0_[4];
    struct Struct_0201099c_3* pStringList_4_;
    Struct_ov000_021716d0_2 commandState_8_;
    char unknown_28_[0x4c - 0x28];
    int memberIndex_4c_;
    char unknown_50_[LOW_REGION(0x1e4, 0x1a4) - 0x50];
    Struct_ov000_021716d0* abilities_1a4_[1];
};

extern "C" void SetSpriteText_0203c108(struct Struct_0203c108_3* spriteText, char* text);
extern "C" int HasZeroMPCost_ov000_02153a8c(GameObject* combatant);
extern "C" int GetSkillAdjustedMPCost_020dd290(void* member, unsigned int mpCost);
extern "C" int func_ov000_02171210(void* arg0, void* arg1);
extern "C" int* FindPanelActionData_ov000_02170cf8(void* panel, int actionId);
extern "C" void __clear(void* arg0, int arg1);
extern "C" void ExpandInflectionTags_020e4864(int text, char* buffer, int isIndefinite, int arg3, int arg4, int grammaticalCase);
extern "C" void CopyCapitalizedText_0206819c(const char* text, char* outText, int font);

extern "C" int PanelAbilityCost(Struct_ov000_021716d0_4* panel, int abilityIndex, int* balance) {
    GameState* gameState = GameState::GetInstance();
    GameObject* member = GetPartyMemberBaseByIndex_0200ff1c(gameState, panel->memberIndex_4c_);
    int cost = panel->abilities_1a4_[abilityIndex]->mpCost_8_0_;
    int available = panel->commandState_8_.currMP_6_;
    if (member != NULL && HasZeroMPCost_ov000_02153a8c(member)) {
        cost = 0;
    } else if (panel->abilities_1a4_[abilityIndex]->mpCost_8_0_ >= 0xff) {
        cost = 1;
    } else {
        cost = GetSkillAdjustedMPCost_020dd290(member, cost);
    }
    if (panel->abilities_1a4_[abilityIndex]->afterEffectType_2d_2_ == 6) {
        Struct_ov000_021716d0_3* party = (Struct_ov000_021716d0_3*)GetParty_02010828(gameState);
        available = party->gold_f6c_;
        cost = panel->abilities_1a4_[abilityIndex]->goldCost_32_;
    }
    *balance = available;
    return cost;
}

// USA: ChoosePanelAbility_ov000_021716d0
extern "C" ARM void ChoosePanelAbility_ov000_021716d0(Struct_ov000_021716d0_4* panel) {
    Struct_ov000_021716d0_2* commandState = &panel->commandState_8_;
    int abilityIndex = commandState->abilityIndex_16_;
    if (panel->abilities_1a4_[abilityIndex] == NULL) {
        commandState->windowStackTop_10_++;
        commandState->windowStack_8_[panel->commandState_8_.windowStackTop_10_] = 0xe;
        commandState->enemyTargetSlot_15_ = 0;
        SetSpriteText_0203c108((struct Struct_0203c108_3*)panel->unknown_50_, (char*)((int)((StringList*)(panel->pStringList_4_))->GetString(5)));
        return;
    }

    int available;
    int cost = PanelAbilityCost(panel, abilityIndex, &available);
    if (available < cost) {
        commandState->windowStackTop_10_++;
        commandState->windowStack_8_[panel->commandState_8_.windowStackTop_10_] = 0x1a;
        return;
    }

    commandState->actionId_1e_ = panel->abilities_1a4_[abilityIndex]->id_4_0_;
    commandState->windowStackTop_10_++;
    commandState->windowStack_8_[commandState->windowStackTop_10_] = func_ov000_02171210(panel->abilities_1a4_[abilityIndex], panel);
    int* action = FindPanelActionData_ov000_02170cf8(panel, commandState->actionId_1e_);
    if (action == NULL) return;

    char expandedName[0x80];
    __clear(expandedName, 0x80);
    char capitalizedName[0x80];
    __clear(capitalizedName, 0x80);
    ExpandInflectionTags_020e4864(*action, expandedName, 1, 0, 0, 0);
    CopyCapitalizedText_0206819c(expandedName, capitalizedName, 0);
    SetSpriteText_0203c108((struct Struct_0203c108_3*)panel->unknown_50_, capitalizedName);
}
