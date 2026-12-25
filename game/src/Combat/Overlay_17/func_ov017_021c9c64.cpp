#include <globaldefs.h>

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);
extern "C" void EndBattle_ov017_021c9954(int battleId, int arg1, int isFieldMonsterKept, void* memberIndex);

// USA: EndBattleAndNotifyPlayers_ov017_021c9c64
extern "C" ARM void EndBattleAndNotifyPlayers_ov017_021c9c64(unsigned short battleId, unsigned char isFieldMonsterKept) {
    void* packetQueue = func_0202ae24();
    unsigned char packet[0x14];
    packet[0] = 0x7c;
    *(unsigned short*)(packet + 4) = battleId;
    packet[6] = isFieldMonsterKept;
    QueueOutgoingPacket_0205e330(packetQueue, packet, 0);
    EndBattle_ov017_021c9954(battleId, 1, isFieldMonsterKept, (void*)-1);
}
