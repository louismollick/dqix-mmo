#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameStrings.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define RG(u, j) (j)
extern "C" int func_02042638(char* arg0, int arg1, int arg2);
#define func_02041fac func_02042638
#else
#define RG(u, j) (u)
#endif

extern "C" void GetExistingPartyOrder_020dc4d0(signed char* outPartyOrder, signed char* outCount);
struct PartyMember_0205faf4_11;
extern "C" int IsNPCCompanion_02061bd8(struct PartyMember_0205faf4_11* partyMember);

struct Struct_0201099c_3;
extern "C" int AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char* buffer, int entryIndex);
extern "C" int func_02041fac(char* arg0, int arg1, int arg2);
extern "C" int AppendTextColorTag_02041e70(char* buffer, int colorIndex);
extern "C" int AppendMenuEntry_02041b70(char* buffer, int entryIndex, const char* text);
extern "C" int AppendText_02042058(char* buffer, const char* text);
extern "C" int GetPartyMemberTextColor_ov002_02159774(void* menu, int memberIndex, int isTargetWindow, int isWirelessStatusChecked, int isPairedZoneAllowed);

// USA: BuildAttributesMemberListWindowText_ov002_0215e250
extern "C" ARM void BuildAttributesMemberListWindowText_ov002_0215e250(unsigned char* menu, char* buffer, int hasFrame) {
    if (buffer == NULL) return;

    GameState* gameState = GameState::GetInstance();
    int cursorIndex = *(short*)(menu + RG(0x1bf6, 0x1abe));

    signed char partyOrder[7];
    signed char memberCount;
    GetExistingPartyOrder_020dc4d0(partyOrder, &memberCount);

    signed char companionCount = 0;
    for (int i = 0; i < memberCount; i++) {
        GameObject* memberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, partyOrder[i]);
        if (memberBase != NULL) {
            if (IsNPCCompanion_02061bd8((struct PartyMember_0205faf4_11*)memberBase) != 0) {
                companionCount++;
            }
        }
    }
    memberCount = memberCount - companionCount;

    int orderIndex = 0;
    if (hasFrame) {
        AppendFrameTag_02041c08(buffer, cursorIndex, 8, 5, 5, 5);
    }
    AppendCursorTag_02041ea4(buffer, cursorIndex);

    int title = ((int)((StringList*)((struct Struct_0201099c_3*)(menu + RG(0x20, 0x8))))->GetString(2));
    func_02041fac(buffer, title, 0x16);

    for (int i = 0; i < memberCount; i++) {
        GameObject* member = gameState->GetPartyMemberByIndex(partyOrder[orderIndex]);
        if (member != NULL) {
            GameObject* memberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, partyOrder[orderIndex]);
            if (IsNPCCompanion_02061bd8((struct PartyMember_0205faf4_11*)memberBase) != 0) {
                for (int j = 0; j < 4; j++) {
                    orderIndex = (orderIndex + 1) % 4;
                    if (orderIndex == 0) break;
                    GameObject* candidateBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, partyOrder[orderIndex]);
                    if (candidateBase == NULL) continue;
                    if (IsNPCCompanion_02061bd8((struct PartyMember_0205faf4_11*)candidateBase) != 0) continue;
                    gameState->GetPartyMemberByIndex(partyOrder[orderIndex]);
                    break;
                }
            }

            int color = GetPartyMemberTextColor_ov002_02159774(menu, partyOrder[orderIndex], 0, 1, 1);
            AppendTextColorTag_02041e70(buffer, color);
            AppendMenuEntry_02041b70(buffer, i, (const char*)(menu + RG(0x1ab0, 0x1a08) + partyOrder[orderIndex] * RG(0x3c, 0x18)));
            AppendTextColorTag_02041e70(buffer, 0xf);
            AppendText_02042058(buffer, *(const char**)(menu + 0x1000 + RG(0xbdc, 0xaa4)));

            orderIndex++;
        }
    }

#if defined(jpn)
    AppendMenuEntry_02041b70(buffer, memberCount, (const char*)((int)((StringList*)((struct Struct_0201099c_3*)(menu + 0x8)))->GetString(0x76d)));
#else
    AppendMenuEntry_02041b70(buffer, memberCount, (const char*)((int)GetGameString((eGameString)(0x1a))));
#endif
}
