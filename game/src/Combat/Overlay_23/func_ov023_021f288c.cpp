#include <globaldefs.h>
#include "GameState/GameState.h"
#include "std_library_functions.h"

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif


extern "C" void ClearMessageParams_02046380(void);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void* func_0205ec34(void);
#if !defined(jpn)
extern "C" void StartMessage_0204500c(void* window, char* text, int arg2, int arg3);
#endif
extern "C" int func_ov023_021f4438(void* arg0);
extern "C" int IsMessageDismissed_ov023_021f4fc8(void);
extern "C" int func_ov023_021f5228(int arg0);
extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);

struct Party_02048150;
extern "C" int IsInParty_02086ef0(struct Party_02048150* party, int objectIndex);

struct StringList_02072a68_2;
extern "C" void* FindStringInList_02072a68(struct StringList_02072a68_2* stringList, int stringId);

struct MessageWindow_020465c0;
extern "C" void SetMessageNumber_020465c0(struct MessageWindow_020465c0* window, int index, int number);

struct Struct_ov023_021eeaac_2;
extern "C" void ResetBattleEndPhaseState_ov023_021eefac(struct Struct_ov023_021eeaac_2* phaseState);

struct Struct_ov023_021f288c_2 {
    int state_0_;
    char unknown_4_[0x12 - 4];
    unsigned char hasLevelUp_12_[4];
    char unknown_16_[0x18 - 0x16];
    int memberIndex_18_;
};
extern "C" struct Struct_ov023_021f288c_2* _ZZ21inline_ov023_021f4c04vE1s;

struct Struct_ov023_021f288c { unsigned short unknown_0_0_ : 7; unsigned short skillPoints_0_7_ : 9; };

#if defined(jpn)
extern "C" void StartMessage_0204500c(void*,char*,int);
#endif
// USA: UpdateBattleEndSkillPointPhase_ov023_021f288c
extern "C" ARM int UpdateBattleEndSkillPointPhase_ov023_021f288c(unsigned char* battleScene) {
#if defined(jpn)
 enum {Enum_ov023_021f288c_22788=0x5af4, Enum_ov023_021f288c_6578=0x17e2, Enum_ov023_021f288c_2456=0x868, Enum_ov023_021f288c_6602=0x17fb, Enum_ov023_021f288c_6574=0x17de, Enum_ov023_021f288c_6575=0x17df, Enum_ov023_021f288c_22376=0x5958, Enum_ov023_021f288c_3756=0xe28};
#else
 enum {Enum_ov023_021f288c_22788=0x5904, Enum_ov023_021f288c_6578=0x19b2, Enum_ov023_021f288c_2456=0x998, Enum_ov023_021f288c_6602=0x19ca, Enum_ov023_021f288c_6574=0x19ae, Enum_ov023_021f288c_6575=0x19af, Enum_ov023_021f288c_22376=0x5768, Enum_ov023_021f288c_3756=0xeac};
#endif
    char text[0x100];
    GameState* gameState = GameState::GetInstance();
    struct Struct_ov023_021f288c_2* phaseState = _ZZ21inline_ov023_021f4c04vE1s;
    int memberIndex = phaseState->memberIndex_18_;
    int messageWindowAddress = GetMessageWindow_020421a0();
    unsigned char* messageWindow = (unsigned char*)messageWindowAddress;
#if defined(jpn)

#else
    ClearMessageParams_02046380();
#endif

    int hasAllocatableSkill;
    if (phaseState->state_0_ == 0) {
        char* skillPointMessage = (char*)FindStringInList_02072a68((struct StringList_02072a68_2*)(battleScene + Enum_ov023_021f288c_22788), 0xd);
#if defined(jpn)
        sprintf(text, skillPointMessage, ((struct Struct_ov023_021f288c*)(battleScene + memberIndex * 0x54 + 0x5900 + 0x8c))->skillPoints_0_7_);
#else
        sprintf(text, skillPointMessage);
#endif

        char* addTag = (char*)FindStringInList_02072a68((struct StringList_02072a68_2*)(battleScene + Enum_ov023_021f288c_22788), 0x22);
        strcat(text, addTag);
#if defined(jpn)

#else
        struct Struct_ov023_021f288c* levelUpGains = (struct Struct_ov023_021f288c*)(battleScene + memberIndex * 0x54 + 0x5700 + 0x9c);
        int skillPoints = levelUpGains->skillPoints_0_7_;
        SetMessageNumber_020465c0((struct MessageWindow_020465c0*)messageWindow, 0, skillPoints);
#endif

#if defined(jpn)
        StartMessage_0204500c(messageWindow, text, 1);
#else
        StartMessage_0204500c(messageWindow, text, 1, 0xe3);
#endif

        messageWindow[Enum_ov023_021f288c_6578] = 0;
        *(int*)(messageWindow + Enum_ov023_021f288c_2456) = 1;
        phaseState->state_0_ = phaseState->state_0_ + 1;
    } else if (phaseState->state_0_ == 1) {
        void* party = GetParty_02010828(gameState);
        hasAllocatableSkill = 0;
        if (IsInParty_02086ef0((struct Party_02048150*)party, memberIndex)) {
            if (func_ov023_021f5228(memberIndex)) {
                hasAllocatableSkill = 1;
                void* flagManager = func_0205ec34();
                if (func_0206dfb0((int)flagManager, (unsigned char*)flagManager + 0x8c, 0x119c)) {
                    messageWindow[Enum_ov023_021f288c_6602] = 0;
                }
            }
        }
        int hasLaterLevelUp = 0;
        int i;
        for (i = phaseState->memberIndex_18_ + 1; i < 4; i++) {
            if (phaseState->hasLevelUp_12_[i] != 0) {
                hasLaterLevelUp = 1;
                break;
            }
        }
        int hasLoot = func_ov023_021f4438(battleScene);
        if (hasLaterLevelUp == 0 && hasLoot == 0 && *(int*)(battleScene + Enum_ov023_021f288c_22376) == 0) {
            messageWindow[Enum_ov023_021f288c_6574] = 0;
            messageWindow[Enum_ov023_021f288c_6602] = 0;
            messageWindow[Enum_ov023_021f288c_6575] = 0;
        }
        if (IsMessageDismissed_ov023_021f4fc8()) {
            ResetBattleEndPhaseState_ov023_021eefac((struct Struct_ov023_021eeaac_2*)phaseState);
            return hasAllocatableSkill ? 8 : 7;
        }
    }
    return *(int*)(battleScene + Enum_ov023_021f288c_3756);
}
