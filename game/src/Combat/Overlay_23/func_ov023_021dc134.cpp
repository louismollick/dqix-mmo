#include <globaldefs.h>
#include "std_library_functions.h"
#include "Memory/SafeAllocator.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/StringList.h"

struct StringTable_0201099c_14;
extern "C" void* func_020df828(void* arg0);
extern "C" void ResetLayout_ov023_021e20c0(void* layout);
struct Sprite_02043368_2;
extern "C" void func_ov023_021db0d4(void* arg0, int arg1);
extern "C" void ClearItemInfoPanelTexts_ov023_021dce88(void* panel);

struct Struct_ov023_021ff9e0_3 {
    void* unknown_0_;   // 0x0
    int pCharacterData_4_;     // 0x4
    void* unknown1_8_;   // 0x8
    int unknown1_c_;     // 0xc
    int unknown_10_;    // 0x10
    void* pStringList_14_;  // 0x14
    int unknown1_18_;    // 0x18
    unsigned char unknown_1c_[0x20 - 0x1c];
    void* pItemInfoPanel_20_;  // 0x20
    void* unknown_24_;  // 0x24
    void* unknown_28_;  // 0x28

};
extern struct Struct_ov023_021ff9e0_3 data_ov023_021ff9e0;
extern char data_ov023_021ffa0c;

struct Struct_ov023_021dc134 {
    unsigned char unknown_0_0_ : 1;
    unsigned char unknown_0_1_ : 1;
    unsigned char unknown_0_2_ : 6;
};

// USA: InitItemInfoPanel_ov023_021dc134
extern "C" ARM void InitItemInfoPanel_ov023_021dc134(void* panel, short itemId, int isEmbedded) {
 enum {Enum_ov023_021dc134_296=0x128, Enum_ov023_021dc134_297=0x129, Enum_ov023_021dc134_300=0x12c, Enum_ov023_021dc134_384=0x180, Enum_ov023_021dc134_1584=0x630, Enum_ov023_021dc134_256=0x100, Enum_ov023_021dc134_1840=0x730, Enum_ov023_021dc134_1844=0x734, Enum_ov023_021dc134_1848=0x738, Enum_ov023_021dc134_1880=0x758, Enum_ov023_021dc134_1884=0x75c, Enum_ov023_021dc134_1888=0x760, Enum_ov023_021dc134_1892=0x764, Enum_ov023_021dc134_1896=0x768, Enum_ov023_021dc134_1900=0x76c, Enum_ov023_021dc134_1904=0x770, Enum_ov023_021dc134_1906=0x772, Enum_ov023_021dc134_1908=0x774, Enum_ov023_021dc134_1910=0x776, Enum_ov023_021dc134_1911=0x777, Enum_ov023_021dc134_1912=0x778, Enum_ov023_021dc134_1913=0x779, Enum_ov023_021dc134_1914=0x77a, Enum_ov023_021dc134_1915=0x77b, Enum_ov023_021dc134_1916=0x77c, Enum_ov023_021dc134_1917=0x77d, Enum_ov023_021dc134_1918=0x77e, Enum_ov023_021dc134_1920=0x780, Enum_ov023_021dc134_1945=0x799, Enum_ov023_021dc134_1946=0x79a, Enum_ov023_021dc134_1947=0x79b};
    char* panelBytes = (char*)panel;

    data_ov023_021ff9e0.pCharacterData_4_ = 0;

    ((SafeAllocator*)(panelBytes + 0x0))->ResetAllocatorPointer();
    ((SafeAllocator*)(panelBytes + 0x14))->ResetAllocatorPointer();
    ((SafeAllocator*)(panelBytes + 0x28))->ResetAllocatorPointer();

    *(int*)(panelBytes + 0x3c) = 0;
    *(int*)(panelBytes + 0x40) = 0;
    *(int*)(panelBytes + 0x44) = 0;
    *(int*)(panelBytes + 0x48) = 0;
    *(int*)(panelBytes + 0x4c) = 0;
    *(int*)(panelBytes + 0x50) = 0;
    ((StringList*)((struct StringTable_0201099c_14*)(panelBytes + 0x54)))->Reset();

    func_020df828(panelBytes + 0x6c);
    func_020df828(panelBytes + 0x7c);

    ((StringList*)((struct StringTable_0201099c_14*)(panelBytes + 0x8c)))->Reset();
    ((StringList*)((struct StringTable_0201099c_14*)(panelBytes + 0xa4)))->Reset();

    *(int*)(panelBytes + 0xc4) = 0;
    *(int*)(panelBytes + 0xc8) = 0;
    ResetLayout_ov023_021e20c0(panelBytes + 0xcc);

    *(unsigned char*)(panelBytes + Enum_ov023_021dc134_296) = 0;
    *(unsigned char*)(panelBytes + Enum_ov023_021dc134_297) = 0;
    ((OBJSpriteSet*)(panelBytes + Enum_ov023_021dc134_300))->Reset();

    for (unsigned char i = 0; i < 30; i++) {
        ((OBJSpriteSet::Metatile*)((struct Sprite_02043368_2*)(panelBytes + Enum_ov023_021dc134_384 + i * 0x28)))->Reset();
    }

    memset(panelBytes + Enum_ov023_021dc134_1584, 0, Enum_ov023_021dc134_256);

    *(int*)(panelBytes + Enum_ov023_021dc134_1840) = 0;
    *(int*)(panelBytes + Enum_ov023_021dc134_1844) = -1;
    for (int i = 0; i < 7; i++) {
        *(int*)(panelBytes + Enum_ov023_021dc134_1848 + i * 4) = -1;
    }

    *(int*)(panelBytes + Enum_ov023_021dc134_1880) = 0;
    *(int*)(panelBytes + Enum_ov023_021dc134_1884) = 0;

    *(short*)(panelBytes + Enum_ov023_021dc134_1904) = itemId;
    *(short*)(panelBytes + Enum_ov023_021dc134_1906) = itemId;
    *(short*)(panelBytes + Enum_ov023_021dc134_1908) = 0;

    *(unsigned char*)(panelBytes + Enum_ov023_021dc134_1910) = 0;
    *(unsigned char*)(panelBytes + Enum_ov023_021dc134_1911) = 0;
    *(unsigned char*)(panelBytes + Enum_ov023_021dc134_1912) = 0;
    *(signed char*)(panelBytes + Enum_ov023_021dc134_1913) = -1;
    *(signed char*)(panelBytes + Enum_ov023_021dc134_1914) = -1;
    *(signed char*)(panelBytes + Enum_ov023_021dc134_1946) = -1;

    ((Struct_ov023_021dc134*)(panelBytes + Enum_ov023_021dc134_1947))->unknown_0_0_ = 0;
    ((Struct_ov023_021dc134*)(panelBytes + Enum_ov023_021dc134_1947))->unknown_0_1_ = 0;

    *(signed char*)(panelBytes + Enum_ov023_021dc134_1917) = -1;
    *(unsigned char*)(panelBytes + Enum_ov023_021dc134_1918) = 1;
    *(int*)(panelBytes + Enum_ov023_021dc134_1920) = -1;

    ClearItemInfoPanelTexts_ov023_021dce88(panelBytes);

    *(int*)(panelBytes + Enum_ov023_021dc134_1888) = 0;
    *(int*)(panelBytes + Enum_ov023_021dc134_1892) = 0;
    *(unsigned char*)(panelBytes + Enum_ov023_021dc134_1945) = 1;
    *(int*)(panelBytes + Enum_ov023_021dc134_1896) = 0;
    *(int*)(panelBytes + Enum_ov023_021dc134_1900) = 0;

    data_ov023_021ff9e0.unknown1_18_ = 5;

    data_ov023_021ff9e0.unknown1_c_ = 9;
    data_ov023_021ff9e0.unknown_10_ = 0;


    *(signed char*)(panelBytes + Enum_ov023_021dc134_1915) = (signed char)isEmbedded;
    *(unsigned char*)(panelBytes + Enum_ov023_021dc134_1916) = 1;

    if (isEmbedded == 1) {
        *(unsigned char*)(panelBytes + Enum_ov023_021dc134_1916) = 0;
        *(unsigned short*)(panelBytes + Enum_ov023_021dc134_1908) |= 0x800;
    }

    *(short*)(panelBytes + 0xc2) = 0;
    memset(panelBytes + 0xbc, 0, 6);

    data_ov023_021ff9e0.pStringList_14_ = panelBytes + 0x54;
    data_ov023_021ff9e0.unknown_24_ = panelBytes + 0x6c;
    data_ov023_021ff9e0.unknown_0_ = panelBytes + 0x7c;
    data_ov023_021ff9e0.unknown1_8_ = panelBytes + 0x8c;
    data_ov023_021ff9e0.unknown_28_ = panelBytes + 0xa4;
    data_ov023_021ff9e0.pItemInfoPanel_20_ = panelBytes;

    *(unsigned short*)(panelBytes + Enum_ov023_021dc134_1908) |= 8;

    func_ov023_021db0d4(&data_ov023_021ffa0c, 0);
}
