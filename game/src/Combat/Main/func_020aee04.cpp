#include <globaldefs.h>

extern "C" unsigned short* GetZone3D_02012fe4(void);
extern "C" void SetZoneBMDJEntryVisible_020ae694(int, int, unsigned short);
extern "C" void SetAndSendEventFlag_020ae4ec(int eventFlagIndex, int isSet);

// USA: func_020aee04
extern "C" ARM void func_020aee04(int arg0, int arg1) {
    if (*GetZone3D_02012fe4() != 0x1cea) return;
    if (arg0 == 1) {
        int var0 = 0x4e;
        for (; var0 <= 0x58; var0++) {
            SetZoneBMDJEntryVisible_020ae694((unsigned char)arg1, 0, var0);
        }
        SetAndSendEventFlag_020ae4ec(0x47, arg1 != 0);
    } else if (arg0 == 0) {
        int var1 = 0x37;
        for (; var1 <= 0x4b; var1++) {
            SetZoneBMDJEntryVisible_020ae694((unsigned char)arg1, 0, var1);
        }
        SetAndSendEventFlag_020ae4ec(0x48, arg1 != 0);
    }
}
