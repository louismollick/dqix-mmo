#include <globaldefs.h>

extern "C" bool IsEventPlaying_020ae4c8();
extern "C" void* GetZone3D_02012fe4(void);

struct Struct_02017a94;
struct BMDJEntry_0201b600 { unsigned short id_0_; unsigned short unknown_2_; };
extern "C" struct BMDJEntry_0201b600* FindFirstBMDJEntry_0201b600(Struct_02017a94*, int, unsigned short);

// USA: SetZoneBMDJEntryVisible_020ae694
extern "C" ARM void SetZoneBMDJEntryVisible_020ae694(int isVisible, int bmdjId, unsigned short entryId) {
    struct BMDJEntry_0201b600* entry;
    if (entryId == 0) return;
    if (IsEventPlaying_020ae4c8()) return;
    entry = FindFirstBMDJEntry_0201b600((struct Struct_02017a94*)GetZone3D_02012fe4(), bmdjId, entryId);
    if (entry == 0) return;
    if (isVisible == 0) {
        entry->unknown_2_ |= 0x4;
    } else {
        entry->unknown_2_ &= ~0x4;
    }
}
