#include <globaldefs.h>
#include "Graphics/OBJSpriteSet.h"

struct TextWindowManager_0205d81c;

extern "C" struct TextWindow_0205d0e0* FindTextWindow_0205d81c(struct TextWindowManager_0205d81c*, int);
extern "C" int IsTextWindowReady_0204c7cc(unsigned char*);
extern "C" void* GetSpriteSetMetatile_ov013_02184338(void*, unsigned int);

struct Struct_ov013_02186db4 {
    unsigned char unknown_0_[0x14];
    int positionX_14_;
    int positionY_18_;
    unsigned char unknown_1c_[6];
    unsigned char destinationObjIndex_22_;
    unsigned char unknown_23_[3];
    unsigned char priority_26_;
};

// USA: DrawSkillPointAllocationVocationIcon_ov013_02186db4
extern "C" ARM void DrawSkillPointAllocationVocationIcon_ov013_02186db4(void* allocationWindows) {
    unsigned char* allocationWindowsBytes = (unsigned char*)allocationWindows;

    if (*(void**)(allocationWindowsBytes + 0x18) == 0) return;

    unsigned char* statusWindow = (unsigned char*)FindTextWindow_0205d81c((struct TextWindowManager_0205d81c*)(allocationWindowsBytes + 0x38), 4);
    if (statusWindow == 0) return;
    if (IsTextWindowReady_0204c7cc(statusWindow) == 0) return;
    if ((statusWindow[0xc5] & 0x20) != 0) return;

    int metatileIndex = 0x2a;
    if (allocationWindowsBytes[0x640] != 0) metatileIndex = 0x20;

    Struct_ov013_02186db4* metatile = (Struct_ov013_02186db4*)GetSpriteSetMetatile_ov013_02184338(*(void**)(allocationWindowsBytes + 0x18), (unsigned short)metatileIndex);
    if (metatile == 0) return;

    short x = *(short*)(statusWindow + 0xac);
    short y = *(short*)(statusWindow + 0xae);
    short iconOffset = *(short*)(allocationWindowsBytes + 0x1e);
    x *= 8;
    y *= 8;
    x += iconOffset + 3;
    y += 3;
    metatile->positionX_14_ = x * 0x1000;
    metatile->positionY_18_ = y * 0x1000;
    metatile->priority_26_ = 1;
    metatile->destinationObjIndex_22_ = 0x20;
    ((OBJSpriteSet*)(*(void**)(allocationWindowsBytes + 0x18)))->DrawMetatile((OBJSpriteSet::Metatile*)(metatile));
}
