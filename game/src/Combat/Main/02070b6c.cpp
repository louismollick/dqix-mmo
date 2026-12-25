#include <globaldefs.h>
#include "std_library_functions.h"
#include "Memory/SafeAllocator.h"

union Struct_02070b6c {
    struct Header {
        unsigned short monsterId_0_0_ : 15;
        unsigned short unknown_1_7_ : 1;
    } header_0_;
    unsigned int unknown1_0_[33];
};

struct Struct_02070b6c_2 {
    unsigned int entryCount_0_0_ : 12;
    unsigned int unknown_1_4_ : 19;
    unsigned int isResolved_3_7_ : 1;
    Struct_02070b6c* pEntries_4_;
    void* unknown_8_;
};

struct Struct_02070a30;
struct Struct_02070b0c;
struct Struct_02070b0c_2;
struct Struct_02070b6c_3;
struct Struct_02070b6c_4;
struct Struct_02070b6c_5;
struct Struct_020709c8;
extern "C" int func_02070af4(Struct_02070a30*);
extern "C" int func_02070b0c(Struct_02070b0c*, void (*)(Struct_02070b0c*, Struct_02070b0c_2*));
extern "C" Struct_02070b6c_4* func_02070e60(Struct_02070b6c_3*, int, int (*)(Struct_02070b6c_4*));
extern "C" Struct_02070b6c_5* func_02070ee0(Struct_02070b6c_5*, Struct_02070b6c_5*);
extern "C" int func_020709c8(Struct_020709c8*);

// USA: BuildMonsterBattleDataTable_02070b6c
extern "C" ARM void BuildMonsterBattleDataTable_02070b6c(Struct_02070b6c_2* table, SafeAllocator* allocator, Struct_02070b6c_2* fileData, unsigned int fileSize, short* monsterIds, short monsterIdCount) {
    if (!allocator || !fileData || !fileSize || !monsterIds) return;
    if (monsterIdCount <= 0) return;
    memset(table, 0, sizeof(*table));
    Struct_02070b6c_2 fileTable;
    memset(&fileTable, 0, sizeof(fileTable));
    if (fileData) {
        memcpy(&fileTable, fileData, 4);
        fileTable.pEntries_4_ = (Struct_02070b6c*)((char*)fileData + 4);
        fileTable.unknown_8_ = (char*)fileData + (func_02070af4((Struct_02070a30*)&fileTable) + 4);
        if (!fileTable.isResolved_3_7_) {
            func_02070b0c((Struct_02070b0c*)&fileTable, 0);
            fileTable.isResolved_3_7_ = 1;
            fileData->isResolved_3_7_ = 1;
        }
    }
    short* monsterIdCursor = monsterIds;
    int foundCount = 0;
    for (int idCount = monsterIdCount, i = 0; i < idCount; i++, monsterIdCursor++) {
        if (func_02070e60((Struct_02070b6c_3*)&fileTable, *monsterIdCursor, (int (*)(Struct_02070b6c_4*))func_020709c8)) foundCount++;
    }
    table->pEntries_4_ = (Struct_02070b6c*)allocator->Allocate(foundCount * sizeof(Struct_02070b6c));
    if (table->pEntries_4_) {
        table->entryCount_0_0_ = foundCount;
        Struct_02070b6c* destination;
        monsterIdCursor = monsterIds;
        destination = table->pEntries_4_;
        for (int i = 0; i < monsterIdCount; i++, monsterIdCursor++) {
            Struct_02070b6c* foundEntry = (Struct_02070b6c*)func_02070e60((Struct_02070b6c_3*)&fileTable, *monsterIdCursor, (int (*)(Struct_02070b6c_4*))func_020709c8);
            if (foundEntry) {
                memcpy(destination, foundEntry, sizeof(*destination));
                destination++;
            }
        }
    }
    if (foundCount < 2) return;
    if (!table) return;
    int entryCount = table->entryCount_0_0_;
    if (!table->pEntries_4_ || !entryCount) return;
    int sortEnd = entryCount - 1;
    Struct_02070b6c* previousEntry;
    int lastBackwardSwapIndex;
    int lastSwapIndex;
    int sortStart = 0;
    Struct_02070b6c backwardSwapCopy;
    Struct_02070b6c forwardSwapCopy;
    do {
        int i = sortStart;
        lastSwapIndex = -1;
        Struct_02070b6c* entry = &table->pEntries_4_[sortStart];
        for (; i < sortEnd; entry++, i++) {
            if (entry->header_0_.monsterId_0_0_ > entry[1].header_0_.monsterId_0_0_) {
                lastSwapIndex = i;
                forwardSwapCopy = *entry;
                func_02070ee0((Struct_02070b6c_5*)entry, (Struct_02070b6c_5*)(entry + 1));
                func_02070ee0((Struct_02070b6c_5*)(entry + 1), (Struct_02070b6c_5*)&forwardSwapCopy);
            }
        }
        if (lastSwapIndex == -1) break;
        Struct_02070b6c* backwardEntry = &table->pEntries_4_[lastSwapIndex];
        sortEnd = lastSwapIndex;
        lastBackwardSwapIndex = -1;
        for (; lastSwapIndex > sortStart; lastSwapIndex--) {
            previousEntry = backwardEntry - 1;
            if (previousEntry->header_0_.monsterId_0_0_ > backwardEntry->header_0_.monsterId_0_0_) {
                lastBackwardSwapIndex = lastSwapIndex;
                backwardSwapCopy = *backwardEntry;
                func_02070ee0((Struct_02070b6c_5*)backwardEntry, (Struct_02070b6c_5*)previousEntry);
                func_02070ee0((Struct_02070b6c_5*)previousEntry, (Struct_02070b6c_5*)&backwardSwapCopy);
            }
            backwardEntry = previousEntry;
        }
        if (lastBackwardSwapIndex != -1) sortStart = lastBackwardSwapIndex;
        else break;
    } while (1);
}
