#include <globaldefs.h>
#include <World/LootableContainer.h>
#include <Filesystem/BackgroundLoader.h>
#include <Filesystem/FileIO.h>
#include <World/ZoneChest.h>
#include "World/Zone3DTypes.h"

#if defined(jpn)
#define func_020de848 func_020e01c4
#endif

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif


struct Struct_0201647c {
    unsigned int itemId_0_0_ : 16;
    unsigned int unknown_2_0_ : 16;
    unsigned int presetIndex_4_0_ : 4;
    unsigned int unknown_4_4_ : 28;
    unsigned char unknown_8_[0x64];
    Struct_0201647c* pNext_6c_;
};
struct Struct_0201647c_2 {
    unsigned int unknown_0_;
    Struct_0201647c* pFirstMapSpot_4_;
    unsigned int unknown_8_;
    short* pFountainItemIds_c_;
};
struct Struct_020130b0;
extern "C" void* func_0205ec34();
extern "C" int* func_0202ae18();
extern "C" void* GetFieldItemSpots_0208e0a8();
extern "C" int HasFieldItemSpots_0208e824(void*, char*);
extern "C" int func_0206dfb0(int, unsigned char*, int);
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
extern "C" Struct_020130b0* func_0201e844(void*, int, int);
extern "C" void func_020de848(void*);
extern "C" int LoadItemTableByIds_020de9a4(void*, SafeAllocator*, void*, unsigned int, short*, unsigned short);
extern "C" void CreatePotsAndBarrels_02013b70(Zone3D*, SafeAllocator*);
extern const char* gItemDataPath_020f2a38;
extern const char* data_020f2a30;

#if defined(jpn)
extern "C" int func_020e0484(void*, SafeAllocator*, const char*, short*, unsigned short, bool);
#endif

// USA: SetUpZoneLootContainers_0201647c
extern "C" ARM void SetUpZoneLootContainers_0201647c(Zone3D* zone) {
    SafeAllocator* allocator = zone->pAllocator_68_;
    LootableContainerManager* containerManager = LootableContainerManager::GetMainInstance();
    unsigned char* flagManager = (unsigned char*)func_0205ec34();
    int* wireless = func_0202ae18();
    Struct_0201647c_2* itemSpots = (Struct_0201647c_2*)GetFieldItemSpots_0208e0a8();
    LootableContainerManager::Container* container = containerManager->pContainerList_;
    bool hasItemSpots = false;
    if (HasFieldItemSpots_0208e824(itemSpots, zone->pUnknownStruct_8_->mapShortName_)) hasItemSpots = true;
    int chestCount = 0;
    for (; container; container = container->pNext) {
        if (container->containerType == 0 || container->containerType == 4) chestCount++;
    }
    zone->unknown_47c_ = (int)((Struct_020133fc*)allocator->Allocate(chestCount * sizeof(Struct_020133fc)));
    if (!zone->unknown_47c_) return;
    container = containerManager->pContainerList_;
    zone->numChests_ = 0;
    for (; container; container = container->pNext) {
        if (container->containerType == 0 || container->containerType == 4) {
            Struct_020133fc* chest = &((Struct_020133fc*)zone->unknown_47c_)[zone->numChests_];
            ResetChest_020133fc((Struct_020133fc*)((int)(chest)));
            chest->position_0_ = container->position;
            chest->rotationY_c_ = container->unk_6;
            chest->stateTimer_10_ = 0;
            chest->index_1a_ = zone->numChests_;
            chest->containerId_1c_ = container->uniqueID;
            chest->chestType_17_ = 0;
            if (container->containerType == 4) chest->chestType_17_ = 1;
            if ((container->containerType == 0 &&
                 func_0206dfb0((int)flagManager, flagManager + 0x8c, container->uniqueID + 0x212)) ||
                (container->containerType == 4 &&
                 func_0206dfb0((int)flagManager, flagManager + 0x8c, container->uniqueID + 0x79e))) {
                chest->state_16_ = 8;
                chest->lidAngle_e_ = 0x4000;
                container->lootType = 0;
            } else {
                chest->state_16_ = 1;
                chest->lidAngle_e_ = 0x647a;
            }
            if (IsLocalWirelessOn_0202b7d8(wireless) && container->containerType == 4)
                chest->isClosedAfterOpening_18_ = 1;
            zone->numChests_++;
        } else if (container->containerType == 3) {
            Struct_020130b0* feature = func_0201e844(((Struct_020134e0*)zone->substruct_6c_), 5, (unsigned short)container->unk_6);
            if (feature) *(unsigned short*)((char*)feature + 0x30) = container->uniqueID;
        }
    }
    short itemIds[100];
    int itemIdCount = 0;
    for (container = containerManager->pContainerList_; container; container = container->pNext) {
        if (container->lootType == 2) {
            unsigned int itemId = container->itemIDOrRank;
            bool isNewItemId = true;
            for (int i = 0; i < itemIdCount; i++) {
                if (itemId == itemIds[i]) {
                    isNewItemId = false;
                    break;
                }
            }
            if (isNewItemId) itemIds[itemIdCount++] = itemId;
        }
    }
    if (hasItemSpots && itemSpots->pFirstMapSpot_4_) {
        Struct_0201647c* mapSpot = itemSpots->pFirstMapSpot_4_;
        if (mapSpot->presetIndex_4_0_ == 9) {
            short* fountainItemIdCursor = itemSpots->pFountainItemIds_c_;
            if (fountainItemIdCursor) {
                for (int i = 0; i < 16; itemIdCount++, fountainItemIdCursor++, i++) itemIds[itemIdCount] = *fountainItemIdCursor;
            }
        } else {
            while (mapSpot) {
                itemIds[itemIdCount++] = mapSpot->itemId_0_0_;
                mapSpot = mapSpot->pNext_6c_;
            }
        }
    }
    func_020de848(zone->unknown_struct_2754_);
    if (itemIdCount > 0) {
#if defined(jpn)
        func_020e0484(zone->unknown_struct_2754_, allocator, gItemDataPath_020f2a38, itemIds,
            (unsigned short)itemIdCount, true);
#else
        BackgroundLoader::AddLockGlobal();
        unsigned int fileSize = 0;
        void* fileData = ExtractFileFromGP2((const char*)(gItemDataPath_020f2a38), (const char*)(data_020f2a30), (unsigned int*)(&fileSize));
        if (fileData) LoadItemTableByIds_020de9a4(zone->unknown_struct_2754_, allocator, fileData, fileSize, itemIds, (unsigned short)itemIdCount);
        BackgroundLoader::RemoveLockGlobal();
#endif
    }
    CreatePotsAndBarrels_02013b70(zone, zone->pAllocator_68_);
    if ((*(unsigned short*)(zone->unk_276c + 0x6e))) {
        func_02013cb0(zone, (*(unsigned short*)(zone->unk_276c + 0x6e)));
        (*(unsigned short*)(zone->unk_276c + 0x6e)) = 0;
    }
    if ((*(unsigned short*)(zone->unk_276c + 0x6c))) {
        OpenDoorsByMask_02018c74(zone, (*(unsigned short*)(zone->unk_276c + 0x6c)));
        (*(unsigned short*)(zone->unk_276c + 0x6c)) = 0;
    }
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
