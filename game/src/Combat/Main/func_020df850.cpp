#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"

#if defined(jpn)
#define func_020da150 func_020dbb58
#endif

struct Struct_020df850;
struct Struct_020dfa68;

struct Struct_020df850_2 {
    short unknown_0_;
    short entryCount_2_;
    int unknown_4_;
};

struct Struct_020df850_3 {
    unsigned short groupCount_0_;
    unsigned short entryCount_2_;
    unsigned int textSize_4_0_ : 15;
    unsigned int isResolved_5_7_ : 1;
    unsigned int unknown_6_0_ : 16;
    void *pGroups_8_;
    void *pText_c_;
};

struct Struct_020df850_4;

typedef int (*Type_020df850)(struct Struct_020df850 *, struct Struct_020dfa68 *);

extern "C" int GetGroupAndEntryDataSize_020dfbc0(struct Struct_020df850_4 *);
extern "C" int func_020df77c(struct Struct_020df850 *, struct Struct_020dfa68 *);
extern "C" int func_020dfa68(struct Struct_020df850 *, Type_020df850);
extern "C" int func_020dfabc(struct Struct_020df850_3 *, struct Struct_020df850_3 *, char *, Type_020df850);

struct Struct_020df850_5;
typedef int (*Type_020df850_2)(void *);
extern "C" void *func_020dfb48(struct Struct_020df850_5 *, int, Type_020df850_2);

extern "C" char *func_020da150(SafeAllocator *, const char *);
extern "C" short func_020df774(short *);

// USA: LoadGroupedTextTable_020df850
extern "C" ARM int LoadGroupedTextTable_020df850(struct Struct_020df850_3 *table, SafeAllocator *allocator,
                                 struct Struct_020df850_3 *fileData, void *fileSize, short groupId) {
    struct Struct_020df850_3 fileTable;
    char isAlreadyResolved;
    struct Struct_020df850_2 *group;
    struct Struct_020df850_2 *groupCopy;
    struct Struct_020df850_2 *sourceEntry;
    struct Struct_020df850_2 *entryCopy;
    int groupAndEntrySize;
    int textSize;
    int groupEntryCount;
    int i;

    if (allocator == NULL || fileData == NULL || fileSize == NULL) return 0;
    if (groupId < 0) {
        if (allocator != NULL && fileData != NULL) {
            memcpy(table, fileData, 8);
            groupAndEntrySize = GetGroupAndEntryDataSize_020dfbc0((struct Struct_020df850_4 *)table);
            textSize = table->textSize_4_0_;
            if (groupAndEntrySize)
                table->pGroups_8_ = allocator->Allocate(groupAndEntrySize);
            else
                table->pGroups_8_ = NULL;
            table->pText_c_ = textSize ? allocator->Allocate(textSize) : NULL;
            if (table->pGroups_8_ != NULL) memcpy(table->pGroups_8_, (char *)fileData + 8, groupAndEntrySize);
            if (table->pText_c_ != NULL)
                memcpy(table->pText_c_, (char *)fileData + (GetGroupAndEntryDataSize_020dfbc0((struct Struct_020df850_4 *)table) + 8), textSize);
            if ((Type_020df850)func_020df77c) func_020dfa68((struct Struct_020df850 *)table, (Type_020df850)func_020df77c);
            table->isResolved_5_7_ = 1;
        }
    } else {
        memset(&fileTable, 0, 0x10);
        func_020dfabc(&fileTable, fileData, &isAlreadyResolved, func_020df77c);
        group = (struct Struct_020df850_2 *)func_020dfb48(
            (struct Struct_020df850_5 *)&fileTable, groupId, (Type_020df850_2)func_020df774);
        if (group != NULL) {
            memset(table, 0, 0x10);
            table->groupCount_0_ = 1;
            table->entryCount_2_ = group->entryCount_2_;
            table->pGroups_8_ = allocator->Allocate(GetGroupAndEntryDataSize_020dfbc0((struct Struct_020df850_4 *)table));
            if (table->pGroups_8_ != NULL) {
                memcpy(table->pGroups_8_, group, 8);
                groupCopy = (struct Struct_020df850_2 *)table->pGroups_8_;
                groupEntryCount = groupCopy->entryCount_2_;
                if (groupCopy->entryCount_2_ == 0 || groupCopy->unknown_4_ == -1 || group->unknown_4_ == 0) {
                    groupCopy->entryCount_2_ = 0;
                    ((struct Struct_020df850_2 *)table->pGroups_8_)->unknown_4_ = 0;
                } else {
                    groupCopy->unknown_4_ = (int)(groupCopy + 1);
                    sourceEntry = (struct Struct_020df850_2 *)group->unknown_4_;
                    entryCopy = (struct Struct_020df850_2 *)((struct Struct_020df850_2 *)table->pGroups_8_)->unknown_4_;
                    memcpy(entryCopy, sourceEntry, groupEntryCount * 8);
                    for (i = 0; i < groupEntryCount; i++, entryCopy++, sourceEntry++) {
                        entryCopy->unknown_4_ = (int)func_020da150(allocator, (const char *)sourceEntry->unknown_4_);
                    }
                }
            }
        }
    }
    return 1;
}
