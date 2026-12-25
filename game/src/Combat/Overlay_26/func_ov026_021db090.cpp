#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov026_021db090_668 = 0x218, Enum_ov026_021db090_10416 = 0x28f0, Enum_ov026_021db090_8504 = 0x236c, Enum_ov026_021db090_2456 = 0x868, Enum_ov026_021db090_6491 = 0x1789, Enum_ov026_021db090_2468 = 0x874, Enum_ov026_021db090_6577 = 0x17e1, Enum_ov026_021db090_6492 = 0x178a, Enum_ov026_021db090_6590 = 0x17ee, Enum_ov026_021db090_6579 = 0x17e3 };
#else
enum { Enum_ov026_021db090_668 = 0x29c, Enum_ov026_021db090_10416 = 0x28b0, Enum_ov026_021db090_8504 = 0x2138, Enum_ov026_021db090_2456 = 0x998, Enum_ov026_021db090_6491 = 0x195b, Enum_ov026_021db090_2468 = 0x9a4, Enum_ov026_021db090_6577 = 0x19b1, Enum_ov026_021db090_6492 = 0x195c, Enum_ov026_021db090_6590 = 0x19be, Enum_ov026_021db090_6579 = 0x19b3 };
#endif

#include "GameState/GameState.h"
#include "Combat/Main/BattleList.h"
#include "Resource/GameResources.h"

struct Struct_ov000_02161e30;
struct GameResources;
struct SoundEffectManager_02108760;

struct Struct_ov000_0217e870_2 {
    char unknown_0_[0x8];
    unsigned short fieldMonsterId_8_;
};

struct Struct_ov026_021d8ba0_4 {
    char unknown_0_[0xb8];
};

struct Struct_ov026_021db090_4 {
    char unknown_0_[0x10];
    unsigned char windowStack_10_[8];
    signed char windowStackTop_18_;
    char unknown_19_[3];
    signed char commandType_1c_;
};

struct BattleScene_ov000_02160da0 {
    char unknown_0_[Enum_ov026_021db090_668];
    Struct_ov000_02161e30* pBattle_29c_;
    Struct_ov000_0217e870_2* unknown_2a0_;
    char unknown_2a4_[0xc08];
    int step_eac_;
    char unknown_eb0_[Enum_ov026_021db090_10416];
    Struct_ov026_021d8ba0_4 unknown_3760_;
    char unknown_3818_[Enum_ov026_021db090_8504];
    unsigned char fleeResult_5950_;
};

struct Struct_ov026_021db090 {
    char unknown_0_;
    unsigned char commandType_1_;
    char unknown_2_[8];
};

struct Struct_ov000_02182c74 {
    short combatantIndices_0_[4];
};

struct Struct_ov026_021db090_2 {
    char unknown_0_[0x14];
    unsigned int statusFlags_14_;
};

struct Struct_ov017_021af66c_5 {
    char unknown_0_[0x138];
    Struct_ov026_021db090_2* pCurrentStats_138_;
};

struct Struct_ov000_02182a60 {
    char unknown_0_[0xf78];
    unsigned char memberObjectIndices_f78_[4];
    unsigned char memberCount_f7c_;
};

struct Struct_ov026_021db090_3 {
    int unknown_0_[3];
};

struct Struct_ov000_0217964c_3 {
    Struct_ov026_021db090_3* unknown_0_;
    char unknown_4_[Enum_ov026_021db090_2456 - 4];
    int isOpen_998_;
    char unknown_99c_[4];
    int messageState_9a0_;
    char unknown_9a4_[Enum_ov026_021db090_6491 - Enum_ov026_021db090_2468];
    unsigned char messageFlags_195b_;
    char unknown_195c_[Enum_ov026_021db090_6577 - Enum_ov026_021db090_6492];
    unsigned char isFrameVisible_19b1_;
    unsigned char hasTextSound_19b2_;
    char unknown_19b3_[Enum_ov026_021db090_6590 - Enum_ov026_021db090_6579];
    unsigned char isDismissDisabled_19be_;
};

struct Struct_ov023_021f2a48_4 {
    char pSingularText_0_[0x5c];
    char* pTextBuffer_5c_;
};

extern "C" void __clear(void* arg0, int arg1);
extern "C" Struct_ov000_0217964c_3* GetMessageWindow_020421a0();
extern "C" int IsDead_02010088(struct Struct_02010088*);
extern "C" void InitMemberNoun_020e4c74(void*, GameObject*);
extern "C" void SetPartyMemberFieldAbsence_02053ec8(void*, int);
extern "C" void func_ov017_021c9ad4(unsigned short);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*, int, int);
extern "C" void ResetMessageWindow_02043204(char*);
extern "C" void SetBattleSceneState_ov000_02160d80(void*, int);
extern "C" Struct_ov026_021db090_4* FindPartyMemberPanel_ov026_021dae60(Struct_ov026_021d8ba0_4*, int);

extern "C" {
int CollectPartyCombatantIndices_ov000_0215e9fc(Struct_ov000_02161e30*, short*, int, int);
void GetPartyMemberCommand_ov000_02162c14(BattleScene_ov000_02160da0*, int, Struct_ov026_021db090*);
void GetBattleString_020dd0b0(int, char*);
void GetZone3D_02012fe4();
void DespawnFieldMonster_ov017_021a23b0(GameResources*, unsigned short);
#if defined(jpn)
void StartMessage_0204500c(Struct_ov000_0217964c_3*, char*, int);
#else
void StartMessage_0204500c(Struct_ov000_0217964c_3*, char*, int, int);
#endif
void CloseMessageWindow_02043124(Struct_ov000_0217964c_3*);
void QueueTurnProcessingLoad_ov000_02160da0(BattleScene_ov000_02160da0*);
}

#if defined(jpn)
extern char data_ov026_021df3fa[];
extern char data_ov026_021df3ff[];
extern char data_ov026_021df423[];
extern char data_ov026_021df465[];
#endif

extern char data_ov026_021dedee[];
extern Struct_ov000_02182c74 data_ov026_021de6bc;
extern SoundEffectManager_02108760 gSoundEffectManager_02108760;

// USA: UpdateFleeAttempt_ov026_021db090
extern "C" ARM void UpdateFleeAttempt_ov026_021db090(BattleScene_ov000_02160da0* battleScene) {
    GameState* gameState = GameState::GetInstance();
    Struct_ov000_0217964c_3* messageWindow = GetMessageWindow_020421a0();

    if (battleScene->step_eac_ == 0) {
#if defined(jpn)
        char formattedMessage[0x80];
        char memberName[0x40];
#else
        char message[0x100];
        Struct_ov026_021db090_3 memberNoun;
        unsigned short memberName[0x20];
#endif
        Struct_ov026_021db090 command;
        short partyIndices[4];
        Struct_ov000_02182c74 fleeingIndices;
        int partyCount;
#if defined(jpn)
        int fleeingCount;
        int fleeingMemberCount;
#else
        int fleeingCount;
#endif
        int i;
        char* textBuffer;

#if defined(jpn)
        gameState->GetProtagonist();
#else
        sprintf(message, data_ov026_021dedee);
#endif
        __clear(memberName, sizeof(memberName));
        partyCount = CollectPartyCombatantIndices_ov000_0215e9fc(battleScene->pBattle_29c_, partyIndices, 4, 0);
        fleeingIndices = data_ov026_021de6bc;
#if defined(jpn)
        fleeingCount = 0;
        fleeingMemberCount = 0;
#else
        fleeingCount = 0;
#endif
        for (i = 0; i < partyCount; i++) {
            GameObject* combatant = gameState->GetCombatantByIndex(partyIndices[i]);
            if (combatant == NULL || IsDead_02010088((Struct_02010088*)combatant)) {
                continue;
            }
            GetPartyMemberCommand_ov000_02162c14(battleScene, partyIndices[i], &command);
            if (command.commandType_1_ != 6) {
                continue;
            }
            if (((Struct_ov017_021af66c_5*)combatant)->pCurrentStats_138_->statusFlags_14_ & 0x80019) {
                continue;
            }
            fleeingIndices.combatantIndices_0_[fleeingCount] = partyIndices[i];
#if defined(jpn)
            fleeingCount++;
            fleeingMemberCount++;
#else
            fleeingCount++;
#endif
        }
#if defined(jpn)
        GameObject* firstFleeingMember = gameState->GetCombatantByIndex(fleeingIndices.combatantIndices_0_[0]);
        if (firstFleeingMember != NULL) {
            strcpy(memberName, (char*)firstFleeingMember->baseStats_);
        }
        if (fleeingMemberCount > 1) {
            strcat(memberName, data_ov026_021df3fa);
        }
#else
        InitMemberNoun_020e4c74(&memberNoun, gameState->GetPartyMemberByIndex(fleeingIndices.combatantIndices_0_[0]));
#endif

        if (battleScene->fleeResult_5950_ == 2) {
#if defined(jpn)
            sprintf(formattedMessage, data_ov026_021df3ff, memberName);
#else
            textBuffer = ((Struct_ov023_021f2a48_4*)GetMessageWindow_020421a0())->pTextBuffer_5c_;
            memset(textBuffer, 0, 0x960);
            GetBattleString_020dd0b0(1, textBuffer);
            strcat(message, textBuffer);
#endif

            int j;
            Struct_ov000_02182a60* party;
            GameState* partyGameState;
            partyGameState = GameState::GetInstance();
            party = (Struct_ov000_02182a60*)GetParty_02010828(partyGameState);
            for (j = 0; j < party->memberCount_f7c_; j++) {
                GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(partyGameState, party->memberObjectIndices_f78_[j]);
                if (partyMember != NULL) {
                    SetPartyMemberFieldAbsence_02053ec8(partyMember, 2);
                }
            }
            GameResources* gameResources = GetGameResources();
            GetZone3D_02012fe4();
            unsigned short fieldMonsterId = battleScene->unknown_2a0_->fieldMonsterId_8_;
            func_ov017_021c9ad4(fieldMonsterId);
            DespawnFieldMonster_ov017_021a23b0(gameResources, fieldMonsterId);
        } else if (battleScene->fleeResult_5950_ == 4) {
#if defined(jpn)
            sprintf(formattedMessage, data_ov026_021df423, memberName);
#else
            textBuffer = ((Struct_ov023_021f2a48_4*)GetMessageWindow_020421a0())->pTextBuffer_5c_;
            memset(textBuffer, 0, 0x960);
            GetBattleString_020dd0b0(2, textBuffer);
            strcat(message, textBuffer);
#endif
        } else {
#if defined(jpn)
            sprintf(formattedMessage, data_ov026_021df465, memberName);
#else
            textBuffer = ((Struct_ov023_021f2a48_4*)GetMessageWindow_020421a0())->pTextBuffer_5c_;
            memset(textBuffer, 0, 0x960);
            GetBattleString_020dd0b0(3, textBuffer);
            strcat(message, textBuffer);
#endif
        }

#if defined(jpn)
        StartMessage_0204500c(messageWindow, formattedMessage, 0);
#else
        messageWindow->unknown_0_ = &memberNoun;
        StartMessage_0204500c(messageWindow, message, 0, 0xe3);
#endif
        messageWindow->isFrameVisible_19b1_ = 0;
        messageWindow->hasTextSound_19b2_ = 0;
        messageWindow->isDismissDisabled_19be_ = 1;
        messageWindow->messageFlags_195b_ |= 2;
        messageWindow->isOpen_998_ = 1;
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 9, 0);
        battleScene->step_eac_++;
    } else if (messageWindow->messageState_9a0_ == 0) {
        battleScene->step_eac_++;
        if (battleScene->step_eac_ >= 0x1e) {
            ResetMessageWindow_02043204((char*)messageWindow);
            CloseMessageWindow_02043124(messageWindow);
            if (battleScene->fleeResult_5950_ == 2) {
                SetBattleSceneState_ov000_02160d80(battleScene, 4);
            } else {
                for (int i = 0; i < 4; i++) {
                    Struct_ov026_021db090_4* panel = FindPartyMemberPanel_ov026_021dae60(&battleScene->unknown_3760_, i);
                    if (panel != NULL && panel->commandType_1c_ == 6) {
                        panel->windowStack_10_[panel->windowStackTop_18_] = 0x66;
                    }
                }
                QueueTurnProcessingLoad_ov000_02160da0(battleScene);
            }
        }
    }
}
