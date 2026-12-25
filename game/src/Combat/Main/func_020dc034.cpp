#include <globaldefs.h>
#include "Graphics/itcm/VRAMStaging.h"

extern "C" void func_020c89c4(void);
extern "C" void func_020c89d4(void);

struct Struct_020c93bc;
extern "C" void ZeroInitializeVCounterAlarm_020c93bc(struct Struct_020c93bc* alarm);

extern "C" void SetRepeatingVCounterAlarm_020c93d0(void*, int, int, void*, void*);
void SendStagedVRAMDataToVRAM(void*);

extern unsigned int g_stagingManagerInstance[];
extern int gVRAMStagingVCounterAlarm_0214e5bc;

// USA: InitVRAMStaging_020dc034
extern "C" ARM void InitVRAMStaging_020dc034(void) {
    func_020c89c4();
    func_020c89d4();
    ((VRAMStagingManager*)g_stagingManagerInstance)->ZeroInitialize();
    ZeroInitializeVCounterAlarm_020c93bc((struct Struct_020c93bc*)&gVRAMStagingVCounterAlarm_0214e5bc);
    SetRepeatingVCounterAlarm_020c93d0(&gVRAMStagingVCounterAlarm_0214e5bc, 0xc0, 0xf, (void*)SendStagedVRAMDataToVRAM, g_stagingManagerInstance);
}
