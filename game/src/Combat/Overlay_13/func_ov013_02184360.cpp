#if defined(jpn)
#define R(j,u) (j)
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Graphics/BGLayer.h"
#include "Resource/StringList.h"

struct BGControlSave_02074b64;
extern "C" ARM void SaveSubBGControl_02074b64(struct BGControlSave_02074b64* save);
struct BGControlSave_02074af4;
extern "C" ARM void SaveMainBGControl_02074af4(struct BGControlSave_02074af4* save);
struct TextWindowManager_0205cfd4;
extern "C" ARM void InitTextWindowManager_0205cfd4(struct TextWindowManager_0205cfd4* windowManager);
extern "C" ARM void InitChoiceList_0205c790(char* choiceList);
struct BGLayer_02020cb8;
extern "C" void InitTextWindow_0204c684(void* textWindow);
struct StringTable_0201099c_14;

struct Struct_ov013_02184360 { unsigned int unknown_0_[20]; };
struct Struct_ov013_02184360_2 { unsigned int unknown_0_[16]; };

// USA: InitSkillPointAllocationWindows_ov013_02184360
extern "C" ARM void InitSkillPointAllocationWindows_ov013_02184360(void* allocationWindows, void* battleUI) {
    unsigned char* allocationWindowsBytes = (unsigned char*)allocationWindows;
    allocationWindowsBytes[R(0x2e, 0x30)] = 0;
    allocationWindowsBytes[R(0x2f, 0x31)] = 0;
    allocationWindowsBytes[R(0x5cc, 0x640)] = (battleUI != 0);

    void* bgControlSave = allocationWindowsBytes + R(0x1e, 0x20);
    if (*(volatile unsigned char*)(allocationWindowsBytes + R(0x5cc, 0x640)) != 0) {
        SaveSubBGControl_02074b64((BGControlSave_02074b64*)bgControlSave);
        unsigned int subDisplayControl = *(volatile unsigned int*)0x4001000;
        *(int*)(allocationWindowsBytes + R(0x30, 0x34)) = (subDisplayControl & 0x1f00u) >> 8;
    } else {
        SaveMainBGControl_02074af4((BGControlSave_02074af4*)bgControlSave);
        volatile unsigned int* mainDisplayControl = (volatile unsigned int*)0x4000000;
        unsigned int displayControl = *mainDisplayControl;
        *(int*)(allocationWindowsBytes + R(0x30, 0x34)) = (displayControl & 0x1f00u) >> 8;
        displayControl = *mainDisplayControl;
        *mainDisplayControl = (displayControl & ~0x1f00u) | 0x100u;
    }

    InitTextWindowManager_0205cfd4((TextWindowManager_0205cfd4*)(allocationWindowsBytes + R(0x34, 0x38)));
    InitChoiceList_0205c790((char*)(allocationWindowsBytes + R(0x3d0, 0x3d4)));

    if (allocationWindowsBytes[R(0x5cc, 0x640)] != 0) {
        unsigned char* battleWindowManager = (unsigned char*)battleUI + 0x188;
        *(Struct_ov013_02184360*)(allocationWindowsBytes + R(0x38, 0x3c)) = *(Struct_ov013_02184360*)(battleWindowManager + 0x4);
        *(Struct_ov013_02184360_2*)(allocationWindowsBytes + R(0x88, 0x8c)) = *(Struct_ov013_02184360_2*)(battleWindowManager + 0x54);

        allocationWindowsBytes[R(0xc8, 0xcc)] = battleWindowManager[0x94];
        allocationWindowsBytes[R(0xc9, 0xcd)] = battleWindowManager[0x95];
        allocationWindowsBytes[R(0xca, 0xce)] = battleWindowManager[0x96];
        allocationWindowsBytes[R(0xcb, 0xcf)] = battleWindowManager[0x97];
        *(unsigned int*)(allocationWindowsBytes + R(0xcc, 0xd0)) = *(unsigned int*)(battleWindowManager + 0x98);
        *(unsigned int*)(allocationWindowsBytes + R(0xd0, 0xd4)) = *(unsigned int*)(battleWindowManager + 0x9c);
        *(short*)(allocationWindowsBytes + R(0xd4, 0xd8)) = *(short*)(battleWindowManager + 0xa0);
        *(short*)(allocationWindowsBytes + R(0xd6, 0xda)) = *(short*)(battleWindowManager + 0xa2);
        *(short*)(allocationWindowsBytes + R(0xd8, 0xdc)) = *(short*)(battleWindowManager + 0xa4);
        *(short*)(allocationWindowsBytes + R(0xda, 0xde)) = *(short*)(battleWindowManager + 0xa6);
        *(short*)(allocationWindowsBytes + R(0xdc, 0xe0)) = *(short*)(battleWindowManager + 0xa8);
        *(short*)(allocationWindowsBytes + R(0xde, 0xe2)) = *(short*)(battleWindowManager + 0xaa);
        *(short*)(allocationWindowsBytes + R(0xe0, 0xe4)) = *(short*)(battleWindowManager + 0xac);
        *(short*)(allocationWindowsBytes + R(0xe2, 0xe6)) = *(short*)(battleWindowManager + 0xae);
        allocationWindowsBytes[R(0xe4, 0xe8)] = battleWindowManager[0xb0];
        allocationWindowsBytes[R(0xe5, 0xe9)] = battleWindowManager[0xb1];
        allocationWindowsBytes[R(0xe6, 0xea)] = battleWindowManager[0xb2];
        allocationWindowsBytes[R(0xe7, 0xeb)] = battleWindowManager[0xb3];
        allocationWindowsBytes[R(0xe8, 0xec)] = battleWindowManager[0xb4];
        allocationWindowsBytes[R(0xe9, 0xed)] = battleWindowManager[0xb5];
        allocationWindowsBytes[R(0xea, 0xee)] = battleWindowManager[0xb6];
        allocationWindowsBytes[R(0xeb, 0xef)] = battleWindowManager[0xb7];
        allocationWindowsBytes[R(0xec, 0xf0)] = battleWindowManager[0xb8];
        allocationWindowsBytes[R(0xed, 0xf1)] = battleWindowManager[0xb9];
        allocationWindowsBytes[R(0xee, 0xf2)] = battleWindowManager[0xba];
        allocationWindowsBytes[R(0xef, 0xf3)] = battleWindowManager[0xbb];
    }

    for (int i = 0; i < 2; i++) {
        ((BGLayer*)((BGLayer_02020cb8*)(allocationWindowsBytes + R(0xf0, 0xf4) + i * 0x20)))->Reset();
    }
    for (int i = 0; i < 3; i++) {
        InitTextWindow_0204c684((void*)(allocationWindowsBytes + R(0x130, 0x134) + i * 0xe0));
    }

    ((SafeAllocator*)(allocationWindowsBytes + R(0x598, 0x60c)))->ResetAllocatorPointer();
    ((StringList*)((StringTable_0201099c_14*)(allocationWindowsBytes + R(0x5ac, 0x620))))->Reset();
    ((SafeAllocator*)allocationWindowsBytes)->ResetAllocatorPointer();

    for (int i = 0; i < 3; i++) {
        unsigned char* paletteBase = allocationWindowsBytes + i;
        paletteBase[R(0x5c4, 0x638)] = 0;
    }

    *(int*)(allocationWindowsBytes + 0x14) = 0;
    *(int*)(allocationWindowsBytes + 0x18) = 0;
    *(short*)(allocationWindowsBytes + 0x1c) = 0xff;
#if !defined(jpn)
    *(short*)(allocationWindowsBytes + 0x1e) = 0;
#endif
    allocationWindowsBytes[R(0x5c8, 0x63c)] = 0;
    allocationWindowsBytes[R(0x5c9, 0x63d)] = 0;
    allocationWindowsBytes[R(0x5ca, 0x63e)] = 0;
    allocationWindowsBytes[R(0x5cb, 0x63f)] = 0;
#if !defined(jpn)
    *(int*)(allocationWindowsBytes + 0x644) = 0;
#endif
    *(int*)(allocationWindowsBytes + R(0x5d0, 0x648)) = 0;
    *(int*)(allocationWindowsBytes + R(0x5d4, 0x64c)) = 0;
    *(int*)(allocationWindowsBytes + R(0x5e4, 0x65c)) = 0;
    *(int*)(allocationWindowsBytes + R(0x5e8, 0x660)) = 0;
    allocationWindowsBytes[R(0x5ec, 0x664)] = 0;
    allocationWindowsBytes[R(0x5ed, 0x665)] = 0;
    *(int*)(allocationWindowsBytes + R(0x5f0, 0x668)) = 0;
    *(int*)(allocationWindowsBytes + R(0x5f4, 0x66c)) = 0;
    *(int*)(allocationWindowsBytes + R(0x5f8, 0x670)) = 0;
    *(int*)(allocationWindowsBytes + R(0x638, 0x6b0)) = 0;
    allocationWindowsBytes[R(0x63c, 0x6b4)] = 0;
    *(int*)(allocationWindowsBytes + R(0x5e0, 0x658)) = 0;
    *(int*)(allocationWindowsBytes + R(0x62c, 0x6a4)) = 0;
    allocationWindowsBytes[R(0x630, 0x6a8)] = 0;
    allocationWindowsBytes[R(0x644, 0x6bc)] = 0;
    *(int*)(allocationWindowsBytes + R(0x640, 0x6b8)) = 0;

    unsigned char* statsBase = allocationWindowsBytes + 0x600;
    *(short*)(statsBase + R(0x46, 0xbe)) = 0;
    *(short*)(statsBase + R(0x48, 0xc0)) = 0;
    *(short*)(statsBase + R(0x4a, 0xc2)) = 0;
    *(short*)(statsBase + R(0x4c, 0xc4)) = 0;
    *(short*)(statsBase + R(0x4e, 0xc6)) = 0;
    *(short*)(statsBase + R(0x50, 0xc8)) = 0;
    *(short*)(statsBase + R(0x52, 0xca)) = 0;

    for (int i = 0; i < 5; i++) {
        *(int*)(allocationWindowsBytes + R(0x5fc, 0x674) + i * 4) = 0;
    }
    for (int i = 0; i < 5; i++) {
        *(int*)(allocationWindowsBytes + R(0x610, 0x688) + i * 4) = 0;
    }
    for (int i = 0; i < 5; i++) {
        unsigned char* lockedRowBase = allocationWindowsBytes + i;
        lockedRowBase[R(0x624, 0x69c)] = 1;
    }

    *(int*)(allocationWindowsBytes + R(0x5dc, 0x654)) = (allocationWindowsBytes[R(0x5cc, 0x640)] != 0) ? *(int*)((unsigned char*)battleUI + 0x178) : 0;

    for (int i = 0; i < 5; i++) {
        unsigned char* skillBase = allocationWindowsBytes + i;
        skillBase[R(0x631, 0x6a9)] = 0;
    }
}
