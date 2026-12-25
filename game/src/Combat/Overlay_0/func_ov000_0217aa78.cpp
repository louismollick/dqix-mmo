#include <globaldefs.h>

#if defined(jpn)
#define REGION_OFFSET_0 0x800
#define REGION_OFFSET_1 0xc8
#define REGION_OFFSET_2 0xca
#else
#define REGION_OFFSET_0 0x900
#define REGION_OFFSET_1 0x60
#define REGION_OFFSET_2 0x62
#endif

#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

extern "C" int func_02053c6c(unsigned char* arg0);
extern "C" int GetPanelSpell_ov000_02171674(void* panel, int index);
extern "C" int GetPanelAbility_ov000_0217199c(void* panel, int index);

// USA: FindSavedActionIndex_ov000_0217aa78
extern "C" ARM int FindSavedActionIndex_ov000_0217aa78(void* panel, int entryCount, int isAbility) {
    if (panel == 0) {
        return 0;
    }
    char memberIndex = (char)(*(int*)((char*)panel + 0x4c));
    GameState* gameState = GameState::GetInstance();
    GameObject* partyMember = gameState->GetPartyMemberByIndex(memberIndex);
    if (partyMember == 0) {
        return 0;
    }
    int memberData = func_02053c6c((unsigned char*)partyMember);
    if (memberData == 0) {
        return 0;
    }
    unsigned short savedActionId = *(unsigned short*)((char*)memberData + REGION_OFFSET_0 + REGION_OFFSET_1);
    if (isAbility != 0) {
        savedActionId = *(unsigned short*)((char*)memberData + REGION_OFFSET_0 + REGION_OFFSET_2);
    }
    short i;
    for (i = 0; i < entryCount; i = (short)(i + 1)) {
        int* entry = (int*)GetPanelSpell_ov000_02171674(panel, i);
        if (isAbility != 0) {
            entry = (int*)GetPanelAbility_ov000_0217199c(panel, i);
        }
        if (entry != 0) {
            int idWord = entry[1];
            if (savedActionId == (unsigned int)(idWord << 20) >> 20) {
                return i;
            }
        }
    }
    if (isAbility != 0) {
        *(unsigned short*)((char*)memberData + REGION_OFFSET_0 + REGION_OFFSET_2) = 0;
    } else {
        *(unsigned short*)((char*)memberData + REGION_OFFSET_0 + REGION_OFFSET_1) = 0;
    }
    return 0;
}
