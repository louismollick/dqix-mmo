#include <globaldefs.h>

// USA: QueueBattleMessage_ov025_021ed380
extern "C" ARM int QueueBattleMessage_ov025_021ed380(char* messageQueue, int messageId, int targetIndex, int messageKind, int result, short actorIndex, unsigned short waitTime) {
    if (messageKind >= 6) return -1;

    int queuedSerial = -1;
    if (messageId != 0) {
        unsigned char messageIndex = *(unsigned char*)(messageQueue + 0x150);
        if (messageIndex < 0x10) {
            *(unsigned short*)(messageQueue + messageIndex * 2) = messageId;
            messageIndex = *(unsigned char*)(messageQueue + 0x150);
            *(short*)(messageQueue + messageIndex * 2 + 0x20) = targetIndex;
            messageIndex = *(unsigned char*)(messageQueue + 0x150);
            *(unsigned char*)(messageQueue + messageIndex + 0xa0) = messageKind;
            messageIndex = *(unsigned char*)(messageQueue + 0x150);
            *(int*)(messageQueue + messageIndex * 4 + 0xb0) = result;

            if (*(short*)(messageQueue + 0x152) == 0x7fff) {
                *(short*)(messageQueue + 0x152) = 0;
            }
            *(short*)(messageQueue + 0x152) = *(short*)(messageQueue + 0x152) + 1;
            short serial = *(short*)(messageQueue + 0x152);

            messageIndex = *(unsigned char*)(messageQueue + 0x150);
            *(short*)(messageQueue + messageIndex * 2 + 0x60) = serial;
            messageIndex = *(unsigned char*)(messageQueue + 0x150);
            *(short*)(messageQueue + messageIndex * 2 + 0x40) = actorIndex;
            messageIndex = *(unsigned char*)(messageQueue + 0x150);
            *(unsigned short*)(messageQueue + messageIndex * 2 + 0x80) = waitTime;
            messageIndex = *(unsigned char*)(messageQueue + 0x150);
            *(unsigned char*)(messageQueue + 0x150) = messageIndex + 1;
            queuedSerial = serial;
        }
    }
    return queuedSerial;
}
