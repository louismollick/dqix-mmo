#include <globaldefs.h>

extern "C" void* GetZone3D_02012fe4(void);
extern "C" void SetZoneBMDJEntryVisible_020ae694(int isVisible, int bmdjId, unsigned short entryId);
extern "C" void SetAndSendEventFlag_020ae4ec(int eventFlagIndex, int isSet);

// USA: func_020ae6e8
extern "C" ARM void func_020ae6e8(int arg0) {
    if (*(unsigned short*)GetZone3D_02012fe4() != 0x2010) return;
    SetZoneBMDJEntryVisible_020ae694(arg0, 0, 2);
    SetAndSendEventFlag_020ae4ec(0, arg0 == 0);
}
