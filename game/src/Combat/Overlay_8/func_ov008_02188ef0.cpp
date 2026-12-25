#include <globaldefs.h>

extern "C" void RequestAccoladeDisplayClose_ov023_021eb414(char*, unsigned int);

// USA: CloseBattleRecordsOnHostDisconnect_ov008_02188ef0
extern "C" ARM void CloseBattleRecordsOnHostDisconnect_ov008_02188ef0(char* battleRecords) {
    unsigned int flags = *(unsigned int*)(battleRecords + 0xb18);
    if ((flags & 0x100000) == 0 || (flags & 0x200000) != 0) { return; }
    if (*(unsigned char*)(battleRecords + 0xb2a) != 0) { return; }
    char* accoladeDisplay = *(char**)(battleRecords + 0xb08);
    if (accoladeDisplay != 0) {
        unsigned int displayFlags = *(unsigned short*)(accoladeDisplay + 0x438);
        if ((displayFlags & 0x4) == 0) {
            RequestAccoladeDisplayClose_ov023_021eb414(accoladeDisplay, displayFlags);
        }
    }
    *(unsigned char*)(battleRecords + 0xb13) = 0;
    *(unsigned char*)(battleRecords + 0xb10) = 0xd;
    *(unsigned char*)(battleRecords + 0xb11) = 0;
    *(unsigned char*)(battleRecords + 0xb2a) = *(unsigned char*)(battleRecords + 0xb2a) + 1;
}
