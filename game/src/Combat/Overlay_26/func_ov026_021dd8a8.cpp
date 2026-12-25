#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_ov017_021b8478 func_ov017_021b8988
#endif

#if defined(jpn)
#define func_ov017_021b8468 func_ov017_021b8978
#endif

struct Struct_02010088;
struct Struct_ov026_021d8ba0_10;
struct MessageWindow_020465c0;
struct Struct_ov026_021d8ba0_4;

struct Struct_ov026_021dd8a8_2 {
    unsigned short monsterId_0_;
    unsigned char enemySlots_2_[8];
    unsigned char enemyCount_a_0_ : 4;
    unsigned char unknown_a_4_ : 4;
    unsigned char unknown_b_[0xd];
};

struct Struct_ov026_021dd8a8_3 {
    unsigned char unknown_0_;
    unsigned char unknown_1_0_ : 4;
    unsigned char enemyGroupCount_1_4_ : 2;
    unsigned char unknown_1_6_ : 2;
    unsigned char unknown_2_[2];
    Struct_ov026_021dd8a8_2 enemyGroups_4_[4];
};

struct Struct_ov000_02161e30 {
    char unknown_0_[0x81b0];
    Struct_ov026_021dd8a8_3 unknown_81b0_;
    char unknown_8214_[0xc10];
    int unknown_8e24_;
    char unknown_8e28_[0x21];
    unsigned char surpriseSide_8e49_;
};

struct Struct_ov000_0217e870_2 {
    char unknown_0_[0x8];
    unsigned short fieldMonsterId_8_;
};

struct Struct_ov026_021db090_3 {
    int unknown_0_[3];
};

struct Struct_ov026_021db090_2 {
    unsigned int unknown_0_;
};

struct Struct_ov017_021af66c_5 {
    char unknown_0_[0x130];
    Struct_ov026_021db090_2* pStatus_130_;
    char unknown_134_[0x14];
    void* pMonsterBattleData_148_;
};

struct Struct_ov026_021d8ba0_8 {
    char unknown_0_[0xc];
    int unknown_c_;
};

struct Struct_ov026_021dd8a8 {
    char unknown_0_[0x955];
    unsigned char surpriseMessageVariant_955_;
};

struct Struct_ov023_021f4c04 {
    char unknown_0_[0x20];
    Struct_ov026_021db090_3* unknown_20_[4];
    unsigned char battleMemberCount_30_;
    unsigned char livingMemberCount_31_;
    char unknown_32_[0x5c - 0x32];
    char* pTextBuffer_5c_;
    char unknown_60_[0x998 - 0x60];
    int unknown_998_;
    char unknown_99c_[0x195b - 0x99c];
    unsigned char messageFlags_195b_;
    char unknown_195c_[0x19b1 - 0x195c];
    unsigned char isFrameVisible_19b1_;
    unsigned char hasTextSound_19b2_;
    char unknown_19b3_[0x19d7 - 0x19b3];
    unsigned char isTargetPlural_19d7_;
};

extern "C" void __clear(void*, int);
extern "C" void ClearMessageParams_02046380(Struct_ov023_021f4c04*);
extern "C" void InitEnemyNoun_020e4ce8(Struct_ov026_021db090_3*, GameObject*, int);
extern "C" Struct_ov026_021d8ba0_8* func_ov017_021b8478(void*);
extern "C" void* func_ov017_021b8468(void*);
extern "C" void GetBattleString_020dd0b0(int, char*);
extern "C" void StartMessage_0204500c(Struct_ov023_021f4c04*, char*, int, int);
extern "C" void SetMessageWindowRect_02042b98(Struct_ov023_021f4c04*, int, int, int, int);
extern "C" Struct_ov023_021f4c04* GetMessageWindow_020421a0();
extern "C" GameObject* GetEnemyByIndex_0200fea4(GameState*, int);
extern "C" int IsDead_02010088(Struct_02010088*);
extern "C" int func_ov026_021dd3c4(Struct_ov026_021d8ba0_10*);
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0*, int, int);
extern "C" unsigned char GetPartyOrder_020114ec(char*, void*);
extern "C" void* GetBattleScene_ov000_02160130();
extern "C" void* GetBattleUI_ov000_02160f08(void*);
extern "C" void* FindPartyMemberPanel_ov026_021dae60(Struct_ov026_021d8ba0_4*, int);
extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char*, unsigned char);
extern "C" char* GetBattleStringInTextBuffer_ov026_021d8a78(void*);

extern signed char data_ov026_021de6a6[];
extern signed char data_ov026_021de6a8[];
extern char gMessageAutoTag_ov026_021deebd[];
extern signed char data_ov026_021de6a2[];
extern char gSurpriseMessageCloseTag_ov026_021deec7[];
extern char gEncounterMessageCloseTag_ov026_021deed8[];

// USA: StartBattleOpeningMessage_ov026_021dd8a8
extern "C" ARM void StartBattleOpeningMessage_ov026_021dd8a8(Struct_ov000_02161e30* battle, Struct_ov000_0217e870_2* battleSetup) {
    char message[0x300];
    Struct_ov026_021db090_3 enemyNouns[3];
    unsigned short groupMonsterIds[3];
    unsigned char isGroupRepeated[3];
    unsigned char groupEnemyCounts[3];
    unsigned char partyOrder[4];
    GameState* gameState;
    void* battleManager;
    Struct_ov023_021f4c04* messageWindow;
    int nounCount;
    Struct_ov026_021dd8a8_2* enemyGroup;
    int scriptedBattleId;
    int groupIndex;
    int isTargetPlural;
    int j;
    int var15;
    unsigned char livingMemberCount;
    Struct_ov026_021dd8a8_3* encounter;
    int k;
    unsigned char battleMemberCount;
    int partyCount;
    void* battleUI;
    GameResources* gameResources;
    Struct_ov026_021d8ba0_8* currentSetup;
    char* textBuffer;
    int isGroupListed;
    int stringIndex;

    gameState = GameState::GetInstance();
    messageWindow = GetMessageWindow_020421a0();
    if (battle->unknown_8e24_ != 0) {
        return;
    }
    ClearMessageParams_02046380(messageWindow);
    encounter = &battle->unknown_81b0_;
    nounCount = 0;
    __clear(isGroupRepeated, sizeof(isGroupRepeated));
    __clear(groupEnemyCounts, sizeof(groupEnemyCounts));
    for (enemyGroup = encounter->enemyGroups_4_, groupIndex = 0; groupIndex < encounter->enemyGroupCount_1_4_; enemyGroup++, groupIndex++) {
        isGroupListed = 0;
        for (int i = 0; i < nounCount; i++) {
            if (enemyGroup->monsterId_0_ == groupMonsterIds[i] || enemyGroup->monsterId_0_ == 0) {
                if (enemyGroup->monsterId_0_ == groupMonsterIds[i]) {
                    isGroupRepeated[i] = 1;
                }
                isGroupListed = 1;
                break;
            }
        }
        if (isGroupListed) {
            continue;
        }
        groupMonsterIds[nounCount] = enemyGroup->monsterId_0_;
        for (j = 0; j < enemyGroup->enemyCount_a_0_; j++) {
            GameObject* enemy = GetEnemyByIndex_0200fea4(gameState, enemyGroup->enemySlots_2_[j] + 0xc0);
            if (enemy == NULL || IsDead_02010088((Struct_02010088*)enemy) || func_ov026_021dd3c4((Struct_ov026_021d8ba0_10*)enemy)) {
                continue;
            }
            if (((Struct_ov017_021af66c_5*)enemy)->pMonsterBattleData_148_ == NULL) {
                continue;
            }
            Struct_ov026_021db090_3* noun = &enemyNouns[nounCount];
            InitEnemyNoun_020e4ce8(noun, enemy, 1);
            noun->unknown_0_[2] &= ~0x80000000;
            messageWindow->unknown_20_[nounCount] = noun;
            groupEnemyCounts[nounCount] = enemyGroup->enemyCount_a_0_;
            nounCount++;
            break;
        }
    }

    gameResources = GetGameResources();
    battleManager = NULL;
    currentSetup = NULL;
    var15 = (int)battleManager;
    if (gameResources != NULL) {
        battleManager = gameResources->unknown_ptr_3718;
    }
    scriptedBattleId = var15 - 1;
    if (battleManager != NULL) {
        currentSetup = func_ov017_021b8478(battleManager);
    }
    if (currentSetup != NULL) {
        scriptedBattleId = currentSetup->unknown_c_;
    }
    isTargetPlural = 0;
    if (groupEnemyCounts[0] > 1 || isGroupRepeated[0] == 1) {
        SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 0, 0);
        isTargetPlural = 1;
    } else {
        SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 0, 1);
    }

    partyCount = GetPartyOrder_020114ec((char*)gameState, partyOrder);
    livingMemberCount = 0;
    battleMemberCount = 0;
    battleUI = GetBattleUI_ov000_02160f08(GetBattleScene_ov000_02160130());
    for (k = 0; k < partyCount; k++) {
        GameObject* combatant = gameState->GetCombatantByIndex(partyOrder[k]);
        FindPartyMemberPanel_ov026_021dae60((Struct_ov026_021d8ba0_4*)battleUI, partyOrder[k]);
        if (combatant == NULL) {
            continue;
        }
        if (!IsPartyMemberInBattle_020a35e0((unsigned char*)battleSetup, partyOrder[k])) {
            continue;
        }
        battleMemberCount++;
        if (!(((Struct_ov017_021af66c_5*)combatant)->pStatus_130_->unknown_0_ & 1)) {
            livingMemberCount++;
        }
    }
    messageWindow->battleMemberCount_30_ = battleMemberCount;
    messageWindow->livingMemberCount_31_ = livingMemberCount;

    switch (nounCount) {
    case 1:
        stringIndex = 6;
        break;
    case 2:
        stringIndex = 7;
        {
            int isSingular = 1;
            if (groupEnemyCounts[1] > 1 || isGroupRepeated[1] == 1) {
                isSingular = 0;
            }
            SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 1, isSingular);
        }
        isTargetPlural = 1;
        break;
    default:
        if (scriptedBattleId == 0x36 || scriptedBattleId == 0x43 || scriptedBattleId == 0x50) {
            stringIndex = 8;
        } else {
            isTargetPlural = 1;
            stringIndex = 9;
        }
        break;
    }

    textBuffer = GetMessageWindow_020421a0()->pTextBuffer_5c_;
    memset(textBuffer, 0, 0x960);
    GetBattleString_020dd0b0(stringIndex, textBuffer);
    strcpy(message, textBuffer);
    if (battle->surpriseSide_8e49_ == 1) {
        Struct_ov026_021dd8a8* surpriseBattleUI = (Struct_ov026_021dd8a8*)GetBattleUI_ov000_02160f08(func_ov017_021b8468(battleManager));
        unsigned char messageVariant = battleSetup->fieldMonsterId_8_ % 2;
        if (surpriseBattleUI != NULL) {
            surpriseBattleUI->surpriseMessageVariant_955_ = messageVariant;
        }
        stringIndex = data_ov026_021de6a6[messageVariant];
        if (isTargetPlural) {
            stringIndex = data_ov026_021de6a8[messageVariant];
            messageWindow->isTargetPlural_19d7_ = 1;
        }
        textBuffer = GetMessageWindow_020421a0()->pTextBuffer_5c_;
        memset(textBuffer, 0, 0x960);
        GetBattleString_020dd0b0(stringIndex, textBuffer);
        strcat(message, textBuffer);
    } else if (battle->surpriseSide_8e49_ == 2) {
        strcat(message, gMessageAutoTag_ov026_021deebd);
        strcat(message, GetBattleStringInTextBuffer_ov026_021d8a78((void*)data_ov026_021de6a2[battleSetup->fieldMonsterId_8_ % 2]));
        if (isTargetPlural) {
            messageWindow->isTargetPlural_19d7_ = 1;
        }
    }
    if (battle->surpriseSide_8e49_ != 0) {
        strcat(message, gSurpriseMessageCloseTag_ov026_021deec7);
    } else {
        strcat(message, gEncounterMessageCloseTag_ov026_021deed8);
    }
    StartMessage_0204500c(messageWindow, message, 0, 0xe3);
    messageWindow->isFrameVisible_19b1_ = 0;
    SetMessageWindowRect_02042b98(messageWindow, 2, 0x92, 0xfc, 0x4a);
    messageWindow->hasTextSound_19b2_ = 0;
    messageWindow->messageFlags_195b_ |= 2;
    messageWindow->unknown_998_ = 1;
}
