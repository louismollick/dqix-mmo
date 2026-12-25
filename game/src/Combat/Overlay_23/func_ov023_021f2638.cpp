#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void ClearMessageParams_02046380(void);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void* func_0202ae18(void);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" unsigned char GetPartyOrder_020114ec(char* gameState, void* outPartyOrder);
extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char* battleSetup, unsigned char partyMemberIndex);
extern "C" int func_ov023_021f4438(void* arg0);
struct StringList_02072a68_2;
extern "C" void* FindStringInList_02072a68(struct StringList_02072a68_2* stringList, int stringId);
struct MessageWindow_020465c0;
extern "C" void SetMessageNumber_020465c0(struct MessageWindow_020465c0* window, int index, int number);
extern "C" int func_0201b5d8(int arg0);
#if defined(jpn)
extern "C" void StartMessage_0204500c(void* window, char* text, int arg2);
#else
extern "C" void StartMessage_0204500c(void* window, char* text, int arg2, int arg3);
#endif
extern "C" int IsMessageDismissed_ov023_021f4fc8(void);
struct Struct_ov023_021eeaac_2;
extern "C" void ResetBattleEndPhaseState_ov023_021eefac(struct Struct_ov023_021eeaac_2* phaseState);

extern "C" int* _ZZ21inline_ov023_021f4c04vE1s;

// USA: UpdateBattleEndGoldPhase_ov023_021f2638
extern "C" ARM int UpdateBattleEndGoldPhase_ov023_021f2638(unsigned char* battleScene) {
#if defined(jpn)
    GameState* var0 = GameState::GetInstance();
    int* var1 = _ZZ21inline_ov023_021f4c04vE1s;
    int var2 = GetMessageWindow_020421a0();
    unsigned char* var3 = (unsigned char*)var2;
    func_0202ae18();
    void* var4 = GetZone3D_02012fe4();
    int var5 = *var1;

    if (var5 == 0) {
        if (*(int*)(battleScene + 0x5958) != 0) {
            char var6[0x100];
            int var7 = func_ov023_021f4438(battleScene);
            char* var8 = (char*)FindStringInList_02072a68((struct StringList_02072a68_2*)(battleScene + 0x5af4), 0x10);
            sprintf(var6, var8, *(int*)(battleScene + 0x5958));
            int var9 = 0;
            if (*(unsigned char*)(battleScene + 0x5af0) == 0 && *(int*)(battleScene + 0x7014) != 0) {
                if (func_0201b5d8(*(unsigned short*)var4) != 0) var9 = 1;
            }
            if (var7 != 0 && var9 == 0) {
                char* var10 = (char*)FindStringInList_02072a68((struct StringList_02072a68_2*)(battleScene + 0x5af4), 0x22);
                strcat(var6, var10);
            }
            StartMessage_0204500c(var3, var6, 1);
            var3[0x17e2] = 0;
            *(int*)(var3 + 0x868) = 1;
        } else {
            *var1 = 2;
            return *(int*)(battleScene + 0xe28);
        }
        *var1 = *var1 + 1;
    } else if (var5 == 1) {
        if (IsMessageDismissed_ov023_021f4fc8() != 0 || *(int*)(var3 + 0x868) == 0) {
            *var1 = *var1 + 1;
        }
    } else if (var5 == 2) {
        ResetBattleEndPhaseState_ov023_021eefac((struct Struct_ov023_021eeaac_2*)var1);
        if (*(unsigned char*)(battleScene + 0x5af0) != 0 || *(int*)(battleScene + 0x7014) != 0) {
            int var11 = func_ov023_021f4438(battleScene);
            if (var11 != 0) return 0xd;
            *(int*)(battleScene + 0x7014) = 0;
        }
        return 0xe;
    }
    return *(int*)(battleScene + 0xe28);
#else
    GameState* gameState = GameState::GetInstance();
    int* phaseState = _ZZ21inline_ov023_021f4c04vE1s;
    int messageWindowAddress = GetMessageWindow_020421a0();
    unsigned char* messageWindow = (unsigned char*)messageWindowAddress;
    ClearMessageParams_02046380();
    func_0202ae18();
    void* zone = GetZone3D_02012fe4();
    int state = *phaseState;

    if (state == 0) {
        if (*(int*)(battleScene + 0x5768) != 0) {
            char text[0x100];
            unsigned char partyOrder[4];
            GameObject* combatant;
            int partyMemberCount = GetPartyOrder_020114ec((char*)gameState, partyOrder);
            unsigned char livingMemberCount = 0;
            unsigned char battleMemberCount = 0;
            int i;
            for (i = 0; i < partyMemberCount; i++) {
                combatant = gameState->GetCombatantByIndex(partyOrder[i]);
                if (combatant == NULL) continue;
                if (!IsPartyMemberInBattle_020a35e0(*(unsigned char**)(battleScene + 0x2a0), partyOrder[i])) continue;
                battleMemberCount = battleMemberCount + 1;
                void* status = *(void**)((char*)combatant + 0x130);
                if ((*(int*)status & 1) == 0) livingMemberCount = livingMemberCount + 1;
            }
            messageWindow[0x30] = battleMemberCount;
            messageWindow[0x31] = livingMemberCount;
            int hasLoot = func_ov023_021f4438(battleScene);
            char* goldMessage = (char*)FindStringInList_02072a68((struct StringList_02072a68_2*)(battleScene + 0x5904), 0x10);
            sprintf(text, goldMessage);
            SetMessageNumber_020465c0((struct MessageWindow_020465c0*)messageWindow, 0, *(int*)(battleScene + 0x5768));
            int isOnlyTreasureMapDroppedInGrotto = 0;
            if (*(unsigned char*)(battleScene + 0x5900) == 0 && *(int*)(battleScene + 0x6e24) != 0) {
                if (func_0201b5d8(*(unsigned short*)zone) != 0) isOnlyTreasureMapDroppedInGrotto = 1;
            }
            if (hasLoot != 0 && isOnlyTreasureMapDroppedInGrotto == 0) {
                char* addTag = (char*)FindStringInList_02072a68((struct StringList_02072a68_2*)(battleScene + 0x5904), 0x22);
                strcat(text, addTag);
            }
            StartMessage_0204500c(messageWindow, text, 1, 0xe3);
            messageWindow[0x19b2] = 0;
            *(int*)(messageWindow + 0x998) = 1;
        } else {
            *phaseState = 2;
            return *(int*)(battleScene + 0xeac);
        }
        *phaseState = *phaseState + 1;
    } else if (state == 1) {
        if (IsMessageDismissed_ov023_021f4fc8() != 0 || *(int*)(messageWindow + 0x998) == 0) {
            *phaseState = *phaseState + 1;
        }
    } else if (state == 2) {
        ResetBattleEndPhaseState_ov023_021eefac((struct Struct_ov023_021eeaac_2*)phaseState);
        if (*(unsigned char*)(battleScene + 0x5900) != 0 || *(int*)(battleScene + 0x6e24) != 0) {
            int hasCollectableLoot = func_ov023_021f4438(battleScene);
            if (hasCollectableLoot != 0) return 0xd;
            *(int*)(battleScene + 0x6e24) = 0;
        }
        return 0xe;
    }
    return *(int*)(battleScene + 0xeac);
#endif
}
