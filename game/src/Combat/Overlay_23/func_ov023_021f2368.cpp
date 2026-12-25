#include <globaldefs.h>
#include "Resource/ActionDataTables.h"
#include "Filesystem/BackgroundLoader.h"
#include "std_library_functions.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif


extern "C" int GetMessageWindow_020421a0(void);
struct Party_02048150;
extern "C" int IsInParty_02086ef0(struct Party_02048150* party, int objectIndex);
struct SpellTable_0209a9dc_2;
struct SpellEntry_0209a9dc_3 { unsigned short spellId_0_; unsigned short actionId_2_; };
extern "C" struct SpellEntry_0209a9dc_3* FindSpellEntry_0209a9dc(struct SpellTable_0209a9dc_2* table, int spellId);
extern "C" void* FindActionData_02079e2c(char* actionTables, int actionId);
struct StringList_02072a68_2;
extern "C" void* FindStringInList_02072a68(struct StringList_02072a68_2* stringList, int stringId);
extern "C" void InitPartyMemberNoun_020e4bf4(void* noun, int partyMemberIndex);
struct Struct_02046574_2;
extern "C" void SetMessageString_02046574(struct Struct_02046574_2* window, int index, char* text);
#if defined(jpn)
extern "C" void StartMessage_0204500c(void* window, char* text, int arg2);
#else
extern "C" void StartMessage_0204500c(void* window, char* text, int arg2, int arg3);
#endif

extern "C" int func_02053c6c(unsigned char* arg0);
extern "C" int func_ov023_021f5228(int arg0);
extern "C" void* func_0205ec34(void);
extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);
extern "C" int func_ov023_021f4438(void* arg0);
extern "C" int IsMessageDismissed_ov023_021f4fc8(void);
struct Struct_ov023_021eeaac_2;
extern "C" void ResetBattleEndPhaseState_ov023_021eefac(struct Struct_ov023_021eeaac_2* phaseState);
extern "C" void func_ov017_021ccea4(int arg0, unsigned char* arg1, int arg2);

struct Struct_ov023_021f2368 { unsigned char spellIds_0_[0x14]; };

struct Struct_ov023_021f2368_2 {
    int state_0_;
    char unknown_4_[0x12 - 0x4];
    unsigned char hasLevelUp_12_[4];
    char unknown_16_[0x18 - 0x16];
    int memberIndex_18_;
    struct Struct_ov023_021f2368 learnedSpellIds_1c_[4];
    unsigned char learnedSpellCounts_6c_[4];
    int learnedSpellIndex_70_;
    char unknown_74_[0xe5 - 0x74];
    signed char nextPhase_e5_;
};

extern "C" struct Struct_ov023_021f2368_2* _ZZ21inline_ov023_021f4c04vE1s;

struct Struct_ov023_021f2368_3 { unsigned short unknown_0_0_ : 7; unsigned short skillPoints_0_7_ : 9; };

// USA: UpdateBattleEndLearnedSpellPhase_ov023_021f2368
extern "C" ARM int UpdateBattleEndLearnedSpellPhase_ov023_021f2368(unsigned char* battleScene) {
#if defined(jpn)
 enum {Enum_ov023_021f2368_23284=0x5af4, Enum_ov023_021f2368_6578=0x17e2, Enum_ov023_021f2368_2456=0x868, Enum_ov023_021f2368_22272=0x5900, Enum_ov023_021f2368_156=0x8c, Enum_ov023_021f2368_6602=0x17fb, Enum_ov023_021f2368_22376=0x5958, Enum_ov023_021f2368_6574=0x17de, Enum_ov023_021f2368_6575=0x17df, Enum_ov023_021f2368_3756=0xe28};
#else
 enum {Enum_ov023_021f2368_22788=0x5904, Enum_ov023_021f2368_6578=0x19b2, Enum_ov023_021f2368_2456=0x998, Enum_ov023_021f2368_22272=0x5700, Enum_ov023_021f2368_156=0x9c, Enum_ov023_021f2368_6602=0x19ca, Enum_ov023_021f2368_22376=0x5768, Enum_ov023_021f2368_6574=0x19ae, Enum_ov023_021f2368_6575=0x19af, Enum_ov023_021f2368_3756=0xeac};
#endif
    GameState* gameState = GameState::GetInstance();
    struct Struct_ov023_021f2368_2* phaseState = _ZZ21inline_ov023_021f4c04vE1s;
    int messageWindowAddress = GetMessageWindow_020421a0();
    unsigned char* messageWindow = (unsigned char*)messageWindowAddress;
    (int)BackgroundLoader::GetInstance();
    int memberIndex = phaseState->memberIndex_18_;
    int isInParty = IsInParty_02086ef0((struct Party_02048150*)GetParty_02010828(gameState), memberIndex);

    if (phaseState->state_0_ == 0) {
        struct SpellEntry_0209a9dc_3* spellEntry = FindSpellEntry_0209a9dc((struct SpellTable_0209a9dc_2*)((char*)phaseState + 0xf0),
            phaseState->learnedSpellIds_1c_[memberIndex].spellIds_0_[phaseState->learnedSpellIndex_70_]);
        if (spellEntry != NULL) {
            short actionId = *(short*)((char*)spellEntry + 2);
            ActionTables_02108e10* actionTables = GetActionTables_020797dc();
            void* actionData = FindActionData_02079e2c((char*)actionTables, actionId);
            if (actionData != NULL) {
#if defined(jpn)
                GameObject* var10;
                if ((var10 = GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex)) != 0 && isInParty != 0) {
#else
                if (GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex) != 0 && isInParty != 0) {
#endif

#if defined(jpn)
                    char* var11 = *(char**)((char*)var10 + 0x134);
                    char var12[0x100];
                    char* var13 = (char*)FindStringInList_02072a68((struct StringList_02072a68_2*)(battleScene + Enum_ov023_021f2368_23284), 0xc);
                    sprintf(var12, var13, var11, *(char**)actionData);
                    char* var14 = (char*)FindStringInList_02072a68((struct StringList_02072a68_2*)(battleScene + Enum_ov023_021f2368_23284), 0x22);
                    strcat(var12, var14);
                    StartMessage_0204500c(messageWindow, var12, 1);

#else
                    char noun[0xc];
                    char text[0x80];
                    char* spellMessage = (char*)FindStringInList_02072a68((struct StringList_02072a68_2*)(battleScene + Enum_ov023_021f2368_22788), 0xc);
                    sprintf(text, spellMessage);
                    char* addTag = (char*)FindStringInList_02072a68((struct StringList_02072a68_2*)(battleScene + Enum_ov023_021f2368_22788), 0x22);
                    strcat(text, addTag);
                    InitPartyMemberNoun_020e4bf4(noun, memberIndex);
                    *(void**)(messageWindow + 0x10) = noun;
                    char* spellName = *(char**)actionData;
                    SetMessageString_02046574((struct Struct_02046574_2*)messageWindow, 1, spellName);
                    StartMessage_0204500c(messageWindow, text, 1, 0xe3);

#endif
                    messageWindow[Enum_ov023_021f2368_6578] = 0;
                    *(int*)(messageWindow + Enum_ov023_021f2368_2456) = 1;
                }
            }
        }
        phaseState->learnedSpellIndex_70_ = phaseState->learnedSpellIndex_70_ + 1;
        if (phaseState->learnedSpellCounts_6c_[memberIndex] <= phaseState->learnedSpellIndex_70_) {
            void* party = GetParty_02010828(gameState);
            GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
            unsigned char* memberData = (unsigned char*)func_02053c6c((unsigned char*)partyMember);
            struct Struct_ov023_021f2368_3* levelUpGains = (struct Struct_ov023_021f2368_3*)(battleScene + memberIndex * 0x54 + Enum_ov023_021f2368_22272 + Enum_ov023_021f2368_156);
            if (levelUpGains->skillPoints_0_7_ != 0) {
                phaseState->nextPhase_e5_ = 0xc;
            } else if (IsInParty_02086ef0((struct Party_02048150*)party, memberIndex) &&
                       func_ov023_021f5228(memberIndex) != 0 &&
                       *(unsigned short*)(memberData + 0x564) != 0) {
                phaseState->nextPhase_e5_ = 8;
                void* flagManager = func_0205ec34();
                if (func_0206dfb0((int)flagManager, (unsigned char*)flagManager + 0x8c, 0x119c)) {
                    messageWindow[Enum_ov023_021f2368_6602] = 0;
                }
            } else {
                phaseState->nextPhase_e5_ = 7;
                int hasLaterLevelUp = 0;
                int i;
                for (i = phaseState->memberIndex_18_ + 1; i < 4; i++) {
                    if (phaseState->hasLevelUp_12_[i] != 0) {
                        hasLaterLevelUp = 1;
                        break;
                    }
                }
                int hasLoot = func_ov023_021f4438(battleScene);
                if (hasLaterLevelUp == 0 && hasLoot == 0 && *(int*)(battleScene + Enum_ov023_021f2368_22376) == 0) {
                    messageWindow[Enum_ov023_021f2368_6574] = 0;
                    messageWindow[Enum_ov023_021f2368_6602] = 0;
                    messageWindow[Enum_ov023_021f2368_6575] = 0;
                }
            }
        } else {
            phaseState->nextPhase_e5_ = -1;
        }
        phaseState->state_0_ = phaseState->state_0_ + 1;
    } else if (phaseState->state_0_ == 1) {
        if (IsMessageDismissed_ov023_021f4fc8() != 0) {
            signed char nextPhase = phaseState->nextPhase_e5_;
            if (nextPhase >= 0) {
                ResetBattleEndPhaseState_ov023_021eefac((struct Struct_ov023_021eeaac_2*)phaseState);
                func_ov017_021ccea4(memberIndex, (unsigned char*)&phaseState->learnedSpellIds_1c_[memberIndex], phaseState->learnedSpellCounts_6c_[memberIndex]);
                return nextPhase;
            } else {
                phaseState->state_0_ = 0;
            }
        }
    }
    return *(int*)(battleScene + Enum_ov023_021f2368_3756);
}
