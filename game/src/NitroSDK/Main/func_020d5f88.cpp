#include <globaldefs.h>

extern "C" void SetWirelessReceiveCallback_020d4770(int, int, int);

// USA: StopWirelessRecordShare_020d5f88
extern "C" ARM int StopWirelessRecordShare_020d5f88(void* recordShare) {
    if (recordShare == NULL) return 6;
    if (*(unsigned short*)((char*)recordShare + 0x80e) == 0) return 3;
    SetWirelessReceiveCallback_020d4770(*(unsigned short*)((char*)recordShare + 0x816), 0, 0);
    *(unsigned short*)((char*)recordShare + 0x80e) = 0;
    *(unsigned short*)((char*)recordShare + 0x81c) = 0;
    return 0;
}
