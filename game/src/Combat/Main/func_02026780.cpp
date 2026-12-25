#include <globaldefs.h>
#include "World/LootableContainer.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory.h"
#include "NitroSDK/Matrix.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif
struct Struct_02020554;

extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);
extern "C" void* GetZone3D_02012fe4(void);

extern "C" void ClearTreasureMarkers_02026644(char* subScreenDisplay);
extern "C" void func_020269e4(char* arg0, const void* arg1);

struct Struct_02026780_4 {
    unsigned short uniqueID_0_;
    unsigned short itemIDOrRank_2_;
    unsigned short lockType_4_0_ : 2;
    unsigned short lootType_4_2_ : 2;
    unsigned short containerType_4_4_ : 3;
    short unknown_6_;
    Vector3fix position_8_;
    struct Struct_02026780_4* pNext_14_;
};

struct Struct_02026780_5 {
    unsigned char hasMapPosition_0_;
    unsigned char unknown_1_;
    unsigned char zoneCount_2_;
    unsigned char unknown_3_;
    char* pZoneIds_4_;
    fix32_t mapX_8_;
    fix32_t mapZ_c_;
    struct Struct_02026780_5* pNext_10_;
};

struct Struct_02026780 {
#if defined(jpn)
    unsigned char unknown_0_[0x6a8];
#else
    unsigned char unknown1_0_[0x754];
#endif
    struct Struct_02026780_5* pZoneGroups_754_;
    unsigned char unknown_758_[0x22];
    unsigned char treasureZoneCount_77a_;
    unsigned char unknown_77b_[1];
    char* pTreasureZones_77c_;
    unsigned char treasureMarkerCount_780_;
    unsigned char unknown_781_[0x9b8 - 0x781];
    unsigned char isTreasureMarkerLoadPending_9b8_;
};

struct Struct_02026780_2 {
    unsigned short uniqueID_0_;
    unsigned short lockType_2_;
    unsigned short lootType_4_;
    unsigned short containerType_6_;
    unsigned short hasLoot_8_;
    unsigned short hasLootLeft_a_;
    unsigned int unknown_c_;
    Vector3fix position_10_;
};

struct Struct_02026780_3 {
    char unknown_0_[4];
    Struct_02026780_4* pContainerList_4_;
    unsigned short unknown_8_;
};

// USA: LoadTreasureMarkers_02026780
extern "C" ARM int LoadTreasureMarkers_02026780(Struct_02020554* subScreenDisplay, void* treasureArchive, unsigned int archiveLength) {
    Struct_02026780* subScreenDisplayView = (Struct_02026780*)subScreenDisplay;
    int i;
    int isGroupNotFound;
    fix32_t groupMapX;
    fix32_t groupMapZ;
    struct Struct_02026780_5* zoneGroup;

    if (subScreenDisplayView->treasureZoneCount_77a_ == 0 || subScreenDisplayView->pTreasureZones_77c_ == 0) {
        return 0;
    }

    if (IsLocalWirelessGuest_0202c540(func_0202ae18()) != 0) {
        ClearTreasureMarkers_02026644((char*)subScreenDisplayView);
        return 0;
    }

    GetZone3D_02012fe4();
    char allocatorBuffer[0x800];
    SafeAllocator allocator;
    Struct_02026780_3 containerManager;
    Struct_02026780_2 marker;
    allocator.ResetAllocatorPointer();
    allocator.CreateTypeA(allocatorBuffer, sizeof(allocatorBuffer));

    subScreenDisplayView->treasureMarkerCount_780_ = 0;

    for (i = 0; i < subScreenDisplayView->treasureZoneCount_77a_; i++) {
        groupMapX = 0;
        groupMapZ = groupMapX;
        zoneGroup = subScreenDisplayView->pZoneGroups_754_;
        isGroupNotFound = 1;

        while (zoneGroup != 0 && isGroupNotFound) {
            if (zoneGroup->hasMapPosition_0_ == 1) {
                int zoneIndex = 0;
                while (zoneIndex < zoneGroup->zoneCount_2_ && isGroupNotFound) {
                    if (*(unsigned short*)(zoneGroup->pZoneIds_4_ + zoneIndex * 2)
                        == *(unsigned short*)(subScreenDisplayView->pTreasureZones_77c_ + i * 0x1a)) {
                        groupMapX = zoneGroup->mapX_8_;
                        groupMapZ = zoneGroup->mapZ_c_;
                        isGroupNotFound = 0;
                    }
                    zoneIndex++;
                }
            }
            zoneGroup = zoneGroup->pNext_10_;
        }

        allocator.Reset();
        ((LootableContainerManager*)&containerManager)->Reset();
        ((LootableContainerManager*)&containerManager)->Reset();

        ((LootableContainerManager*)&containerManager)->LoadZoneContainers(
            treasureArchive, archiveLength, subScreenDisplayView->pTreasureZones_77c_ + i * 0x1a + 2, &allocator);

        for (Struct_02026780_4* container = containerManager.pContainerList_4_; container != 0; container = container->pNext_14_) {
            VectorizedMemset(&marker, 0, sizeof(marker));
            marker.uniqueID_0_ = container->uniqueID_0_;
            marker.lockType_2_ = container->lockType_4_0_;
            marker.lootType_4_ = container->lootType_4_2_;
            marker.containerType_6_ = container->containerType_4_4_;
            marker.position_10_ = container->position_8_;

            if (marker.containerType_6_ == 0) {
                if (container->itemIDOrRank_2_ == 0) {
                    marker.hasLoot_8_ = 0;
                } else {
                    marker.hasLoot_8_ = 1;
                }
                marker.hasLootLeft_a_ = marker.hasLoot_8_;
                if (!isGroupNotFound) {
                    marker.position_10_.x = groupMapX + fix32_Divide(container->position_8_.x, 9830);
                    marker.position_10_.z = groupMapZ + fix32_Divide(container->position_8_.z, 9830);
                }
                func_020269e4((char*)subScreenDisplayView, &marker);
            }
        }

        ((LootableContainerManager*)&containerManager)->ResetAllocator(&allocator);
        ((LootableContainerManager*)&containerManager)->Reset();
    }

    allocator.Destroy();
    subScreenDisplayView->isTreasureMarkerLoadPending_9b8_ = 0;
    return 1;
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
