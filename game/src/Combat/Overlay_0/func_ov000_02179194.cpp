#include "Combat/TryApplyElemFields.h"
#include <globaldefs.h>
#include "GameState/GameState.h"
#include "std_library_functions.h"
#include "Resource/GameStrings.h"

struct Struct_ov000_02179194 {
    unsigned int unknown_0_;
    unsigned int id_4_0_ : 12;
    unsigned int unknown_5_4_ : 20;
    unsigned int mpCost_8_0_ : 8;
    unsigned int unknown_9_0_ : 24;
};
struct Struct_ov000_02179194_2 {
    unsigned char unknown_0_[0xe];
    short currMP_e_;
    unsigned char unknown_10_[0xe];
    short abilityIndex_1e_;
    unsigned char unknown_20_[0x24];
    int x_44_;
    int y_48_;
    int memberIndex_4c_;
};
struct Struct_ov000_02179194_3 {
    unsigned char unknown_0_[0xa0];
    short nextWidth_a0_;
    short nextHeight_a2_;
    short nextX_a4_;
    short nextY_a6_;
    short nextTextX_a8_;
    short nextTextY_aa_;
    short nextCharacterAdvance_ac_;
    short nextLineHeight_ae_;
    unsigned char unknown_b0_;
    unsigned char nextWindowId_b1_;
};
struct Struct_ov000_02179194_4 {
    unsigned char unknown_0_[0x188];
    Struct_ov000_02179194_3 windowManager_188_;
};
struct Struct_ov000_02179194_5 {
    unsigned char unknown1_0_[0x5c];
    char* pTextBuffer_5c_;
};
struct MessageWindow_020465c0;
struct TextWindowManager_0205d81c;
struct TextWindowManager_0205d5d0;
extern "C" Struct_ov000_02179194_5* GetMessageWindow_020421a0();
extern "C" Struct_ov000_02179194* GetPanelAbility_ov000_0217199c(void*, int);
extern "C" void GetActionDescription_020dd040(int, char*);
extern "C" void func_02046608(Struct_ov000_02179194_5*, int, char*, char*, int, int, unsigned char);
extern "C" void ClearMessageParams_02046380(Struct_ov000_02179194_5*);
extern "C" int HasZeroMPCost_ov000_02153a8c(GameObject*);
extern "C" unsigned int GetSkillAdjustedMPCost_020dd290(void*, unsigned int);
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0*, int, int);
extern "C" int AppendText_02042058(char*, const char*);
extern "C" void* FindTextWindow_0205d81c(TextWindowManager_0205d81c*, int);
extern "C" void OpenTextWindow_0205d304(Struct_ov000_02179194_3*, char*, int, int, int, int, int, int);

// USA: ShowPanelAbilityDescription_ov000_02179194
extern "C" ARM void ShowPanelAbilityDescription_ov000_02179194(Struct_ov000_02179194_4* battleUI, Struct_ov000_02179194_2* panel) {
    char* windowText;
    Struct_ov000_02179194_5* messageWindow;
    char expandedText[0x800];
    if (!panel) return;
    int abilityIndex = panel->abilityIndex_1e_;
    char* textBuffer = GetMessageWindow_020421a0()->pTextBuffer_5c_;
    memset(textBuffer, 0, 0x960);
    GameState* gameState = GameState::GetInstance();
    Struct_ov000_02179194* ability = GetPanelAbility_ov000_0217199c(panel, abilityIndex);
    if (!ability) return;
    GameObject* combatant = gameState->GetCombatantByIndex(panel->memberIndex_4c_);
    if (!combatant) return;
    GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, panel->memberIndex_4c_);
    if (!partyMember) return;
    GetActionDescription_020dd040(ability->id_4_0_, textBuffer);
    func_02046608(GetMessageWindow_020421a0(), 10, textBuffer, expandedText, 0x72, 0, 0);
    windowText = expandedText;
    messageWindow = GetMessageWindow_020421a0();
    ClearMessageParams_02046380(messageWindow);
    int mpCost;
    if (HasZeroMPCost_ov000_02153a8c(combatant)) mpCost = 0;
    else {
        unsigned int baseMPCost = ability->mpCost_8_0_;
        if (baseMPCost >= 0xff) mpCost = panel->currMP_e_;
        else mpCost = GetSkillAdjustedMPCost_020dd290(partyMember, baseMPCost);
    }
    SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 0, mpCost);
    SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 1, panel->currMP_e_);
    AppendText_02042058(windowText, GetGameString((eGameString)(0x3ec)));
    Struct_ov000_02179194_3* windowManager = &battleUI->windowManager_188_;
    if (FindTextWindow_0205d81c((TextWindowManager_0205d81c*)windowManager, 0x23)) {
        SetTextWindowText_0205d5d0((TextWindowManager_0205d5d0*)windowManager, 0x23, (int)windowText, 1, 0);
    } else {
        int panelX = panel->x_44_;
        int panelY = panel->y_48_;
        windowManager->nextWidth_a0_ = 16;
        windowManager->nextHeight_a2_ = 10;
        windowManager->nextX_a4_ = (panelX >> 3) + 16;
        windowManager->nextY_a6_ = panelY >> 3;
        windowManager->nextTextX_a8_ = 7;
        windowManager->nextTextY_aa_ = 6;
        windowManager->nextCharacterAdvance_ac_ = 10;
        windowManager->nextLineHeight_ae_ = 14;
        windowManager->nextWindowId_b1_ = 0x23;
        OpenTextWindow_0205d304(windowManager, windowText, 1, 0, 0, 1, 0, 0);
    }
}
