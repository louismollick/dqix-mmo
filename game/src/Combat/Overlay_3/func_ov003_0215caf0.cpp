#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include <globaldefs.h>
#include "Graphics/BGLayer.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/PAC.h"
#include "Resource/StringList.h"

struct BGLayer_0204b12c;
struct BGLayer_02020cb8_5;
struct BGLayer_02020cb8_2;
struct BGLayer_02020cb8;
struct TextWindow_0204c7a8;
struct TextWindowManager_0205cf78;
struct TextWindow_0205cf78_2;
struct Sprite_02043368_2;
struct SpriteAnimationList_02043368;
struct PacEntry_02020aec;
struct PacEntry_02020cb8_4;
struct Struct_0201099c_3;
struct Struct_0206f7f4;

extern "C" Struct_0206f7f4 *GetFacilityTags_0206f504();
extern "C" short func_0206f7f4(Struct_0206f7f4 *, int);
extern "C" char *strcpy(char *arg0, const char *arg1);
extern "C" int sprintf(char *arg0, const char *arg1, ...);
extern "C" void *__clear(void *arg0, int arg1);
extern "C" int ParseDecimal_02005a94();
extern "C" void CollectInnGuests_ov003_0215e1ec(char *inn);
extern "C" void SetInnPricePerGuest_ov003_0215ca90(void *inn, int pricePerGuest);
extern "C" void ColorEffect_ConfigureAlphaBlend(int reg, int a, int b, int c, int d);
extern "C" void SetTextWindowBuffers_0204c7a8(struct TextWindow_0204c7a8 *window, SafeAllocator *allocator,
                                                                           int characterData, unsigned int screenDataSize);
extern "C" void SetTextWindowArray_0205cf78(struct TextWindowManager_0205cf78 *windowManager,
                                                                                     struct TextWindow_0205cf78_2 *textWindows,
                                                                                     unsigned char textWindowCapacity);

struct Struct_ov003_0215caf0 {
    unsigned char layerValues_0_[2];
};

struct Struct_ov003_0217e0a8 {
    struct Struct_ov003_0215caf0 priorities_0_;
    struct Struct_ov003_0215caf0 bgIndices_2_;
};

struct Struct_ov003_0215caf0_2 {
    unsigned char unknown_0_[0x1c];
    unsigned char isSubScreen_1c_0_ : 4;
    unsigned char bgIndex_1c_4_ : 4;
};

extern char data_ov003_0217febc[];
extern char data_ov003_0217fed6[];
extern char data_ov003_0217fee7[];
extern char data_ov003_0217ff02[];
extern char data_ov003_0217ff14[];
extern char data_ov003_0217ff27[];
extern struct Struct_ov003_0217e0a8 gInnBGLayerSettings_ov003_0217f3a8;

#if defined(jpn)
extern char data_ov003_0217e6d4[];
extern char data_ov003_0217e6ee[];
extern char data_ov003_0217e70b[];
extern char data_ov003_0217e729[];
extern char data_ov003_0217e73c[];
extern struct Struct_ov003_0217e0a8 gInnBGLayerSettings_ov003_0217f3a8;
enum { Enum_ov003_0215caf0_0 = 0x18, Enum_ov003_0215caf0_0_2 = 1, Enum_ov003_0215caf0_6144 = 0x1000, Enum_ov003_0215caf0_512 = 0x100 };
#else
enum { Enum_ov003_0215caf0_0 = 0, Enum_ov003_0215caf0_0_2 = 0, Enum_ov003_0215caf0_6144 = 0x1800, Enum_ov003_0215caf0_512 = 0x200 };
#endif

#define S16(off) (*(short *) (inn + (off) + Enum_ov003_0215caf0_0))
#define S32(off) (*(int *) (inn + (off) + Enum_ov003_0215caf0_0))
#define U8(off) (*(unsigned char *) (inn + (off) + Enum_ov003_0215caf0_0))
#define REG16(a) (*(volatile unsigned short *) (a))
#define REG32(a) (*(volatile unsigned int *) (a))

// USA: UpdateInnLoad_ov003_0215caf0
extern "C" ARM void UpdateInnLoad_ov003_0215caf0(char *inn) {
    BackgroundLoader *backgroundLoader = BackgroundLoader::GetInstance();
    unsigned char step      = U8(0x3b8);

    if (step == 0) {
#if defined(jpn)
        S32(0x3b4) = (int) ((SafeAllocator *) (inn + 0x3c))->Allocate(0x10);
        int innIndex    = (short) (func_0206f7f4(GetFacilityTags_0206f504(), 0) - 1);
        if (innIndex < 0) {
            innIndex = 0;
        }
        if (innIndex == 0xe) {
            U8(0x3f3) = 1;
        }
        char filename[0x40];
        if (U8(0x3f0) != 0) {
            strcpy(filename, data_ov003_0217e6d4);
        } else {
            sprintf(filename, data_ov003_0217e6ee, innIndex);
        }
        ((int *) S32(0x3b4))[0] = backgroundLoader->QueueLoadFile(filename, 0);
        ((int *) S32(0x3b4))[1] = backgroundLoader->QueueLoadFile(data_ov003_0217e70b, 0);
        ((int *) S32(0x3b4))[2] = backgroundLoader->QueueLoadFile(data_ov003_0217e729, 0);
        ((int *) S32(0x3b4))[3] = backgroundLoader->QueueLoadFile(data_ov003_0217e73c, 0);
#else
        S32(0x3b4) = (int) ((SafeAllocator *) (inn + 0x3c))->Allocate(0xc);
        int innIndex    = (short) (func_0206f7f4(GetFacilityTags_0206f504(), 0) - 1);
        if (innIndex < 0) {
            innIndex = 0;
        }
        if (innIndex == 0xe) {
            U8(0x3f3) = 1;
        }
        char gp2[0x40];
        char innerFile[0x18];
        __clear(gp2, 0x40);
        __clear(innerFile, 0x18);
        if (U8(0x3f0) != 0) {
            strcpy(gp2, data_ov003_0217febc);
            strcpy(innerFile, data_ov003_0217fed6);
        } else {
            sprintf(gp2, data_ov003_0217fee7, innIndex);
            sprintf(innerFile, data_ov003_0217ff02, innIndex);
        }
        ((int *) S32(0x3b4))[0] = backgroundLoader->QueueLoadFileInGP2(gp2, innerFile, 0);
        ((int *) S32(0x3b4))[1] = backgroundLoader->QueueLoadFile(data_ov003_0217ff14, 0);
        ((int *) S32(0x3b4))[2] = backgroundLoader->QueueLoadFile(data_ov003_0217ff27, 0);
#endif
        U8(0x3b8)               = U8(0x3b8) + 1;
    }

    if (step == 1) {
        if (backgroundLoader->GetTaskStatus(((int *) S32(0x3b4))[0]) > 0) {
            void *fileData;
            unsigned int fileSize;
            backgroundLoader->GetLoadedFileByID(((int *) S32(0x3b4))[0], &fileData, &fileSize);
            ((SafeAllocator *) inn)->Reset();
            ((StringList*)(inn + 0x64))->LoadFromMemory((SafeAllocator*)(inn), (const void*)(fileData), fileSize);
            if (((int)((StringList*)((struct Struct_0201099c_3 *) (inn + 0x64)))->GetString(0x32)) != 0) {
                U8(0x3ee) = ParseDecimal_02005a94();
            }
            if (U8(0x3ee) == 3) {
                U8(0x3ee) = 0;
                U8(0x3ef) = 0;
            }
            if (U8(0x3f0) != 0) {
                U8(0x3ee) = 2;
                U8(0x3ef) = 1;
            }
            backgroundLoader->RemoveTask(((int *) S32(0x3b4))[0]);
            ((int *) S32(0x3b4))[0] = -1;
        }

#if defined(jpn)
        if (backgroundLoader->GetTaskStatus(((int *) S32(0x3b4))[1]) > 0) {
            void *fileData;
            unsigned int fileSize;
            backgroundLoader->GetLoadedFileByID(((int *) S32(0x3b4))[1], &fileData, &fileSize);
            ((SafeAllocator *) (inn + 0x14))->Reset();
            ((StringList*)(inn + 0x7c))->LoadFromMemory((SafeAllocator*)(inn + 0x14), (const void*)(fileData), fileSize);
            backgroundLoader->RemoveTask(((int *) S32(0x3b4))[1]);
            ((int *) S32(0x3b4))[1] = -1;
        }

#endif
        if (backgroundLoader->GetTaskStatus(((int *) S32(0x3b4))[1 + Enum_ov003_0215caf0_0_2]) > 0) {
            ((SafeAllocator *) (inn + 0x28))->Reset();
            struct Struct_ov003_0215caf0 bgIndices  = gInnBGLayerSettings_ov003_0217f3a8.bgIndices_2_;
            struct Struct_ov003_0215caf0 priorities = gInnBGLayerSettings_ov003_0217f3a8.priorities_0_;
            struct Struct_ov003_0215caf0_2 *bgLayer;
            for (int i = 0; i < 2; i++) {
                bgLayer = (struct Struct_ov003_0215caf0_2 *) (inn + 0x154 + Enum_ov003_0215caf0_0 + i * 0x20);
                ((BGLayer*)((struct BGLayer_02020cb8 *) bgLayer))->Reset();
                ((BGLayer*)((unsigned char *) bgLayer))->ConfigureTextMode(0);
                bgLayer->isSubScreen_1c_0_ = 0;
                bgLayer->bgIndex_1c_4_ = bgIndices.layerValues_0_[i];
                ((BGLayer*)(bgLayer))->SetPriority(priorities.layerValues_0_[i]);
                ((BGLayer*)((struct BGLayer_0204b12c *) bgLayer))->AllocateIndexBuffer((SafeAllocator*)((SafeAllocator *) (inn + 0x28)));
                ((BGLayer*)((struct BGLayer_02020cb8_5 *) bgLayer))->SetOffset(0, 0);
            }
            REG16(0x0400000a) = (REG16(0x0400000a) & 0x43) | 0xd08;
            REG16(0x0400000c) = (REG16(0x0400000c) & 0x43) | 0xe08;
            ColorEffect_ConfigureAlphaBlend(0x04000050, 2, 1, 10, 6);

            void *innerName;
            void *fileData;
            unsigned int fileSize;
            int innerLength;
            backgroundLoader->GetLoadedFileByID(((int *) S32(0x3b4))[1 + Enum_ov003_0215caf0_0_2], &fileData, &fileSize);
            int numFiles = GetNumFilesInPAC((const void*)((struct PacEntry_02020cb8_4 *) fileData));
            for (int i = 0; i < numFiles; i++) {
                void *innerFile = GetFileInPACByIndex((void*)((struct PacEntry_02020aec *) fileData), i, (const char**)(&innerName), (unsigned int*)(&innerLength));
                if (innerFile != 0) {
                    ((BGLayer*)(inn + 0x174 + Enum_ov003_0215caf0_0))->ProcessGraphicsFile((const void*)innerFile, (SafeAllocator*)((SafeAllocator *) (inn + 0x28)), innerLength);
                }
            }
            char *bgLayerToClear;
            for (int i = 0; i < 2; i++) {
                bgLayerToClear = inn + 0x154 + Enum_ov003_0215caf0_0 + i * 0x20;
                ((BGLayer*)(bgLayerToClear))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
                ((BGLayer*)((struct BGLayer_02020cb8_2 *) bgLayerToClear))->CleanCacheAndUploadIndexBuffer((const void*)(0));
            }
            S32(0x354) = (int) ((SafeAllocator *) (inn + 0x28))->Allocate(Enum_ov003_0215caf0_6144);
            char *window;
            for (int i = 0; i < 2; i++) {
                window = inn + 0x194 + Enum_ov003_0215caf0_0 + i * 0xe0;
                SetTextWindowBuffers_0204c7a8((struct TextWindow_0204c7a8 *) window,
                                                                           (SafeAllocator *) (inn + 0x28), S32(0x354), Enum_ov003_0215caf0_512);
                *(char **) (window + 4) = inn + 0x174 + Enum_ov003_0215caf0_0;
            }
            *(char **) (inn + 0x130 + Enum_ov003_0215caf0_0) = inn + 0x154 + Enum_ov003_0215caf0_0;
            U8(0x14a)                 = 2;
            SetTextWindowArray_0205cf78((struct TextWindowManager_0205cf78 *) (inn + 0x98 + Enum_ov003_0215caf0_0),
                                                                                 (struct TextWindow_0205cf78_2 *) (inn + 0x194 + Enum_ov003_0215caf0_0), 2);
            REG16(0x04000008) = (REG16(0x04000008) & ~3) | 2;
            REG16(0x0400000a) = (REG16(0x0400000a) & ~3) | 1;
            REG16(0x0400000c) = (REG16(0x0400000c) & ~3);
            REG16(0x0400000e) = (REG16(0x0400000e) & ~3) | 3;
            REG32(0x04000000) = (REG32(0x04000000) & ~0x1f00) | 0x1700;
            backgroundLoader->RemoveTask(((int *) S32(0x3b4))[1 + Enum_ov003_0215caf0_0_2]);
            ((int *) S32(0x3b4))[1 + Enum_ov003_0215caf0_0_2] = -1;
        }

        if (backgroundLoader->GetTaskStatus(((int *) S32(0x3b4))[2 + Enum_ov003_0215caf0_0_2]) > 0) {
            ((SafeAllocator *) (inn + 0x50))->Reset();
            S32(0x3ac) = (int) ((SafeAllocator *) (inn + 0x50))->Allocate(0xf0);
            for (unsigned char i = 0; i < 6; i++) {
                ((OBJSpriteSet::Metatile*)((struct Sprite_02043368_2 *) (S32(0x3ac) + i * 0x28)))->Reset();
            }
            S32(0x3b0) = (int) ((SafeAllocator *) (inn + 0x50))->Allocate(8);
            ((OBJSpriteSet::List*)((struct SpriteAnimationList_02043368 *) S32(0x3b0)))->Reset();
            U8(0x3a8)  = 0;
            S32(0x398) = S32(0x3ac);
            S16(0x3a4) = 6;
            S32(0x394) = S32(0x3b0);
            void *innerName;
            void *fileData;
            unsigned int fileSize;
            int innerLength;
            backgroundLoader->GetLoadedFileByID(((int *) S32(0x3b4))[2 + Enum_ov003_0215caf0_0_2], &fileData, &fileSize);
            int numFiles = GetNumFilesInPAC((const void*)((struct PacEntry_02020cb8_4 *) fileData));
            for (int i = 0; i < numFiles; i++) {
                void *innerFile = GetFileInPACByIndex((void*)((struct PacEntry_02020aec *) fileData), i, (const char**)(&innerName), (unsigned int*)(&innerLength));
                ((OBJSpriteSet*)(inn + 0x358 + Enum_ov003_0215caf0_0))->LoadFromNitroFile((void*)(innerFile), innerLength, (SafeAllocator*)(inn + 0x50));
            }
            backgroundLoader->RemoveTask(((int *) S32(0x3b4))[2 + Enum_ov003_0215caf0_0_2]);
            ((int *) S32(0x3b4))[2 + Enum_ov003_0215caf0_0_2] = -1;
        }

        int isAllLoaded = 1;
        for (int i = 0; i < 3 + Enum_ov003_0215caf0_0_2; i++) {
            if (((int *) S32(0x3b4))[i] >= 0) {
                isAllLoaded = 0;
            }
        }
        if (isAllLoaded != 0) {
            step++;
        }
    }

    if (step == 2) {
        CollectInnGuests_ov003_0215e1ec(inn);
        if (U8(0x3f0) != 0) {
            SetInnPricePerGuest_ov003_0215ca90(inn, 3);
        } else {
            int priceString = ((int)((StringList*)((struct Struct_0201099c_3 *) (inn + 0x64)))->GetString(0x2710));
            int pricePerGuest = 1;
            if (priceString != 0) {
                pricePerGuest = ParseDecimal_02005a94();
            }
            SetInnPricePerGuest_ov003_0215ca90(inn, pricePerGuest);
            if (pricePerGuest == 0) {
                U8(0x3f2) = 1;
            }
        }
        U8(0x3bc) = 1;
        U8(0x3b8) = 0;
    }
}
