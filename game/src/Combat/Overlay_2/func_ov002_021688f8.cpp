#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include <globaldefs.h>
#include "Filesystem/FileIO.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define REGION_VALUE(j, u) (j)
#else
#define REGION_VALUE(j, u) (u)
#endif

struct Struct_020a13c4;
struct AccoladeTable_020a15bc;
struct Struct_ov002_021688f8 {
    unsigned int unknown_0_;
    void* pText_4_;
    unsigned int pNext_8_;
    char name_c_[0x38];
    char textBuffer_44_[REGION_VALUE(0x118, 0x200)];
};
struct Struct_ov002_021688f8_2 {
    unsigned char unknown_0_[0x49c];
    unsigned char gender_49c_0_ : 1;
};
extern "C" int IsSelectionScriptIdle_ov002_02168c00(unsigned char *script);
extern "C" void ClearAccoladeTable_020a13c4(struct Struct_020a13c4 *table);
extern "C" void LoadAccoladeTable_020a13e4(void *table, void *allocator, int idFilter, unsigned short idFilterCount, unsigned char categoryMask);
extern "C" void *FindAccolade_020a15bc(struct AccoladeTable_020a15bc *table, int accoladeId);
extern "C" void InitAccoladeEntry_ov002_02168c38(struct Struct_ov002_021688f8 *entry);
extern "C" void SetAccoladeEntryName_ov002_02168d10(unsigned char *entry, int name);
extern "C" int AwardAccolades_ov023_021ed724(void *table, short *accoladeIds, int idCount);
extern "C" void CopyAccoladeEntry_ov002_02168ca8(unsigned char *entry, void *source);
extern "C" int sprintf(char *arg0, const char *arg1, ...);
extern "C" void *__clear(void *arg0, int arg1);
extern "C" char gProfileTitlePathFormat_ov002_0216d326[];
extern "C" char gProfileTitleFileNameFormat_ov002_0216d33d[];

#if defined(jpn)
extern "C" const char data_ov002_0216dab4[];
#endif

// USA: AwardScriptAccolades_ov002_021688f8; JPN: func_ov002_021691dc
extern "C" ARM void AwardScriptAccolades_ov002_021688f8(char *menu) {
    short *accoladeIds;
    unsigned char *entries;
    int i;
    int accoladeCount;
    GameState *gameState = GameState::GetInstance();
    BackgroundLoader::GetInstance();
    if (!IsSelectionScriptIdle_ov002_02168c00(*(unsigned char **) (menu + 0x2000 + REGION_VALUE(0x290, 0x460)))) return;
    accoladeCount = *(short *) (*(char **) (menu + 0x2000 + REGION_VALUE(0x290, 0x460)) + 0x68);
    if (accoladeCount > 0) {
        accoladeIds = (short *) ((SafeAllocator *) (menu + REGION_VALUE(0x3c8, 0x64) + REGION_VALUE(0x400, 0x800)))->Allocate(accoladeCount * 2);
        for (int i = 0; i < accoladeCount; i++) {
            accoladeIds[i] = *(short *) (*(char **) (menu + 0x2000 + REGION_VALUE(0x290, 0x460)) + i * 2 + 0x6a);
        }
        *(void **) (menu + 0x2000 + REGION_VALUE(0x290, 0x460)) = NULL;
        ((SafeAllocator *) (menu + REGION_VALUE(0x38c, 0x28) + REGION_VALUE(0x400, 0x800)))->Reset();
        *(void **) (menu + 0x2000 + REGION_VALUE(0x294, 0x464)) = ((SafeAllocator *) (menu + REGION_VALUE(0x38c, 0x28) + REGION_VALUE(0x400, 0x800)))->Allocate(0x14);
        ClearAccoladeTable_020a13c4((struct Struct_020a13c4 *) *(void **) (menu + 0x2000 + REGION_VALUE(0x294, 0x464)));
        LoadAccoladeTable_020a13e4(*(void **) (menu + 0x2000 + REGION_VALUE(0x294, 0x464)), menu + REGION_VALUE(0x38c, 0x28) + REGION_VALUE(0x400, 0x800), 0, 0, 4);
        *(unsigned char *) (menu + 0x2000 + REGION_VALUE(0x2a1, 0x471)) =
            (AwardAccolades_ov023_021ed724(*(void **) (menu + 0x2000 + REGION_VALUE(0x294, 0x464)), accoladeIds, accoladeCount) & 1) ? 1 : 0;
        char *protagonist = (char *) gameState->GetProtagonist();
        StringList accoladeNames;
        accoladeNames.Reset();
#if defined(jpn)
        accoladeNames.LoadSubsetFromFile((SafeAllocator*)(menu + 0x78c), data_ov002_0216dab4, accoladeIds, (unsigned short)accoladeCount, (*(struct Struct_ov002_021688f8_2**)(protagonist + 0x144))->gender_49c_0_, true);
#else
        char archivePath[0x40];
        char fileName[0x20];
        unsigned int fileSize;
        BackgroundLoader::AddLockGlobal();
        fileSize = 0;
        __clear(archivePath, 0x40);
        __clear(fileName, 0x20);
        sprintf(archivePath, gProfileTitlePathFormat_ov002_0216d326, (*(struct Struct_ov002_021688f8_2 **) (protagonist + 0x150))->gender_49c_0_);
        sprintf(fileName, gProfileTitleFileNameFormat_ov002_0216d33d, (*(struct Struct_ov002_021688f8_2 **) (protagonist + 0x150))->gender_49c_0_);
        void *file = ExtractFileFromGP2((const char*)(archivePath), (const char*)(fileName), (unsigned int*)(&fileSize));
        if (file != NULL) {
            accoladeNames.LoadSubsetFromMemory((SafeAllocator*)(menu + REGION_VALUE(0x38c, 0x28) + REGION_VALUE(0x400, 0x800)), (void*)(file), fileSize, (const short*)(accoladeIds), accoladeCount);
        }
        BackgroundLoader::RemoveLockGlobal();
#endif
        entries = (unsigned char *) ((SafeAllocator *) (menu + REGION_VALUE(0x3c8, 0x64) + REGION_VALUE(0x400, 0x800)))->Allocate(50 * sizeof(Struct_ov002_021688f8));
        for (i = 0; i < accoladeCount; i++) {
            InitAccoladeEntry_ov002_02168c38((struct Struct_ov002_021688f8 *) (entries + i * sizeof(Struct_ov002_021688f8)));
            void *accolade =
                FindAccolade_020a15bc(*(struct AccoladeTable_020a15bc **) (menu + 0x2000 + REGION_VALUE(0x294, 0x464)), accoladeIds[i]);
            if (accolade == NULL) continue;
            int accoladeName = ((int)accoladeNames.GetString(accoladeIds[i]));
            if (accoladeName == 0) continue;
            CopyAccoladeEntry_ov002_02168ca8(entries + i * sizeof(Struct_ov002_021688f8), accolade);
            SetAccoladeEntryName_ov002_02168d10(entries + i * sizeof(Struct_ov002_021688f8), accoladeName);
        }
        *(void **) (menu + 0x2000 + REGION_VALUE(0x294, 0x464)) = NULL;
        ((SafeAllocator *) (menu + REGION_VALUE(0x38c, 0x28) + REGION_VALUE(0x400, 0x800)))->Reset();
        *(void **) (menu + 0x2000 + REGION_VALUE(0x29c, 0x46c)) = ((SafeAllocator *) (menu + REGION_VALUE(0x38c, 0x28) + REGION_VALUE(0x400, 0x800)))->Allocate(accoladeCount * sizeof(Struct_ov002_021688f8));
        for (int i = 0; i < accoladeCount; i++) {
            InitAccoladeEntry_ov002_02168c38((struct Struct_ov002_021688f8 *) (*(unsigned char **) (menu + 0x2000 + REGION_VALUE(0x29c, 0x46c)) + i * sizeof(Struct_ov002_021688f8)));
            CopyAccoladeEntry_ov002_02168ca8(*(unsigned char **) (menu + 0x2000 + REGION_VALUE(0x29c, 0x46c)) + i * sizeof(Struct_ov002_021688f8), entries + i * sizeof(Struct_ov002_021688f8));
            SetAccoladeEntryName_ov002_02168d10(*(unsigned char **) (menu + 0x2000 + REGION_VALUE(0x29c, 0x46c)) + i * sizeof(Struct_ov002_021688f8),
                                                 (int) (entries + i * sizeof(Struct_ov002_021688f8) + 0xc));
        }
        *(unsigned char *) (menu + 0x2000 + REGION_VALUE(0x2a0, 0x470)) = accoladeCount;
        *(int *) (menu + 0x1000 + REGION_VALUE(0xa88, 0xbc0)) += 1;
    } else {
        *(void **) (menu + 0x2000 + REGION_VALUE(0x290, 0x460)) = NULL;
        *(int *) (menu + 0x1000 + REGION_VALUE(0xa88, 0xbc0))   = 100;
    }
}
