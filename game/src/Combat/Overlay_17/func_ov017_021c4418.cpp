#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov017_021cc4f8_2384 = 0x8b8 };
#else
enum { Enum_ov017_021cc4f8_2384 = 0x950 };
#endif

#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct LocalWireless_0202c1a4;
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(struct LocalWireless_0202c1a4* wireless);
extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState* gameState, int index);
extern "C" int func_02053c6c(unsigned char* arg0);

extern "C" void func_ov017_021c41fc(int arg0, signed char arg1);
extern "C" ARM void SendPartyMemberBodyAppearance_ov017_021c4418(int memberIndex, signed char recipientIndex);
extern "C" ARM void func_ov017_021c45b4(int arg0);
extern "C" void func_ov017_021ce704(int arg0);
extern "C" ARM void QueuePartyMemberSeedBonusesPacket_ov017_021cf078(int memberIndex, unsigned short vocation, unsigned char recalculateStats);
extern "C" void SendPartyMemberEquippedItems_ov017_021c3fb4(int memberIndex, int requestModelLoad);
extern "C" void func_ov017_021cc730(int arg0, int arg1, int arg2, int arg3);
extern "C" ARM void QueuePartyMemberSkillPointsPackets_ov017_021ccc34(int memberIndex);
extern "C" void func_ov017_021ce524(short arg0);
extern "C" void func_ov017_021ccdac(int arg0);
extern "C" void func_ov017_021ccfd0(int arg0);
extern "C" ARM void func_ov017_021ce32c(int arg0);
extern "C" ARM void SendObjectPosition_ov017_021cee78(int objectIndex, unsigned char isFacingInstant);
extern "C" void SendPartyMemberHeldItems_ov017_021cff8c(int memberIndex, int isForced);
extern "C" ARM void func_ov017_021cfed0(unsigned char arg0, unsigned char arg1);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(int memberIndex, int updateDeathState, int recalculateStats, int redrawPanels);

struct Struct_ov017_021cc4f8 {
    unsigned char unknown_0_[4];
    unsigned char memberIndex_4_;
    unsigned char recipientIndex_5_;
    unsigned char unknown_6_[2];
    unsigned int requestedDetails_8_;
};

// USA: HandleMemberDetailsRequestPacket_ov017_021cc4f8
extern "C" ARM void HandleMemberDetailsRequestPacket_ov017_021cc4f8(signed char senderIndex, struct Struct_ov017_021cc4f8* packet, GameState* gameState, int gameResources, struct LocalWireless_0202c1a4* wireless) {
    int memberIndex = packet->memberIndex_4_;
    signed char protagonistObjectIndex = GetOwnProtagonistObjectIndex_0202c1a4(wireless);
    if (packet->recipientIndex_5_ != protagonistObjectIndex) return;

    int isStatusPacketNeeded = 0;
    unsigned int requestedDetails = packet->requestedDetails_8_;

    if (requestedDetails & 0x2) {
        func_ov017_021c41fc(memberIndex, senderIndex);
        SendPartyMemberBodyAppearance_ov017_021c4418(memberIndex, senderIndex);
    }
    if (requestedDetails & 0x4) {
        func_ov017_021c45b4(memberIndex);
    }
    if (requestedDetails & 0x8) {
        func_ov017_021ce704(memberIndex);
        GameObject* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
        if (partyMemberBase) {
            int memberData = func_02053c6c((unsigned char*)partyMemberBase);
            unsigned char vocation = *(int*)((char*)memberData + Enum_ov017_021cc4f8_2384) & 0xff;
            QueuePartyMemberSeedBonusesPacket_ov017_021cf078(memberIndex, vocation, 1);
        }
        isStatusPacketNeeded = 1;
    }
    if (requestedDetails & 0x1) {
        SendPartyMemberEquippedItems_ov017_021c3fb4(memberIndex, 1);
        isStatusPacketNeeded = 1;
    }
    if (requestedDetails & 0x10) {
        func_ov017_021cc730(memberIndex, 0, 0, 1);
        QueuePartyMemberSkillPointsPackets_ov017_021ccc34(memberIndex);
        func_ov017_021ce524((short)memberIndex);
    }
    if (requestedDetails & 0x40) {
        func_ov017_021ccdac(memberIndex);
    }
    if (requestedDetails & 0x20) {
        func_ov017_021ccfd0(memberIndex);
        isStatusPacketNeeded = 1;
    }
    if (requestedDetails & 0x80) {
        func_ov017_021ce32c(memberIndex);
    }
    if (requestedDetails & 0x100) {
        SendObjectPosition_ov017_021cee78(memberIndex, 0);
    }
    if (requestedDetails & 0x800) {
        SendPartyMemberHeldItems_ov017_021cff8c(memberIndex, 0);
    }
    if (requestedDetails & 0x200) {
        func_ov017_021cfed0((unsigned char)senderIndex, (unsigned char)memberIndex);
    }
    if (isStatusPacketNeeded) {
        QueuePartyMemberStatusPacket_ov017_021c9e00(memberIndex, 1, 0, 1);
    }
    if (!(requestedDetails & 0x1000)) return;
    QueuePartyMemberStatusPacket_ov017_021c9e00(memberIndex, 1, 0, 1);
}
