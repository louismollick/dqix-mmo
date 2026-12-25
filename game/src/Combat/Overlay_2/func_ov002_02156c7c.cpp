#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include <globaldefs.h>

#if defined(jpn)
#define func_020de848 func_020e01c4
#endif

#if defined(jpn)
#define RG(u, j) (j)
#else
#define RG(u, j) (u)
#endif

struct SkillTable_0200f3a4_8;
struct SkillTable_0209a470;
struct SpellTable_02086f24_6;
struct Struct_02013fb4;
extern "C" void func_020de848(void *arg0);
extern "C" void ClearSpellTable_0209a804(int *table);
extern "C" void ClearSkillTable_0209a338(struct SkillTable_0200f3a4_8 *table);
extern "C" void BuildSkillTable_0209a470(struct SkillTable_0209a470 *table,
                                                                                                    SafeAllocator *allocator,
                                                                                                    struct Struct_02013fb4 *scriptData,
                                                                                                    int scriptSize);
extern "C" void BuildSpellTable_0209a8b4(struct SpellTable_02086f24_6 *table,
                                                                                                    SafeAllocator *allocator,
                                                                                                    struct Struct_02013fb4 *scriptData,
                                                                                                    int scriptSize);
extern "C" void LoadItemTableByCategories_020dea64(void *itemTable, void *allocator, void *fileData, unsigned int fileSize, const void *categories, int categoryCount);
extern "C" char gMenuItemTableCategories_ov002_0216c96e[];

// USA: BuildLoadedMenuTables_ov002_02156c7c
extern "C" ARM void BuildLoadedMenuTables_ov002_02156c7c(char *menu) {
    void *itemFile;
    unsigned int itemFileSize;
    void *spellFile;
    unsigned int spellFileSize;
    void *skillFile;
    unsigned int skillFileSize;

    if (!(*(unsigned int *) (menu + 0x2000 + RG(0x47c, 0x2ac)) & 0x10)) return;

    BackgroundLoader *loader = BackgroundLoader::GetInstance();
    unsigned char doneCount          = 0;
    for (unsigned char i = 0; i < 3; i++) {
        if (loader->GetTaskStatus(*(int *) (menu + i * 4 + 0x1000 + RG(0xba4, 0xa6c)))) {
            doneCount++;
        }
    }
    if (doneCount != 3) return;

    int *taskId = (int *) (menu + RG(0x3a4, 0x26c) + 0x1800);
    if (loader->GetTaskStatus(*(int *) (menu + 0x1000 + RG(0xba4, 0xa6c)))) {
        loader->GetLoadedFileByID(*taskId, &itemFile, &itemFileSize);
        ((SafeAllocator *) (menu + RG(0, 0x374) + RG(0x810, 0x400)))->Reset();
        func_020de848(menu + RG(0x3ec, 0) + RG(0x400, 0x750));
        LoadItemTableByCategories_020dea64(menu + RG(0x3ec, 0) + RG(0x400, 0x750), menu + RG(0, 0x374) + RG(0x810, 0x400), itemFile, itemFileSize, gMenuItemTableCategories_ov002_0216c96e, 2);
        loader->RemoveTask(*taskId);
        *taskId = -1;
    }
    taskId = (int *) (menu + RG(0x3a8, 0xa70) + RG(0x1800, 0x1000));
    if (loader->GetTaskStatus(*(int *) (menu + 0x1000 + RG(0xba8, 0xa70)))) {
        loader->GetLoadedFileByID(*taskId, &spellFile, &spellFileSize);
        ClearSpellTable_0209a804((int *) (menu + RG(0x44, 0x27c) + RG(0x2400, 0x2000)));
        if (spellFile != NULL && spellFileSize != 0) {
            BuildSpellTable_0209a8b4(
                (struct SpellTable_02086f24_6 *) (menu + RG(0x44, 0x27c) + RG(0x2400, 0x2000)), (SafeAllocator *) (menu + RG(0x8c, 0x7f0) + RG(0x800, 0)),
                (struct Struct_02013fb4 *) spellFile, spellFileSize);
        }
        loader->RemoveTask(*taskId);
        *taskId = -1;
    }
    taskId = (int *) (menu + RG(0x3ac, 0x274) + 0x1800);
    if (loader->GetTaskStatus(*(int *) (menu + 0x1000 + RG(0xbac, 0xa74)))) {
#if !defined(jpn)
        if (*(unsigned char *) (menu + 0x2000 + 0x485) == 0) {
#endif
            loader->GetLoadedFileByID(*taskId, &skillFile, &skillFileSize);
            ((SafeAllocator *) (menu + RG(0, 0x3b4) + RG(0x850, 0x400)))->Reset();
            ClearSkillTable_0209a338((struct SkillTable_0200f3a4_8 *) (menu + RG(0x3c, 0x274) + RG(0x2400, 0x2000)));
            if (skillFile != NULL && skillFileSize != 0) {
                BuildSkillTable_0209a470(
                    (struct SkillTable_0209a470 *) (menu + RG(0x3c, 0x274) + RG(0x2400, 0x2000)), (SafeAllocator *) (menu + RG(0, 0x3b4) + RG(0x850, 0x400)),
                    (struct Struct_02013fb4 *) skillFile, skillFileSize);
            }
#if !defined(jpn)
        }
#endif
        loader->RemoveTask(*taskId);
        *taskId = -1;
    }
    *(unsigned int *) (menu + 0x2000 + RG(0x47c, 0x2ac)) |= 0x20;
}
