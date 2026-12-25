#include <globaldefs.h>
#include "NitroSDK/ProcessorContext.h"

#if defined(jpn)
#define func_020ca458 func_020cbf24
#endif

struct ValueQueue_ov031_0224e204;
extern "C" void InitValueQueue_020c7de4(ValueQueue_ov031_0224e204* queue, int entries, int capacity);
bool IsContextInactive(ProcessorContext* context);
extern "C" void func_020ca458(unsigned int arg0, void* arg1, int arg2);
extern "C" void func_ov031_0224599c(void);

extern ProcessorContext gWirelessConnectContext_ov031_02291f80;
extern int gWirelessConnectParameters_ov031_0224c954;
extern int gWirelessConnectEvents_ov031_02291f60;
extern int gWirelessConnectEventBuffer_ov031_02291f44;
extern int gWirelessConnectState_ov031_02291f24;
extern int gFoundAccessPointDescription_ov031_02292040;
extern int data_ov032_02292500;

// USA: func_ov031_0224587c
extern "C" ARM void func_ov031_0224587c(void* arg0) {
    if (gWirelessConnectContext_ov031_02291f80.uniqueID != 0) {
        if (!IsContextInactive(&gWirelessConnectContext_ov031_02291f80)) {
            return;
        }
    }
    *(int*)((char*)&gWirelessConnectParameters_ov031_0224c954 + 4) = (int)arg0;
    InitValueQueue_020c7de4((ValueQueue_ov031_0224e204*)&gWirelessConnectEvents_ov031_02291f60, (int)&gWirelessConnectEventBuffer_ov031_02291f44, 3);
    *(int*)((char*)&gWirelessConnectState_ov031_02291f24 + 0x1c) = 0;
    *(int*)((char*)&gWirelessConnectState_ov031_02291f24 + 0x18) = 0;
    func_020ca458(0, &gFoundAccessPointDescription_ov031_02292040, 0xc0);
    PopulateContext(&gWirelessConnectContext_ov031_02291f80, (unsigned int)func_ov031_0224599c, 0, (unsigned int)&data_ov032_02292500, 0x400, 0x18);
    *(int*)((char*)&gWirelessConnectState_ov031_02291f24 + 4) = 0;
    MarkContextReadyAndSwitch(&gWirelessConnectContext_ov031_02291f80);
}
