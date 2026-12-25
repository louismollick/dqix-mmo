#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_02010604;
#if defined(jpn)
enum { Enum_ov017_0219cdc0_396 = 0x180 };
#else
enum { Enum_ov017_0219cdc0_396 = 0x18c };
#endif
extern "C" void* func_0202ae18();
extern "C" int GetProtagonistObjectIndex_020100a8(GameState*);
extern "C" void RevivePartyMember_02048150(GameObject*, int, int);
extern "C" int SetMotion_02033b88(Struct_02010604*, int);
extern "C" void func_ov017_021cedf4(int, int, int);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(int, int, int, int);
extern "C" void RebuildFieldPartyOrder_ov017_02191108(void*, int, int, int, int);
extern "C" GameObject* GetCompanionByIndex_0200ff58(GameState*, int);
extern "C" int GetLeaderObjectIndex_020546a8(void*);
extern "C" void LinkPartyFollowers_ov017_021907dc(int, int, int, int, int);
extern "C" void ClearFadeInOnMove_02039d58(unsigned char*);
extern "C" int IsNotLocalWirelessGuest_0202c508(void*);
extern "C" void* GetParty_02010828(GameState*);

static inline int inline_ov017_0219cdc0(unsigned short arg0, unsigned short arg1) { return arg0 == arg1; }
static inline int inline_ov017_0219cdc0_2(unsigned short arg0, unsigned short arg1) { return !inline_ov017_0219cdc0(arg0, arg1); }

// USA: ReviveMembersOnZoneEntry_ov017_0219cdc0
extern "C" ARM void ReviveMembersOnZoneEntry_ov017_0219cdc0(unsigned short zoneId, int isOwnParty, signed char memberIndex) {
    GameState* gameState = GameState::GetInstance();
    void* wireless = func_0202ae18();
    GameResources* gameResources = GetGameResources();
    int isSkyZone = !inline_ov017_0219cdc0_2(zoneId, 10100);
    unsigned short zoneGroup = (zoneId / 100) * 100;
    int isReviveZone = (isSkyZone | (zoneGroup == 4100)) != 0;
    isReviveZone = (isReviveZone | (zoneGroup == 4300)) != 0;
    isReviveZone = (isReviveZone | (zoneGroup == 4500)) != 0;
    isReviveZone = (isReviveZone | (zoneGroup == 6400)) != 0;
    int isOneHPRevive = (isSkyZone | (zoneGroup == 4300)) != 0;
    isOneHPRevive = (isOneHPRevive | (zoneGroup == 6400)) != 0;
    int isInnLobby = inline_ov017_0219cdc0(zoneId, 50101) != 0;
    isInnLobby = (isInnLobby | (zoneId == 50201)) != 0;
    isInnLobby = (isInnLobby | (zoneId == 50301)) != 0;
    isInnLobby = (isInnLobby | (zoneId == 50401)) != 0;
    if (isReviveZone) {
        int revivedObjectIndex = GetProtagonistObjectIndex_020100a8(gameState);
        if (!isOwnParty) revivedObjectIndex = memberIndex;
        GameObject* revivedMember = (GameObject*)gameState->GetPartyMemberByIndex(revivedObjectIndex);
        if (revivedMember && (**(unsigned int**)((char*)revivedMember + 0x130) & 1)) {
            if (isOneHPRevive) RevivePartyMember_02048150(revivedMember, 1, 1);
            else RevivePartyMember_02048150(revivedMember, 0, 1);
            (*(unsigned int*)((char*)revivedMember + Enum_ov017_0219cdc0_396)) &= ~1;
            SetMotion_02033b88((Struct_02010604*)revivedMember, 0);
            if (isOwnParty) {
                func_ov017_021cedf4(revivedObjectIndex, 1, 0);
                QueuePartyMemberStatusPacket_ov017_021c9e00(revivedObjectIndex, 0, 0, 1);
                RebuildFieldPartyOrder_ov017_02191108(gameResources, 1, 1, 1, 1);
            } else {
                if (gameState->GetPartyMemberByIndex(revivedObjectIndex)) {
                    GameObject* companion = GetCompanionByIndex_0200ff58(gameState, memberIndex);
                    if (companion) revivedObjectIndex = GetLeaderObjectIndex_020546a8(companion);
                    LinkPartyFollowers_ov017_021907dc((int)gameResources, revivedObjectIndex, 1, 1, 1);
                    GameObject* leader = (GameObject*)gameState->GetPartyMemberByIndex(revivedObjectIndex);
                    if (leader) {
                        leader->obj3D_.SetInheritedAlpha(31);
                        ClearFadeInOnMove_02039d58((unsigned char*)leader);
                    }
                }
            }
        }
    }
    if (isInnLobby && IsNotLocalWirelessGuest_0202c508(wireless) && isOwnParty) {
        unsigned char* party = (unsigned char*)GetParty_02010828(gameState);
        GameObject* partyMember;
        int isProtagonistReviveNeeded;
        int i;
        int memberObjectIndex;
        isProtagonistReviveNeeded = 1;
        for (i = 0; i < party[0xf7c]; i++) {
            memberObjectIndex = (party + i)[0xf78];
            partyMember = (GameObject*)gameState->GetPartyMemberByIndex(memberObjectIndex);
            if (!partyMember) continue;
            GameObject* part = gameState->GetGameObjectByIndex(memberObjectIndex * 12 + 20);
            if (part && (part->obj3D_.unknown_2_ == 9031 || part->obj3D_.unknown_2_ == 9032 || part->obj3D_.unknown_2_ == 9033)) {
                if (**(unsigned int**)((char*)partyMember + 0x130) & 1) {
                    RevivePartyMember_02048150(partyMember, 0, 1);
                    (*(unsigned int*)((char*)partyMember + Enum_ov017_0219cdc0_396)) &= ~1;
                    SetMotion_02033b88((Struct_02010604*)partyMember, 0);
                    func_ov017_021cedf4(memberObjectIndex, 1, 0);
                    QueuePartyMemberStatusPacket_ov017_021c9e00(memberObjectIndex, 0, 0, 1);
                    RebuildFieldPartyOrder_ov017_02191108(gameResources, 1, 1, 1, 1);
                }
            } else if (memberObjectIndex && !(**(unsigned int**)((char*)partyMember + 0x130) & 1)) isProtagonistReviveNeeded = 0;
        }
        if (isProtagonistReviveNeeded && isOwnParty) {
            GameObject* protagonist = (GameObject*)gameState->GetProtagonist();
            if (protagonist && (**(unsigned int**)((char*)protagonist + 0x130) & 1)) {
                RevivePartyMember_02048150(protagonist, 0, 1);
                (*(unsigned int*)((char*)protagonist + Enum_ov017_0219cdc0_396)) &= ~1;
                SetMotion_02033b88((Struct_02010604*)protagonist, 0);
                func_ov017_021cedf4(0, 1, 0);
                QueuePartyMemberStatusPacket_ov017_021c9e00(0, 0, 0, 1);
                RebuildFieldPartyOrder_ov017_02191108(gameResources, 1, 1, 1, 1);
            }
        }
    }
}
