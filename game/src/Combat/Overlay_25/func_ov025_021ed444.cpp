#include <globaldefs.h>

// USA: InsertBattleMessage_ov025_021ed444
#pragma optimize_for_size off
#pragma opt_common_subs off
extern "C" ARM int InsertBattleMessage_ov025_021ed444(char* messageQueue, int messageId, int targetIndex, int messageKind, int result, short actorIndex, unsigned short waitTime) {
    if (messageKind >= 6) return -1;
    int insertedSerial = -1;
    if (messageId != 0) {
        unsigned char messageCount = *(unsigned char*)(messageQueue + 0x150);
        if (messageCount < 0x10) {
            short insertIndex = *(short*)(messageQueue + 0x15c);
            int i;
            for (i = messageCount - 1; i >= insertIndex; i--) {
                int nextIndex = i + 1;
                *(unsigned short*)(messageQueue + nextIndex * 2) = *(unsigned short*)(messageQueue + i * 2);
                *(short*)(messageQueue + nextIndex * 2 + 0x20) = *(short*)(messageQueue + i * 2 + 0x20);
                *(unsigned char*)(messageQueue + nextIndex + 0xa0) = *(unsigned char*)(messageQueue + i + 0xa0);
                *(int*)(messageQueue + nextIndex * 4 + 0xb0) = *(int*)(messageQueue + i * 4 + 0xb0);
                *(short*)(messageQueue + nextIndex * 2 + 0x60) = *(short*)(messageQueue + i * 2 + 0x60);
                *(short*)(messageQueue + nextIndex * 2 + 0x40) = *(short*)(messageQueue + i * 2 + 0x40);
                *(unsigned short*)(messageQueue + nextIndex * 2 + 0x80) = *(unsigned short*)(messageQueue + i * 2 + 0x80);
            }
            *(unsigned short*)(messageQueue + insertIndex * 2) = messageId;
            *(short*)(messageQueue + insertIndex * 2 + 0x20) = targetIndex;
            *(unsigned char*)(messageQueue + insertIndex + 0xa0) = messageKind;
            *(int*)(messageQueue + insertIndex * 4 + 0xb0) = result;
            if (*(short*)(messageQueue + 0x152) == 0x7fff) {
                *(short*)(messageQueue + 0x152) = 0;
            }
            *(short*)(messageQueue + 0x152) = *(short*)(messageQueue + 0x152) + 1;
            short serial = *(short*)(messageQueue + 0x152);
            *(short*)(messageQueue + insertIndex * 2 + 0x60) = serial;
            *(short*)(messageQueue + insertIndex * 2 + 0x40) = actorIndex;
            *(unsigned short*)(messageQueue + insertIndex * 2 + 0x80) = waitTime;
            messageCount = *(unsigned char*)(messageQueue + 0x150);
            *(unsigned char*)(messageQueue + 0x150) = messageCount + 1;
            insertedSerial = serial;
        }
    }
    return insertedSerial;
}
