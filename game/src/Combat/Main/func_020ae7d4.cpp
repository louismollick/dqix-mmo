#include <globaldefs.h>

extern "C" bool IsEventPlaying_020ae4c8();
extern "C" void* GetZone3D_02012fe4(void);
extern "C" void SetAndSendEventFlag_020ae4ec(int eventFlagIndex, int isSet);

struct Struct_02017a94;
struct BMDJEntry_0201b600 { unsigned short id_0_; unsigned short unknown_2_; };
extern "C" struct BMDJEntry_0201b600* FindFirstBMDJEntry_0201b600(Struct_02017a94*, int, unsigned short);

// USA: func_020ae7d4
extern "C" ARM void func_020ae7d4(int arg0) {
    struct Struct_02017a94* var0 = (struct Struct_02017a94*)GetZone3D_02012fe4();
    if (*(unsigned short*)var0 != 0x1bbd) return;

    struct BMDJEntry_0201b600* var1 = FindFirstBMDJEntry_0201b600(var0, 0, 0xd);
    struct BMDJEntry_0201b600* var2 = FindFirstBMDJEntry_0201b600(var0, 0, 0xf);
    if (var1 == 0 || var2 == 0) return;

    if (!IsEventPlaying_020ae4c8()) {
        if (arg0 == 0) {
            var1->unknown_2_ &= ~0x4;
            var2->unknown_2_ |= 0x4;
        } else {
            var1->unknown_2_ |= 0x4;
            var2->unknown_2_ &= ~0x4;
        }
    }
    SetAndSendEventFlag_020ae4ec(9, arg0 != 0 ? 1 : 0);
}
