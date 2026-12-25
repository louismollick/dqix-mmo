#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
enum { Enum_ov003_02155e38_503 = 0x1f3 };
enum { Enum_ov003_02155e38_336 = 0x144 };
enum { Enum_ov003_02155e38_2384 = 0x8b8 };
#else
enum { Enum_ov003_02155e38_503 = 0x1f7 };
enum { Enum_ov003_02155e38_336 = 0x150 };
enum { Enum_ov003_02155e38_2384 = 0x950 };
#endif

extern "C" int func_02053c6c(unsigned char* arg0);
extern "C" void SetLevelStats_02083cbc(void* memberData, void* levelEntry, void* arg2);
extern "C" void CalculatePartyMemberStats_02083e28(void* memberData, int outStats);
extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);

extern "C" void func_ov017_021cc730(int arg0, unsigned char arg1, unsigned char arg2, unsigned char arg3);
extern "C" void QueuePartyMemberSeedBonusesPacket_ov017_021cf078(int memberIndex, unsigned short vocation, unsigned char recalculateStats);
extern "C" void QueuePartyMemberSkillPointsPackets_ov017_021ccc34(int memberIndex);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(int memberIndex, int updateDeathState, int recalculateStats, int redrawPanels);

// USA: ApplyAbbeyRevocation_ov003_02155e38
extern "C" ARM void ApplyAbbeyRevocation_ov003_02155e38(void* abbeyAddress) {
    char* abbey = (char*)abbeyAddress;
    GameState* gameState = GameState::GetInstance();
    signed char memberIndex = *(signed char*)(abbey + Enum_ov003_02155e38_503);
    GameObject* partyMember = gameState->GetPartyMemberByIndex(memberIndex);
    if (partyMember == 0) {
        return;
    }
    int partyMemberDataAddress = *(int*)((char*)partyMember + Enum_ov003_02155e38_336);
    int vocation = *(int*)((char*)partyMemberDataAddress + Enum_ov003_02155e38_2384);
    int memberDataAddress = func_02053c6c((unsigned char*)partyMember);
    char* memberData = (char*)memberDataAddress;
    *(short*)(memberData + vocation * 2 + 0x16c) = 1;
    unsigned char* revocationCounts = (unsigned char*)(memberData + 0x186);
    *(int*)(memberData + vocation * 4 + 0x138) = 0;
    unsigned char revocationCount = ++revocationCounts[vocation];
    if (revocationCount > 10) {
        revocationCounts[vocation] = revocationCount = 10;
    }
    SetLevelStats_02083cbc(memberData, abbey + 0x90, abbey + 0xcc);
    CalculatePartyMemberStats_02083e28(memberData, 0);
    *(unsigned short*)(*(char**)((char*)partyMember + 0x130) + 4) = *(unsigned short*)(*(char**)((char*)partyMember + 0x134) + 0x30);
    *(unsigned short*)(*(char**)((char*)partyMember + 0x130) + 6) = *(unsigned short*)(*(char**)((char*)partyMember + 0x134) + 0x32);
    if (IsLocalWirelessOn_0202b7d8((int*)func_0202ae18()) == 0) {
        return;
    }
    signed char packetMemberIndex = *(signed char*)(abbey + Enum_ov003_02155e38_503);
    func_ov017_021cc730(packetMemberIndex, 1, 0, 0);
    QueuePartyMemberSeedBonusesPacket_ov017_021cf078(packetMemberIndex, (unsigned char)vocation, 0);
    QueuePartyMemberSkillPointsPackets_ov017_021ccc34(packetMemberIndex);
    QueuePartyMemberStatusPacket_ov017_021c9e00(packetMemberIndex, 1, 0, 1);
}
