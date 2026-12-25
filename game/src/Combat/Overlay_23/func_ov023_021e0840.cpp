#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "std_library_functions.h"
#include "Memory/SafeAllocator.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif


struct Struct_020534ac;
struct StringTable_0201099c_14;
extern "C" void func_020df83c(void* arg0);
extern "C" void RemoveLoadTask_ov023_021db2e4(volatile int* loadTaskId);
extern "C" int func_ov023_021ddc34(void* arg0, short arg1, short arg2, short arg3, short arg4);

extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);

extern "C" {
    void LoadGroupedTextTable_020df850(void* table, void* allocator, int fileData, int fileSize, int groupId);
    void* func_0205ec34(void);
    int ParseDecimal_02005a94(signed char* string);
    void InitTextWindow_0204c684(void* textWindow);
    void func_ov023_021db314(void* arg0, short* arg1, short* arg2);
    void DrawItemInfoPanelPlaces_ov023_021db634(void* layout, void* textWindow);
    int LoadTextWindowToItemInfoPanelBG_ov023_021ddc98(void* textWindow, int characterDataOffset, unsigned short paletteIndex, int isMainBG1);
}

extern int data_ov023_021ff9e0[];

struct Struct_ov023_021e0840 {
    unsigned char unknown_0_;
    unsigned char isShown_1_;
    unsigned char unknown_2_[2];
    char* pPlaceCode_4_;
};

struct Struct_ov023_021e0840_2 {
    unsigned char unknown_0_[2];
    short entryCount_2_;
    Struct_ov023_021e0840* pEntries_4_;
};

// USA: LoadItemInfoPanelPlaces_ov023_021e0840
extern "C" ARM int LoadItemInfoPanelPlaces_ov023_021e0840(void* panel) {
#if defined(jpn)
 enum {Enum_ov023_021e0840_1860=0x6c0, Enum_ov023_021e0840_1908=0x6f0, Enum_ov023_021e0840_1884=0x6d8, Enum_ov023_021e0840_1864=0x6c4};
#else
 enum {Enum_ov023_021e0840_1860=0x744, Enum_ov023_021e0840_1908=0x774, Enum_ov023_021e0840_1884=0x75c, Enum_ov023_021e0840_1864=0x748};
#endif
    char* panelBytes = (char*)panel;
    char textWindow[0xe0];
    short placeNameIds[12];
    int placeFile, placeFileSize;
    short placeNameCount;

    if (*(int*)(panelBytes + Enum_ov023_021e0840_1860) == -1) {
        return 0xd;
    }

    int backgroundLoader = (int)BackgroundLoader::GetInstance();
    if (!((BackgroundLoader*)(backgroundLoader))->GetTaskStatus((int)(*(int*)(panelBytes + Enum_ov023_021e0840_1860)))) {
        goto ret9;
    }

    ((BackgroundLoader*)((struct Struct_020534ac*)backgroundLoader))->GetLoadedFileByID((int)(*(int*)(panelBytes + Enum_ov023_021e0840_1860)), (void**)(&placeFile), (unsigned int*)(&placeFileSize));
#if defined(jpn)

#else
    if (placeFile == 0 || placeFileSize == 0) {
        goto ret9;
    }
#endif

    ((StringList*)((struct StringTable_0201099c_14*)(panelBytes + 0x8c)))->Destroy();
    func_020df83c(panelBytes + 0x7c);
    ((StringList*)((struct StringTable_0201099c_14*)(panelBytes + 0xa4)))->Destroy();
    ((class SafeAllocator*)(panelBytes + 0x28))->Reset();

    int itemId = *(short*)((char*)*(void**)(panelBytes + 0x4c) + 0x18);
    LoadGroupedTextTable_020df850(panelBytes + 0x6c, panelBytes + 0x28, placeFile, placeFileSize, itemId);

    struct Struct_ov023_021e0840_2* placeGroup = *(struct Struct_ov023_021e0840_2**)(panelBytes + 0x74);
    if (placeGroup) {
        int i;
        short entryCount;
        void* flagManager;
        struct Struct_ov023_021e0840* placeEntry = placeGroup->pEntries_4_;
        flagManager = func_0205ec34();
        entryCount = placeGroup->entryCount_2_;
        for (i = 0; i < entryCount; i++, placeEntry++) {
            char* placeCode = placeEntry->pPlaceCode_4_;
            if (!placeCode) continue;
            if ((signed char)placeCode[0] != 'f') continue;
            if (strlen(placeCode) < 5) continue;
            int placeNameId = ParseDecimal_02005a94((signed char*)(placeCode + 5));
            int flagIndex = placeNameId + 0x12 + 0xc00;
            if (!func_0206dfb0((int)flagManager, (unsigned char*)flagManager + 0x8c, flagIndex)) {
                placeEntry->isShown_1_ = 0;
            }
        }
    }

    ((BackgroundLoader*)(backgroundLoader))->RemoveTask((int)(*(int*)(panelBytes + Enum_ov023_021e0840_1860)));
    *(int*)(panelBytes + Enum_ov023_021e0840_1860) = -1;

    placeNameCount = 0;
    if (*(void**)(panelBytes + 0x74)) {
        func_ov023_021db314(panelBytes + 0x6c, placeNameIds, &placeNameCount);
    }
    if (placeNameCount != 0) {
        goto retB;
    }

    InitTextWindow_0204c684(textWindow);
    if (func_ov023_021ddc34(textWindow, 0, 0, 0x1c, 6)) {
        if (!(*(unsigned short*)(panelBytes + Enum_ov023_021e0840_1908) & 0x400)) {
            DrawItemInfoPanelPlaces_ov023_021db634(panelBytes + 0xcc, textWindow);
        }
        int characterDataSize = LoadTextWindowToItemInfoPanelBG_ov023_021ddc98(textWindow, *(int*)(panelBytes + Enum_ov023_021e0840_1884), (unsigned short)data_ov023_021ff9e0[3], 0);
        *(int*)(panelBytes + Enum_ov023_021e0840_1884) = *(int*)(panelBytes + Enum_ov023_021e0840_1884) + characterDataSize;
    }

    RemoveLoadTask_ov023_021db2e4((volatile int*)(panelBytes + Enum_ov023_021e0840_1864));
    return 0xd;

retB:
    return 0xb;

ret9:
    return 9;
}
