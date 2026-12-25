#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"
#include <globaldefs.h>
#include "Filesystem/FileIO.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct ItemBag_020a0b8c;
struct ItemSortList_ov002_0215505c_2;
struct Struct_ov002_0215b2c8;
struct ItemTable_0201099c_10;
extern "C" short CountUsedBagSlots_020a0b8c(struct ItemBag_020a0b8c *bag);
extern "C" unsigned char *func_02053c6c(unsigned char *arg0);
extern "C" void ClearItemSortList_ov023_021e1318(struct ItemSortList_ov002_0215505c_2 *sortList);
extern "C" void LoadItemSortList_ov023_021e133c(void *sortList, void *allocator, int scriptData, int scriptSize, int idFilter, short idFilterCount);
extern "C" void ResetItemSortOrder_ov023_021e1518(void *sortList);
extern "C" void func_ov023_021e1474(struct Struct_ov002_0215b2c8 *arg0,
                                                                                              struct ItemTable_0201099c_10 *arg1);
extern "C" char gItemSortListPath_ov002_0216cf83[];
extern "C" char gItemSortListFileName_ov002_0216cf99[];

// USA: LoadFieldMenuItemSortList_ov002_0215b2c8
extern "C" ARM void LoadFieldMenuItemSortList_ov002_0215b2c8(char *menu) {
    unsigned int fileSize;
    short itemIds[0x100];
    GameState *gameState;
    char *party;
    void *bagItemIds;
    int i;
    int j;
    char *sortListBase;
    GameObject *member;
    unsigned char *memberData;
    short itemId;
    short itemCount;
    gameState    = GameState::GetInstance();
    party = (char *) GetParty_02010828(gameState);
    bagItemIds   = *(void **) party;
    itemCount = CountUsedBagSlots_020a0b8c((struct ItemBag_020a0b8c *) party);
    memset(itemIds, -1, sizeof(itemIds));
    memcpy(itemIds, bagItemIds, itemCount * 2);
    for (i = 0; i < *(unsigned char *) (party + 0xf7c); i++) {
        member = gameState->GetPartyMemberByIndex(*(signed char *) (party + 0xf78 + i));
        if (member == NULL) continue;
        memberData = func_02053c6c((unsigned char *) member);
        for (j = 0; j < 8; j++) {
            itemId = ((short *) (memberData + 0x454))[j];
            if (itemId > 0) {
                itemIds[itemCount] = itemId;
                itemCount++;
            }
        }
    }
    ((SafeAllocator *) (menu + 0x850))->Reset();
    sortListBase = menu + 4;
    ClearItemSortList_ov023_021e1318((struct ItemSortList_ov002_0215505c_2 *) (sortListBase + 0x800));
    BackgroundLoader::AddLockGlobal();
    BackgroundLoader::FreeAllocationsGlobal();
    void *sortListFile = ExtractFileFromGP2((const char*)(gItemSortListPath_ov002_0216cf83), (const char*)(gItemSortListFileName_ov002_0216cf99), (unsigned int*)(&fileSize));
    if (sortListFile != NULL) {
        LoadItemSortList_ov023_021e133c(sortListBase + 0x800, menu + 0x850, (int) sortListFile, fileSize, (int) itemIds, itemCount);
    }
    BackgroundLoader::RemoveLockGlobal();
    ResetItemSortOrder_ov023_021e1518(sortListBase + 0x800);
    func_ov023_021e1474(
        (struct Struct_ov002_0215b2c8 *) (sortListBase + 0x800), (struct ItemTable_0201099c_10 *) (menu + 0x3ec + 0x400));
    *(void **) (menu + 0x2534) = ((SafeAllocator *) (menu + 0x850))->Allocate(0x140);
    *(void **) (menu + 0x2538) = ((SafeAllocator *) (menu + 0x850))->Allocate(0xa0);
}
