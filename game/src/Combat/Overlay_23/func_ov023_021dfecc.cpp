#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "std_library_functions.h"
#include "Memory/SafeAllocator.h"
#include "Filesystem/FileIO.h"
#include "Combat/MapDisplay.h"
#include "Graphics/BGLayer.h"
#include "Resource/PAC.h"

struct Struct_ov023_021dcb70;
extern "C" unsigned char func_ov023_021dcb70(struct Struct_ov023_021dcb70* arg0);

struct Struct_020534ac;



struct BGLayer_02020cb8_5;

struct PacEntry_02020cb8_4;

struct PacEntry_02020aec;


struct BGLayer_02020cb8_6;

extern "C" int LoadLayout_ov023_021e20f0(void*, void*, void*, void*);

extern "C" void ResetLayout_ov023_021e20c0(void* layout);

extern "C" void DrawItemInfoPanelItemName_ov023_021dde00(void* panel);
extern "C" void func_ov023_021dbd10(void* arg0, void* arg1);

extern "C" unsigned int GetSubBG0ScreenBase(void);
extern "C" unsigned int GetMainBG2ScreenBase(void);

extern const char* data_ov023_021fda78[];

// USA: LoadItemInfoPanelBackground_ov023_021dfecc
extern "C" ARM int LoadItemInfoPanelBackground_ov023_021dfecc(void* panel) {
#if defined(jpn)
 enum {Enum_ov023_021dfecc_1844=0x6b0, Enum_ov023_021dfecc_1792=0x600, Enum_ov023_021dfecc_124=0xf8, Enum_ov023_021dfecc_1912=0x6f4, Enum_ov023_021dfecc_1884=0x6d8, Enum_ov023_021dfecc_123=0xf7, Enum_ov023_021dfecc_1888=0x6dc, Enum_ov023_021dfecc_1896=0x6e4, Enum_ov023_021dfecc_1913=0x6f5, Enum_ov023_021dfecc_116=0xf0, Enum_ov023_021dfecc_1848=0x6b4};
#else
 enum {Enum_ov023_021dfecc_1844=0x734, Enum_ov023_021dfecc_1792=0x700, Enum_ov023_021dfecc_124=0x7c, Enum_ov023_021dfecc_1912=0x778, Enum_ov023_021dfecc_1884=0x75c, Enum_ov023_021dfecc_123=0x7b, Enum_ov023_021dfecc_1888=0x760, Enum_ov023_021dfecc_1896=0x768, Enum_ov023_021dfecc_1913=0x779, Enum_ov023_021dfecc_116=0x74, Enum_ov023_021dfecc_1848=0x738};
#endif
    unsigned char* panelBytes = (unsigned char*)panel;
    struct BGLayer_02020cb8 bgLayer;
    int panelArchive;
    void* panelFile;
    int panelArchiveSize;
    int panelFileSize;
    void* panelFileName;
    int nextStep;

    int backgroundLoader = (int)BackgroundLoader::GetInstance();
    int loadTaskId = *(int*)(panelBytes + Enum_ov023_021dfecc_1844);
    if (((BackgroundLoader*)(backgroundLoader))->GetTaskStatus((int)(loadTaskId)) != 0) {
        unsigned char panelKind = func_ov023_021dcb70((struct Struct_ov023_021dcb70*)*(void**)(panelBytes + 0x50));
        ((BackgroundLoader*)((struct Struct_020534ac*)backgroundLoader))->GetLoadedFileByID((int)(*(int*)(panelBytes + Enum_ov023_021dfecc_1844)), (void**)(&panelArchive), (unsigned int*)(&panelArchiveSize));

#if defined(jpn)
        if (panelArchive != 0) {
#else
        if (panelArchive != 0 && panelArchiveSize != 0) {
#endif

            ((BGLayer*)(&bgLayer))->Reset();

            signed char isSubScreen = *(signed char*)(panelBytes + Enum_ov023_021dfecc_1792 + Enum_ov023_021dfecc_124);
            if (isSubScreen == 1) {
                bgLayer.isSubScreen_1c_0_ = isSubScreen;
                bgLayer.bgIndex_1c_4_ = 1;
            } else {
                bgLayer.isSubScreen_1c_0_ = isSubScreen;
                bgLayer.bgIndex_1c_4_ = 3;
            }

            ((BGLayer*)(&bgLayer))->SetPriority(3);
            ((BGLayer*)((unsigned char*)&bgLayer))->ConfigureTextMode(0);
            ((BGLayer*)((struct BGLayer_02020cb8_5*)&bgLayer))->SetOffset(0, 0);

            if (*(signed char*)(panelBytes + Enum_ov023_021dfecc_1792 + Enum_ov023_021dfecc_124) == 1) {
                volatile unsigned int* displayControl = (volatile unsigned int*)0x4001000;
                unsigned int layerMask = 0x12;
                if (panelKind != 0) layerMask |= 1;
                *displayControl = (*displayControl & ~0x1f00) | (layerMask << 8);
            }

            if (panelKind == 0 && *(unsigned char*)(panelBytes + Enum_ov023_021dfecc_1912) != 0) {
                int fileCount = GetNumFilesInPAC((const void*)((struct PacEntry_02020cb8_4*)panelArchive));
                for (unsigned char i = 0; i < fileCount; i++) {
                    panelFile = GetFileInPACByIndex((void*)((struct PacEntry_02020aec*)panelArchive), i, (const char**)(&panelFileName), (unsigned int*)(&panelFileSize));
                    if (panelFile) {
                        ((BGLayer*)(&bgLayer))->ProcessGraphicsFileMetadata((const void*)((char*)panelFile));
                        ((BGLayer*)((struct BGLayer_02020cb8_6*)&bgLayer))->StageGraphicsFileBuffer((const void*)((char*)panelFile));
                        LoadLayout_ov023_021e20f0(panelBytes + 0xcc, panelBytes, panelFile, (void*)panelFileSize);
                    }
                }
            } else {
                ResetLayout_ov023_021e20c0(panelBytes + 0xcc);
                ((SafeAllocator*)panelBytes)->Reset();
                for (unsigned char i = 0; i < 4; i++) {
                    if (FindFilesInNarcBySubstring((const void*)panelArchive, data_ov023_021fda78[i],
                            (const void**)&panelFile, (unsigned int*)&panelFileSize, 1) != 0) {
                        if (i != 3) {
                            ((BGLayer*)(&bgLayer))->ProcessGraphicsFileMetadata((const void*)((char*)panelFile));
                            ((BGLayer*)((struct BGLayer_02020cb8_6*)&bgLayer))->StageGraphicsFileBuffer((const void*)((char*)panelFile));
                        } else {
                            LoadLayout_ov023_021e20f0(panelBytes + 0xcc, panelBytes, panelFile, (void*)panelFileSize);
                        }
                    }
                }
            }

            *(int*)(panelBytes + Enum_ov023_021dfecc_1884) = 0x3800;
            if (*(signed char*)(panelBytes + Enum_ov023_021dfecc_1792 + Enum_ov023_021dfecc_123) == 1) {
                *(int*)(panelBytes + Enum_ov023_021dfecc_1884) = 0x2800;
            }
            *(int*)(panelBytes + Enum_ov023_021dfecc_1888) = 0;
            *(int*)(panelBytes + Enum_ov023_021dfecc_1896) = 0;

            if (*(signed char*)(panelBytes + Enum_ov023_021dfecc_1792 + Enum_ov023_021dfecc_124) == 1) {
                memset((void*)GetSubBG0ScreenBase(), 0, 0x800);
                if (*(void**)(panelBytes + 0x50) != 0) {
                    DrawItemInfoPanelItemName_ov023_021dde00(panelBytes);
                    volatile unsigned int* subDisplayControl = (volatile unsigned int*)0x4001000;
                    *subDisplayControl = (*subDisplayControl & ~0x1f00) | 0x1300;
                }
            } else {
                memset((void*)GetMainBG2ScreenBase(), 0, 0x800);
                if (*(void**)(panelBytes + 0x50) != 0) {
                    DrawItemInfoPanelItemName_ov023_021dde00(panelBytes);
                }
            }
            func_ov023_021dbd10(panelBytes + 0xcc, *(void**)(panelBytes + 0x50));
        }

        *(unsigned char*)(panelBytes + Enum_ov023_021dfecc_1913) = panelKind;
        ((BackgroundLoader*)(backgroundLoader))->RemoveTask((int)(*(int*)(panelBytes + Enum_ov023_021dfecc_1844)));
        *(int*)(panelBytes + Enum_ov023_021dfecc_1844) = -1;
        *(void**)(panelBytes + 0x4c) = *(void**)(panelBytes + 0x50);
        *(void**)(panelBytes + 0x50) = 0;

        unsigned short flags = *(unsigned short*)(panelBytes + Enum_ov023_021dfecc_1792 + Enum_ov023_021dfecc_116);
        if (flags & 0x40) {
            if (!(flags & 4)) {
                flags |= 0x20;
                *(unsigned short*)(panelBytes + Enum_ov023_021dfecc_1792 + Enum_ov023_021dfecc_116) = flags;
            }
        }

        for (int i = 0; i < 7; i++) {
            *(int*)(panelBytes + Enum_ov023_021dfecc_1848 + i * 4) = -1;
        }

        flags = *(unsigned short*)(panelBytes + Enum_ov023_021dfecc_1792 + Enum_ov023_021dfecc_116);
        flags |= 0x4;
        flags |= 0x2000;
        *(unsigned short*)(panelBytes + Enum_ov023_021dfecc_1792 + Enum_ov023_021dfecc_116) = flags;

        nextStep = (*(void**)(panelBytes + 0x4c) == 0) ? -1 : 2;
    } else {
        nextStep = 1;
    }
    return nextStep;
}
