#include "battle-view.h"
#include <globaldefs.h>
#include <std_library_functions.h>
#include "GameState/GameState.h"
#include "Resource/MonsterDefinition.h"

struct Struct_ov023_021edc08_5 { unsigned int unknown_0_, unknown_4_, unknown_8_; };
struct StringList_02072a68_2 { int unknown_0_[4]; };
struct Struct_ov023_021ed7e0 {
    unsigned int unknown_0_0_ : 11; unsigned int firstDropCount_1_3_ : 7; unsigned int secondDropCount_2_2_ : 7;
    unsigned int unknown_3_1_ : 7;
};
struct SoundEffectManager_02108760;
struct Struct_ov023_021f2a48_5 {
    unsigned short itemId_0_; unsigned short monsterId_2_0_ : 15; unsigned short isPutInBag_3_7_ : 1;
    unsigned char dropSlot_4_; signed char memberIndex_5_;
};
struct Struct_020a95a4_8 {
    char unknown_0_[0x678]; Struct_0206f01c_2 monsterTable_678_;
};
struct Struct_ov023_021f2a48_6 {
    char unknown_0_[0x2a0]; Struct_020a95a4_8* pBattleSetup_2a0_; char unknown_2a4_[0xeac - 0x2a4]; int step_eac_;
    char unknown_eb0_[0x58d0 - 0xeb0]; Struct_ov023_021f2a48_5 drops_58d0_[8]; unsigned char dropCount_5900_;
    char unknown_5901_[3]; StringList_02072a68_2 resultStringList_5904_;
};
struct Struct_ov023_021f2a48_7 { int state_0_; char unknown_4_[0xe4 - 4]; signed char dropIndex_e4_; };
struct Struct_ov023_021f2a48_8 { Struct_ov023_021f2a48_7* pPhaseState_0_; int unknown_4_; int unknown_8_; };
struct Struct_02081870 {
    void* unknown_0_; char unknown_4_[12]; void* pTargetNoun_10_; char unknown_14_[4]; void* unknown_18_;
    char unknown_1c_[4]; void* pEnemyTargetNoun_20_; char unknown_24_[0x998 - 0x24]; int isOpen_998_;
    char unknown_99c_[0x19b2 - 0x99c]; unsigned char hasTextSound_19b2_;
};
struct Struct_ov023_021f2a48 { unsigned int statusFlags_0_; };
struct Struct_ov023_021f2a48_2 { char unknown_0_[0x130]; Struct_ov023_021f2a48* pStatus_130_; };
struct Struct_ov023_021f2a48_3 { char unknown_0_[0x10]; unsigned short monsterListId_10_; };
struct Struct_ov023_021f2a48_4 { char* pSingularText_0_; char* pPluralText_4_; int unknown_8_; };
extern "C" Struct_ov023_021f2a48_8 _ZZ21inline_ov023_021f4c04vE1s;
extern SoundEffectManager_02108760 gSoundEffectManager_02108760;
extern "C" Struct_02081870* GetMessageWindow_020421a0();
extern "C" void ClearMessageParams_02046380(Struct_02081870*);
extern "C" void GetPartyOrder_020114ec(char*, void*);
extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char*, unsigned char);
extern "C" Struct_ov023_021f2a48_3* FindMonsterData_0206f4f0(Struct_0206f01c_2*, int);
extern "C" void InitNoun_020e46c4(void*);
extern "C" Struct_ov023_021edc08_5 func_ov023_021ed804(Struct_ov023_021edc08_5, Struct_ov023_021f2a48_3*);
extern "C" void func_ov023_021edf38(void*, Struct_ov023_021edc08_5*);
extern "C" void func_020dcf7c(int, void*);
extern "C" const char* FindStringInList_02072a68(StringList_02072a68_2*, int);
extern "C" void InitPartyMemberNoun_020e4bf4(void*, int);
extern "C" void InitMemberNoun_020e4c74(void*, GameObject*);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*, int, int);
extern "C" void StartMessage_0204500c(Struct_02081870*, const char*, int, int);
extern "C" void func_ov023_021ed7e0(Struct_ov023_021ed7e0*);
extern "C" int GetDefeatedMonsterListEntries_020ac020(void*, short*, int*, int);
extern "C" void SetDefeatedMonsterListEntries_020abe84(void*, short*, Struct_ov023_021ed7e0*, int);
extern "C" int IsMessageDismissed_ov023_021f4fc8();

// USA: UpdateBattleEndDropPhase_ov023_021f2a48
extern "C" ARM int UpdateBattleEndDropPhase_ov023_021f2a48(Struct_ov023_021f2a48_6* battleScene) {
    GameState* gameState = GameState::GetInstance();
    Struct_ov023_021f2a48_7* phaseState = _ZZ21inline_ov023_021f4c04vE1s.pPhaseState_0_;
    Struct_02081870* messageWindow = GetMessageWindow_020421a0();
    ClearMessageParams_02046380(messageWindow);
    if (phaseState->state_0_ == 0) {
        ++phaseState->dropIndex_e4_;
        if (battleScene->dropCount_5900_ <= phaseState->dropIndex_e4_) return 14;
        Struct_ov023_021f2a48_5* drop = &battleScene->drops_58d0_[phaseState->dropIndex_e4_];
        unsigned short monsterId = drop->monsterId_2_0_;
        int itemId = drop->itemId_0_;
        int isPutInBag = drop->isPutInBag_3_7_;
        signed char memberIndex = drop->memberIndex_5_;
        unsigned char partyOrder[4];
        GetPartyOrder_020114ec((char*)gameState, partyOrder);
        GameObject* livingMember = 0;
        for (int i = 0; i < 4; ++i) {
            GameObject* combatant = gameState->GetCombatantByIndex(partyOrder[i]);
            if (!combatant) continue;
            if (!IsPartyMemberInBattle_020a35e0((unsigned char*)battleScene->pBattleSetup_2a0_, partyOrder[i])) continue;
            if (((Struct_ov023_021f2a48_2*)combatant)->pStatus_130_->statusFlags_0_ & 1) continue;
            livingMember = gameState->GetPartyMemberByIndex(partyOrder[i]);
            break;
        }
        if (!livingMember) return battleScene->step_eac_;
        Struct_ov023_021f2a48_3* monsterData = FindMonsterData_0206f4f0(&battleScene->pBattleSetup_2a0_->monsterTable_678_, (short)monsterId);
        if (!monsterData) return battleScene->step_eac_;
        Struct_ov023_021edc08_5 enemyTargetNoun;
        Struct_ov023_021f2a48_4 itemNoun;
        Struct_ov023_021edc08_5 memberNoun;
        InitNoun_020e46c4(&enemyTargetNoun);
        const Struct_ov023_021edc08_5& monsterNoun = func_ov023_021ed804(enemyTargetNoun, monsterData);
        func_ov023_021edf38(&enemyTargetNoun, const_cast<Struct_ov023_021edc08_5*>(&monsterNoun));
        messageWindow->pEnemyTargetNoun_20_ = &enemyTargetNoun;
        char singularText[128] = {0};
        char pluralText[128] = {0};
        InitNoun_020e46c4(&itemNoun);
        itemNoun.pSingularText_0_ = singularText;
        itemNoun.pPluralText_4_ = pluralText;
        func_020dcf7c((short)itemId, &itemNoun);
        messageWindow->unknown_18_ = &itemNoun;
        char text[512] = {0};
        if (memberIndex >= 0) {
            GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
            sprintf(text, FindStringInList_02072a68(&battleScene->resultStringList_5904_, 0x25));
            InitPartyMemberNoun_020e4bf4(&memberNoun, memberIndex);
            messageWindow->unknown_0_ = &memberNoun;
        } else {
            char contentsText[0x164] = {0};
            sprintf(text, FindStringInList_02072a68(&battleScene->resultStringList_5904_, 0x11));
            InitMemberNoun_020e4c74(&memberNoun, livingMember);
            messageWindow->pTargetNoun_10_ = &memberNoun;
            if (!isPutInBag) sprintf(contentsText, FindStringInList_02072a68(&battleScene->resultStringList_5904_, 0x12));
            else sprintf(contentsText, FindStringInList_02072a68(&battleScene->resultStringList_5904_, 0x13));
            strcat(text, contentsText);
            if (phaseState->dropIndex_e4_ < battleScene->dropCount_5900_ - 1) strcat(text, FindStringInList_02072a68(&battleScene->resultStringList_5904_, 0x22));
        }
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 0x15, 0);
        BattleView::Record(BattleView::Drop, -1, 1, itemId, monsterId);
        StartMessage_0204500c(messageWindow, text, 1, 0xe3);
        messageWindow->hasTextSound_19b2_ = 0;
        messageWindow->isOpen_998_ = 1;
        if (battleScene->drops_58d0_[phaseState->dropIndex_e4_].dropSlot_4_) {
            Struct_ov023_021ed7e0 listEntry;
            func_ov023_021ed7e0(&listEntry);
            short monsterListId = monsterData->monsterListId_10_;
            if (GetDefeatedMonsterListEntries_020ac020(0, &monsterListId, (int*)&listEntry, 1)) {
                switch (battleScene->drops_58d0_[phaseState->dropIndex_e4_].dropSlot_4_) {
                case 1: { unsigned int firstDropCount = listEntry.firstDropCount_1_3_ + 1; if (firstDropCount > 99) firstDropCount = 99; listEntry.firstDropCount_1_3_ = firstDropCount; break; }
                case 2: { unsigned int secondDropCount = listEntry.secondDropCount_2_2_ + 1; if (secondDropCount > 99) secondDropCount = 99; listEntry.secondDropCount_2_2_ = secondDropCount; break; }
                }
                SetDefeatedMonsterListEntries_020abe84(0, &monsterListId, &listEntry, 1);
            }
        }
        ++phaseState->state_0_;
    } else if (phaseState->state_0_ == 1) {
        if (IsMessageDismissed_ov023_021f4fc8()) phaseState->state_0_ = 0;
    }
    return battleScene->step_eac_;
}
