#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "Filesystem/BackgroundLoader.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "Memory/SafeAllocator.h"
#include "GameState/GameState.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/PAC.h"
#include "Resource/StringList.h"

extern "C" int GetResources_0200fb8c(int* gameState);

extern "C" int SetItemInfoPanelBrightness_ov023_021ddbb8(void* panel, int brightness, int duration);
struct Struct_ov023_021dd59c;
extern "C" int IsItemInfoPanelBrightnessTransitionActive_ov023_021ddbf8(struct Struct_ov023_021dd59c* panel);
extern "C" void SuspendMapDisplay_020dc2bc(void);

struct BGControlSave_02074b64;
extern "C" void SaveSubBGControl_02074b64(struct BGControlSave_02074b64* save);
extern "C" void SaveMainBGControl_02074af4(void* save);

struct Struct_020534ac;
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;

extern "C" void SetupItemInfoPanelSubScreenBGs_ov023_021dcc58(void* panel);
extern "C" ARM void RemoveLoadTask_ov023_021db2e4(volatile int* loadTaskId);

extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern AllocatorUnion gMainHeap_02114e20;

#if defined(jpn)
struct Struct_ov023_021ff9e0_8 { unsigned int unknown_0_[5]; void* pCharacterData_4_; };
#else
struct Struct_ov023_021ff9e0_8 { unsigned int unknown_0_; void* pCharacterData_4_; };
#endif

extern struct Struct_ov023_021ff9e0_8 data_ov023_021ff9e0;

extern int data_ov023_021fdb40;
extern int data_ov023_021fdb52;
extern int gItemInfoSpritePath_ov023_021fdb60;
extern int gItemInfoSpriteFileName_ov023_021fdb72;
extern int gItemInfoStringPath_ov023_021fdb80;
extern int gItemInfoStringFileName_ov023_021fdb99;

#if defined(jpn)
extern char gItemInfoSpritePath_ov023_jpn_021fce2d[];
extern char gItemInfoStringPath_ov023_jpn_021fce42[];
#endif
// USA: LoadItemInfoPanel_ov023_021dd59c
extern "C" ARM void LoadItemInfoPanel_ov023_021dd59c(void* panel) {
#if defined(jpn)
 enum {Enum_ov023_021dd59c_1911=0x6f3, Enum_ov023_021dd59c_1908=0x6f0, Enum_ov023_021dd59c_1915=0x6f7, Enum_ov023_021dd59c_1916=0x6f8, Enum_ov023_021dd59c_380=0x178, Enum_ov023_021dd59c_364=0x168, Enum_ov023_021dd59c_384=0x17c, Enum_ov023_021dd59c_376=0x174, Enum_ov023_021dd59c_1844=0x6b0, Enum_ov023_021dd59c_300=0x128, Enum_ov023_021dd59c_1917=0x6f9, Enum_ov023_021dd59c_1840=0x6ac, Enum_ov023_021dd59c_1910=0x6f2, Enum_ov023_021dd59c_1848=0x6b4, Enum_ov023_021dd59c_1876=0x6d0, Enum_ov023_021dd59c_280=0x114};
#else
 enum {Enum_ov023_021dd59c_1911=0x777, Enum_ov023_021dd59c_1908=0x774, Enum_ov023_021dd59c_1915=0x77b, Enum_ov023_021dd59c_1916=0x77c, Enum_ov023_021dd59c_380=0x17c, Enum_ov023_021dd59c_364=0x16c, Enum_ov023_021dd59c_384=0x180, Enum_ov023_021dd59c_376=0x178, Enum_ov023_021dd59c_1844=0x734, Enum_ov023_021dd59c_300=0x12c, Enum_ov023_021dd59c_1917=0x77d, Enum_ov023_021dd59c_1840=0x730, Enum_ov023_021dd59c_1910=0x776, Enum_ov023_021dd59c_1848=0x738, Enum_ov023_021dd59c_1876=0x754, Enum_ov023_021dd59c_280=0x118};
#endif
    char* panelBytes = (char*)panel;
    int backgroundLoader = (int)BackgroundLoader::GetInstance();
    GetResources_0200fb8c((int*)GameState::GetInstance());

    if (*(unsigned char*)(panelBytes + Enum_ov023_021dd59c_1911) == 0) {
        if (data_ov023_021ff9e0.pCharacterData_4_ == 0) {
            data_ov023_021ff9e0.pCharacterData_4_ = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x1800);
        }
        if (!(*(unsigned short*)(panelBytes + Enum_ov023_021dd59c_1908) & 0x40)) {
            *(unsigned char*)(panelBytes + Enum_ov023_021dd59c_1911) = 2;
            return;
        }
        if (*(signed char*)(panelBytes + Enum_ov023_021dd59c_1915) != 1) {
            SetItemInfoPanelBrightness_ov023_021ddbb8(panelBytes, ~0xf, 8);
        }
        *(unsigned char*)(panelBytes + Enum_ov023_021dd59c_1911) = *(unsigned char*)(panelBytes + Enum_ov023_021dd59c_1911) + 1;
    }

    if (*(unsigned char*)(panelBytes + Enum_ov023_021dd59c_1911) == 1) {
        if (IsItemInfoPanelBrightnessTransitionActive_ov023_021ddbf8((struct Struct_ov023_021dd59c*)panelBytes) == 0) {
            if (*(signed char*)(panelBytes + Enum_ov023_021dd59c_1915) != 1) {
                SuspendMapDisplay_020dc2bc();
            }
            *(unsigned char*)(panelBytes + Enum_ov023_021dd59c_1911) = *(unsigned char*)(panelBytes + Enum_ov023_021dd59c_1911) + 1;
        }
    }

    if (*(unsigned char*)(panelBytes + Enum_ov023_021dd59c_1911) == 2) {
        if (*(unsigned short*)(panelBytes + Enum_ov023_021dd59c_1908) & 0x10) {
            *(unsigned char*)(panelBytes + Enum_ov023_021dd59c_1911) = 4;
            return;
        }
        FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
        RequestSingleFontLoad_02094b30(fontLoader, 0x1fa, 0);
        *(unsigned char*)(panelBytes + Enum_ov023_021dd59c_1911) = *(unsigned char*)(panelBytes + Enum_ov023_021dd59c_1911) + 1;
    } else if (*(unsigned char*)(panelBytes + Enum_ov023_021dd59c_1911) == 3) {
        if (UpdateFontLoad_02094b4c(GetFontLoader_02094a00()) != 0) {
            *(unsigned char*)(panelBytes + Enum_ov023_021dd59c_1911) = *(unsigned char*)(panelBytes + Enum_ov023_021dd59c_1911) + 1;
        }
    }

    if (*(unsigned char*)(panelBytes + Enum_ov023_021dd59c_1911) == 4) {
        if (*(signed char*)(panelBytes + Enum_ov023_021dd59c_1916) == 1) {
            SaveSubBGControl_02074b64((struct BGControlSave_02074b64*)(panelBytes + Enum_ov023_021dd59c_280));
        } else {
            SaveMainBGControl_02074af4(panelBytes + Enum_ov023_021dd59c_280);
        }
        *(char*)(panelBytes + Enum_ov023_021dd59c_380) = *(signed char*)(panelBytes + Enum_ov023_021dd59c_1916);
        *(void**)(panelBytes + Enum_ov023_021dd59c_364) = panelBytes + Enum_ov023_021dd59c_384;
        *(short*)(panelBytes + Enum_ov023_021dd59c_376) = 30;
#if defined(jpn)
        *(int*)(panelBytes + Enum_ov023_021dd59c_1844) = ((BackgroundLoader*)(backgroundLoader))->QueueLoadFile(gItemInfoSpritePath_ov023_jpn_021fce2d, (SafeAllocator*)0);
#else
        *(int*)(panelBytes + Enum_ov023_021dd59c_1844) = ((BackgroundLoader*)(backgroundLoader))->QueueLoadFileInGP2((const char*)((int)&gItemInfoSpritePath_ov023_021fdb60), (const char*)((int)&gItemInfoSpriteFileName_ov023_021fdb72), (SafeAllocator*)(0));
#endif

        *(unsigned char*)(panelBytes + Enum_ov023_021dd59c_1911) = *(unsigned char*)(panelBytes + Enum_ov023_021dd59c_1911) + 1;
    } else if (*(unsigned char*)(panelBytes + Enum_ov023_021dd59c_1911) == 5) {
        if (((BackgroundLoader*)(backgroundLoader))->GetTaskStatus((int)(*(int*)(panelBytes + Enum_ov023_021dd59c_1844))) != 0) {
            ((SafeAllocator*)(*(void**)(panelBytes + 0x44)))->Reset();
            void* spriteFileName;
            int spritePac, spritePacSize;
            int spriteFileSize;
            ((BackgroundLoader*)((struct Struct_020534ac*)backgroundLoader))->GetLoadedFileByID((int)(*(int*)(panelBytes + Enum_ov023_021dd59c_1844)), (void**)(&spritePac), (unsigned int*)(&spritePacSize));
#if defined(jpn)
            {
#else
            if (spritePac != 0 && spritePacSize != 0) {
#endif

                int spriteFileCount = GetNumFilesInPAC((const void*)((struct PacEntry_02020cb8_4*)spritePac));
                for (int i = 0; i < spriteFileCount; i++) {
                    void* spriteFile = GetFileInPACByIndex((void*)((struct PacEntry_02020aec*)spritePac), i, (const char**)(&spriteFileName), (unsigned int*)(&spriteFileSize));
                    ((OBJSpriteSet*)(panelBytes + Enum_ov023_021dd59c_300))->LoadFromNitroFile((void*)(spriteFile), spriteFileSize, (SafeAllocator*)(*(void**)(panelBytes + 0x44)));
                }
            }
            *(signed char*)(panelBytes + Enum_ov023_021dd59c_1917) = 1;
            ((BackgroundLoader*)(backgroundLoader))->RemoveTask((int)(*(int*)(panelBytes + Enum_ov023_021dd59c_1844)));
            *(int*)(panelBytes + Enum_ov023_021dd59c_1844) = -1;
            *(unsigned char*)(panelBytes + Enum_ov023_021dd59c_1911) = *(unsigned char*)(panelBytes + Enum_ov023_021dd59c_1911) + 1;
        }
    }

    if (*(unsigned char*)(panelBytes + Enum_ov023_021dd59c_1911) == 6) {
#if defined(jpn)
        *(int*)(panelBytes + Enum_ov023_021dd59c_1844) = ((BackgroundLoader*)(backgroundLoader))->QueueLoadFile(gItemInfoStringPath_ov023_jpn_021fce42, (SafeAllocator*)0);
#else
        *(int*)(panelBytes + Enum_ov023_021dd59c_1844) = ((BackgroundLoader*)(backgroundLoader))->QueueLoadFileInGP2((const char*)((int)&gItemInfoStringPath_ov023_021fdb80), (const char*)((int)&gItemInfoStringFileName_ov023_021fdb99), (SafeAllocator*)(0));
#endif

        *(unsigned char*)(panelBytes + Enum_ov023_021dd59c_1911) = *(unsigned char*)(panelBytes + Enum_ov023_021dd59c_1911) + 1;
    } else if (*(unsigned char*)(panelBytes + Enum_ov023_021dd59c_1911) == 7) {
        if (((BackgroundLoader*)(backgroundLoader))->GetTaskStatus((int)(*(int*)(panelBytes + Enum_ov023_021dd59c_1844))) != 0) {
            int stringFile, stringFileSize;
            ((BackgroundLoader*)((struct Struct_020534ac*)backgroundLoader))->GetLoadedFileByID((int)(*(int*)(panelBytes + Enum_ov023_021dd59c_1844)), (void**)(&stringFile), (unsigned int*)(&stringFileSize));
            ((SafeAllocator*)(panelBytes + 0x14))->Reset();
#if defined(jpn)
            {
#else
            if (stringFile != 0 && stringFileSize != 0) {
#endif

                ((StringList*)(panelBytes + 0x54))->LoadFromMemory((SafeAllocator*)(panelBytes + 0x14), (const void*)((void*)stringFile), (unsigned int)stringFileSize);
            }
            ((BackgroundLoader*)(backgroundLoader))->RemoveTask((int)(*(int*)(panelBytes + Enum_ov023_021dd59c_1844)));
            *(int*)(panelBytes + Enum_ov023_021dd59c_1844) = -1;
            *(unsigned char*)(panelBytes + Enum_ov023_021dd59c_1911) = *(unsigned char*)(panelBytes + Enum_ov023_021dd59c_1911) + 1;
        }
    }

    if (*(unsigned char*)(panelBytes + Enum_ov023_021dd59c_1911) == 8) {
        unsigned int displayControl;
        if (*(signed char*)(panelBytes + Enum_ov023_021dd59c_1916) == 1) {
            displayControl = *(volatile unsigned int*)0x4001000;
        } else {
            displayControl = *(volatile unsigned int*)0x4000000;
        }
        *(int*)(panelBytes + Enum_ov023_021dd59c_1840) = (displayControl & 0x1f00) >> 8;
        if (*(signed char*)(panelBytes + Enum_ov023_021dd59c_1915) != 1) {
            SetupItemInfoPanelSubScreenBGs_ov023_021dcc58(panelBytes);
        }
        *(unsigned char*)(panelBytes + Enum_ov023_021dd59c_1910) = 1;
        *(unsigned char*)(panelBytes + Enum_ov023_021dd59c_1911) = 0;
        RemoveLoadTask_ov023_021db2e4((volatile int*)(panelBytes + Enum_ov023_021dd59c_1844));
        for (int i = 0; i < 7; i++) {
            RemoveLoadTask_ov023_021db2e4((volatile int*)(panelBytes + Enum_ov023_021dd59c_1848 + i * 4));
        }
        *(int*)(panelBytes + Enum_ov023_021dd59c_1876) = 0;
        *(unsigned short*)(panelBytes + Enum_ov023_021dd59c_1908) |= 1;
    }
}
