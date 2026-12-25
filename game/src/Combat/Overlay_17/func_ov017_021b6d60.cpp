#if defined(jpn)
enum { Enum_ov017_021b6d60_340 = 0x148, Enum_ov017_021b6d60_47 = 0xb, Enum_ov017_021b6d60_860 = 0x13c };
#else
enum { Enum_ov017_021b6d60_340 = 0x154, Enum_ov017_021b6d60_47 = 0x2f, Enum_ov017_021b6d60_860 = 0x35c };
#endif

#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_02052e2c;

struct Struct_ov017_021b6d60 {
    unsigned char firstCharacter_0_;
    unsigned char unknown_1_[Enum_ov017_021b6d60_47];
};

extern "C" void InitPattyMember_02086404(void* pattyMember);
extern "C" int func_02053c6c(unsigned char* arg0);
extern "C" short* GetAppearance_02052e2c(struct Struct_02052e2c* gameObject);
extern "C" void BuildPattyMember_020830cc(void* memberData, void* pattyMember);
extern "C" int GetResources_0200fb8c(int* gameState);
extern "C" void InitPartyMemberData_02082828(void* memberData);
extern "C" void func_020545ac(short* arg0);
extern "C" void RemovePartyMember_ov017_02190264(int gameResources, int memberIndex);
extern "C" void RebuildFieldPartyOrder_ov017_02191108(int, int, int, int, int);
extern "C" void RebuildPartyOrders_ov017_02191234(int gameResources);
extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" void func_ov017_021cc68c(int arg0);

// USA: ConvertPartyMemberToPattyMember_ov017_021b6d60
extern "C" ARM int ConvertPartyMemberToPattyMember_ov017_021b6d60(int memberIndex, void* pattyMember) {
    InitPattyMember_02086404(pattyMember);
    GameState* gameState = GameState::GetInstance();
    GameObject* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
    if (partyMemberBase == NULL) {
        return 0;
    }
    void* memberData = (void*)func_02053c6c((unsigned char*)partyMemberBase);
    short* appearance = GetAppearance_02052e2c((struct Struct_02052e2c*)partyMemberBase);
    if (memberData == NULL) {
        return 0;
    }
    if (appearance == NULL) {
        return 0;
    }
    BuildPattyMember_020830cc(memberData, pattyMember);
    int gameResources = GetResources_0200fb8c((int*)gameState);
    InitPartyMemberData_02082828(memberData);
    short* modelMemory = *(short**)((char*)partyMemberBase + Enum_ov017_021b6d60_340);
    if (modelMemory != NULL) {
        func_020545ac(modelMemory);
    }
    RemovePartyMember_ov017_02190264(gameResources, memberIndex);
    RebuildFieldPartyOrder_ov017_02191108(gameResources, 1, 1, 1, 1);
    RebuildPartyOrders_ov017_02191234(gameResources);
    struct Struct_ov017_021b6d60* storedName = (struct Struct_ov017_021b6d60*)(((char*)gameResources + Enum_ov017_021b6d60_860) + 0x4000);
    storedName += memberIndex;
    storedName->firstCharacter_0_ = 0;
    void* wireless = func_0202ae18();
    if (IsLocalWirelessOn_0202b7d8((int*)wireless)) {
        if (IsNotLocalWirelessGuest_0202c508(wireless)) {
            func_ov017_021cc68c(memberIndex);
        }
    }
    return pattyMember != NULL;
}
