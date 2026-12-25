#if defined(jpn)
#define LOW_REGION(j, u) (j)
#else
#define LOW_REGION(j, u) (u)
#endif
#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/StringList.h"

extern "C" void* GetZone3D_02012fe4(void);

struct Struct_0201099c_3;

struct Struct_0203c108_3 {
    char unknown_0_[0x14];
    short unknown_14_;
};
extern "C" void SetSpriteText_0203c108(struct Struct_0203c108_3* spriteText, char* text);

extern "C" int HasZeroMPCost_ov000_02153a8c(GameObject* combatant);
extern "C" int GetSkillAdjustedMPCost_020dd290(void* member, unsigned int mpCost);

struct Struct_ov000_02171458_3 {
    int pName_0_;
    unsigned int id_4_0_ : 12;
    unsigned int unknown_5_4_ : 20;
    unsigned int mpCost_8_0_ : 8;
    unsigned int unknown_9_0_ : 24;
};

extern "C" int func_ov000_02171210(struct Struct_ov000_02171458_3* arg0, void* arg1);
extern "C" struct Struct_ov000_02171458_3* FindPanelActionData_ov000_02170cf8(void* panel, int actionId);
extern "C" void* __clear(void* arg0, int arg1);
#if !defined(jpn)
extern "C" void ExpandInflectionTags_020e4864(int text, char* buffer, int isIndefinite, int arg3, int arg4, int grammaticalCase);
#endif
extern "C" void CopyCapitalizedText_0206819c(const char* text, char* outText, int font);

struct Struct_ov000_02171458 {
    char unknown_0_[6];
    short currMP_6_;
    signed char windowStack_8_[8];
    signed char windowStackTop_10_;
    char unknown_11_[0x15 - 0x11];
    unsigned char enemyTargetSlot_15_;
    char unknown_16_[0x18 - 0x16];
    signed char spellIndex_18_;
    char unknown_19_[0x1e - 0x19];
    unsigned short actionId_1e_;
};

struct Struct_ov000_02171458_2 {
    char unknown_0_[4];
    struct Struct_0201099c_3* pStringList_4_;
    struct Struct_ov000_02171458 commandState_8_;
    char unknown_28_[0x4c - 0x28];
    int memberIndex_4c_;
    struct Struct_0203c108_3 commandText_50_;
    char unknown_66_[LOW_REGION(0xdc, 0x9c) - 0x66];
    struct Struct_ov000_02171458_3* spells_9c_[1];
};

// USA: ChoosePanelSpell_ov000_02171458
extern "C" ARM void ChoosePanelSpell_ov000_02171458(struct Struct_ov000_02171458_2* panel) {
    GetZone3D_02012fe4();
    struct Struct_ov000_02171458* commandState = &panel->commandState_8_;
    int spellIndex = commandState->spellIndex_18_;
    if (panel->spells_9c_[spellIndex] == NULL) {
        commandState->windowStackTop_10_++;
        commandState->windowStack_8_[panel->commandState_8_.windowStackTop_10_] = 0xe;
        commandState->enemyTargetSlot_15_ = 0;
        SetSpriteText_0203c108(&panel->commandText_50_, ((char*)((StringList*)(panel->pStringList_4_))->GetString(5)));
        return;
    }
    GameObject* member = GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), panel->memberIndex_4c_);
    int mpCost = panel->spells_9c_[spellIndex]->mpCost_8_0_;
    if (member != NULL && HasZeroMPCost_ov000_02153a8c(member)) {
        mpCost = 0;
    } else if (panel->spells_9c_[spellIndex]->id_4_0_ == 0x28) {
        mpCost = 0x14;
    } else if (panel->spells_9c_[spellIndex]->mpCost_8_0_ >= 0xff) {
        mpCost = 1;
    } else {
        mpCost = GetSkillAdjustedMPCost_020dd290(member, mpCost);
    }
    if (panel->commandState_8_.currMP_6_ < mpCost) {
        commandState->windowStackTop_10_++;
        commandState->windowStack_8_[panel->commandState_8_.windowStackTop_10_] = 0x1a;
        return;
    }
    commandState->actionId_1e_ = panel->spells_9c_[spellIndex]->id_4_0_;
    commandState->windowStackTop_10_++;
    commandState->windowStack_8_[commandState->windowStackTop_10_] = func_ov000_02171210(panel->spells_9c_[spellIndex], panel);
    struct Struct_ov000_02171458_3* action = FindPanelActionData_ov000_02170cf8(panel, commandState->actionId_1e_);
    if (action == NULL) {
        return;
    }
#if defined(jpn)
    SetSpriteText_0203c108(&panel->commandText_50_, (char*)action->pName_0_);
#else
    char expandedName[0x80];
    __clear(expandedName, 0x80);
    char capitalizedName[0x80];
    __clear(capitalizedName, 0x80);
    ExpandInflectionTags_020e4864(action->pName_0_, expandedName, 1, 0, 0, 0);
    CopyCapitalizedText_0206819c(expandedName, capitalizedName, 0);
    SetSpriteText_0203c108(&panel->commandText_50_, capitalizedName);
#endif
}
