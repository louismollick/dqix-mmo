#include <globaldefs.h>

extern "C" void* GetZone3D_02012fe4(void);
extern "C" void SetZoneBMDJEntryVisible_020ae694(int isVisible, int bmdjId, unsigned short entryId);
extern "C" void SetAndSendEventFlag_020ae4ec(int eventFlagIndex, int isSet);

// USA: func_020ae990
extern "C" ARM void func_020ae990(int arg0) {
    if (*(unsigned short*)GetZone3D_02012fe4() != 0x1647) return;
    if (arg0 == 0) {
        SetZoneBMDJEntryVisible_020ae694(1, 0, 4);
    } else {
        SetZoneBMDJEntryVisible_020ae694(0, 0, 4);
    }
    SetAndSendEventFlag_020ae4ec(0x2e, arg0 != 0);
}
