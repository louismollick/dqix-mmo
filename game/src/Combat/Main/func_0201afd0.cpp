#include <globaldefs.h>
#include "GameState/GameState.h"
#include "World/ZoneFeatures.h"
#include "World/ZoneChest.h"
#include "World/LootableContainer.h"
#include "Filesystem/FileIO.h"
#include "Filesystem/BackgroundLoader.h"
#include "NitroSDK/Memory.h"
#include "std_library_functions.h"

#if defined(jpn)
#define func_02094d00 func_02096950
#endif

#if defined(jpn)
#define func_020de848 func_020e01c4
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_0201afd0 {
    unsigned short uniqueID_0_;
    unsigned short itemID_2_;
    unsigned short unknown_4_0_ : 2;
    unsigned short lootType_4_2_ : 2;
    unsigned short containerType_4_4_ : 3;
    short unknown_6_;
    Vector3i position_8_;
};

struct Struct_0201afd0_2;

struct Struct_0201afd0_3 {
    unsigned char adjacencyBits_0_;
};

struct Struct_020e6df0 {
    char filename_0_[11];
};

struct Struct_020105a8;
struct Struct_0201afd0_4;
struct Struct_0201e690;
struct Struct_020134e0_2;
struct Struct_0201afd0_5;
struct Struct_02011430;
struct Struct_0201afd0_6;
struct Struct_0201afd0_7;
extern "C" void* func_0202ae18();
extern "C" void func_020105a8(Struct_020105a8*, int*);
int GenerateGrottoObjectPositionOrientation(void*, int, int, int*, int*, const TileFeaturePlacementData*, bool);
extern "C" Struct_0201e690* func_0201e690(Struct_0201afd0_4*, int);
extern "C" void func_02094d00(Struct_020134e0_2*);
extern "C" void func_02094cdc(Struct_0201afd0_5*, int, SafeAllocator*);
extern "C" int func_02011430(Struct_02011430*, int, int);
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
extern "C" void func_02094d14(Struct_0201afd0_6*, Struct_0201afd0_7*, int);
extern "C" void func_020de848(void*);
extern "C" int LoadItemTableByIds_020de9a4(void*, SafeAllocator*, void*, unsigned int, unsigned short*, unsigned short);
extern "C" void __clear(void*, int);

#if defined(jpn)
extern "C" int func_020e0484(void*, SafeAllocator*, const char*, unsigned short*, unsigned short, bool);
#endif

extern const unsigned char data_020e6e44[15];
extern const Struct_020e6df0 gGrottoChestLootFileName_020e6df0;
extern const char* gItemDataPath_020f2a38;
extern const char* data_020f2a30;

static inline GrottoTilePoint inline_0201afd0(const FloorMap* arg0, unsigned char arg1) {
    return arg0->chests[arg1];
}

static inline int inline_0201afd0_2(int arg0) {
    return (int)(((long long)arg0 * arg0 + 0x800) >> 12);
}

static inline Struct_0201afd0_3 inline_0201afd0_3(const FloorMap* arg0, int arg1, int arg2) {
    Struct_0201afd0_3 var0;
    var0.adjacencyBits_0_ = arg0->GetAdjacencyBits(arg1, arg2);
    return var0;
}

static inline int inline_0201afd0_4(const ActiveGrottoClass* arg0, int arg1) {
    unsigned short var0 = arg0->GetActiveGrottoSeed();
    return var0 + arg1;
}

// USA: PlaceGrottoChests_0201afd0
extern "C" ARM int PlaceGrottoChests_0201afd0(Zone3D* zone, const void* treasureArchive, unsigned int archiveLength, int arg3) {
    Struct_020134e0* zoneFeatures = (Struct_020134e0*)(((Struct_020134e0*)zone->substruct_6c_));
    GameState* gameState = GameState::GetInstance();
    ActiveGrottoClass* grotto = &zone->grotto_;
    int i;
    FloorMap* floorMap = &grotto->floorMap_;
    void* wireless = func_0202ae18();
    Struct_0201afd0_2* containers = (Struct_0201afd0_2*)(zone->unknown_struct_2724_);

    zone->numChests_ = floorMap->chestCount;
    if (zone->numChests_ == 0) {
        int elapsedSeconds;

        func_020105a8((Struct_020105a8*)(gameState), &elapsedSeconds);
        srand(elapsedSeconds + inline_0201afd0_4(grotto, zone->currentGrottoFloor_23ba_));
        return 0;
    }

    zone->unknown_47c_ = (int)((Struct_020133fc*)zone->pAllocator_68_->Allocate(zone->numChests_ * sizeof(Struct_020133fc)));
    zoneFeatures->AllocateZoneFeatures_0201e634(zone->numChests_, zone->pAllocator_68_);
    srand(inline_0201afd0_4(grotto, zone->currentGrottoFloor_23ba_));

    for (i = 0; i < zone->numChests_; i++) {
        Struct_020134e0::Struct_02018300 feature;
        GrottoTilePoint tile;
        Struct_0201afd0_3 adjacency;
        int orientation;
        int isListedAdjacency;

        VectorizedMemset(&feature, 0, sizeof(feature));
        feature.facing_20_ = 0;
        feature.angle_22_ = 0;
        feature.maxDistanceSq_24_ = 0;
        feature.center_8_.unknown1_0_.x = 0;
        feature.center_8_.unknown1_0_.y = 0;
        feature.center_8_.unknown1_0_.z = 0;
        feature.triggerFlags_28_ = 0;
        feature.pNext_70_ = NULL;

        feature.id_0_ = i;
        feature.size_14_.unknown1_0_.z = 0x1000;
        feature.size_14_.unknown1_0_.y = 0x1000;
        feature.size_14_.unknown1_0_.x = 0x1000;
        feature.type_4_ = 1;

        tile = inline_0201afd0(floorMap, i);
        orientation = GenerateGrottoObjectPositionOrientation(
            zone, (unsigned char)(tile.x), (unsigned char)(tile.y), &feature.center_8_.unknown1_0_.x, &feature.center_8_.unknown1_0_.z, NULL, false);
        adjacency = inline_0201afd0_3(floorMap, (unsigned char)(tile.x), (unsigned char)(tile.y));
        isListedAdjacency = 0;
        if (grotto->GetActiveGrottoEnviron() == 2) {
            for (int j = 0; j < 15; j++) {
                if (adjacency.adjacencyBits_0_ == data_020e6e44[j]) {
                    isListedAdjacency = 1;
                    break;
                }
            }
            if (!isListedAdjacency) {
                feature.center_8_.unknown1_0_.y = -0x4cc;
            }
        }

        switch (orientation) {
        case 0:
            feature.facing_20_ = feature.angle_22_ = 0x3244;
            break;
        case 1:
            feature.facing_20_ = feature.angle_22_ = 0x1922;
            break;
        case 2:
            feature.facing_20_ = feature.angle_22_ = 0;
            break;
        case 3:
            feature.facing_20_ = feature.angle_22_ = 0x4b66;
            break;
        }

        {
            fix32_t halfWidth = feature.size_14_.unknown1_0_.x / 2;
            fix32_t halfDepth = feature.size_14_.unknown1_0_.z / 2;
            fix32_t halfDepthSq = inline_0201afd0_2(halfDepth);
            fix32_t halfWidthSq = inline_0201afd0_2(halfWidth);

            feature.maxDistanceSq_24_ = halfWidthSq + halfDepthSq;
        }
        feature.pNext_70_ = NULL;
        zoneFeatures->func_0201e710(feature);
    }

    {
        SafeAllocator allocator;
        char allocatorBuffer[0x400];
        LootDistribution lootDistribution;
        Struct_020e6df0 filename;
        const void* script;
        unsigned int length;
        int chestRanks[32];
        unsigned short itemIds[100];
        int elapsedSeconds;
        int itemIdCount;
        int i;
        int chestIndex;

        allocator.CreateTypeA(allocatorBuffer, sizeof(allocatorBuffer));
        filename = gGrottoChestLootFileName_020e6df0;
        if (GetFileInNarcPermissive(treasureArchive, filename.filename_0_, &script, &length)) {
            lootDistribution.Reset();
            lootDistribution.LoadFromScript(&allocator, script, length);
        }

        func_02094d00((Struct_020134e0_2*)(containers));
        func_02094cdc((Struct_0201afd0_5*)(containers), zone->numChests_, zone->pAllocator_68_);
        memset(chestRanks, 1, sizeof(chestRanks));
        for (i = 0; i < zone->numChests_; i++) {
            chestRanks[i] = grotto->RandomizeChestRank(zone->currentGrottoFloor_23ba_);
        }

        func_020105a8((Struct_020105a8*)(gameState), &elapsedSeconds);
        srand(elapsedSeconds + inline_0201afd0_4(grotto, zone->currentGrottoFloor_23ba_));

        __clear(itemIds, sizeof(itemIds));
        itemIdCount = 0;
        for (chestIndex = 0; chestIndex < zone->numChests_; chestIndex++) {
            Struct_020134e0::Struct_02018300* feature = (Struct_020134e0::Struct_02018300*)(func_0201e690((Struct_0201afd0_4*)(zoneFeatures), chestIndex));
            const LootDistribution::Outcome* loot = lootDistribution.Sample(chestRanks[chestIndex]);

            if (loot != NULL) {
                Struct_020133fc* chest = &((Struct_020133fc*)zone->unknown_47c_)[chestIndex];
                Struct_0201afd0 container;

                ResetChest_020133fc((Struct_020133fc*)((int)(chest)));
                chest->position_0_ = feature->center_8_.unknown1_0_;
                chest->rotationY_c_ = feature->facing_20_;
                chest->stateTimer_10_ = 0;
                chest->index_1a_ = chestIndex;
                chest->containerId_1c_ = chestIndex;
                chest->chestType_17_ = 2;
                if (func_02011430((Struct_02011430*)(gameState), zone->currentGrottoFloor_23ba_, chestIndex)) {
                    chest->state_16_ = 8;
                    chest->lidAngle_e_ = 0x4000;
                } else {
                    chest->state_16_ = 1;
                    chest->lidAngle_e_ = 0x647a;
                }
                if (IsLocalWirelessOn_0202b7d8((int*)(wireless))) {
                    chest->isClosedAfterOpening_18_ = 1;
                }
                if (loot->lootType == 2) {
                    itemIds[itemIdCount++] = loot->itemID;
                }

                container.uniqueID_0_ = 0;
                container.itemID_2_ = loot->itemID;
                container.unknown_4_0_ = 0;
                container.lootType_4_2_ = loot->lootType;
                container.containerType_4_4_ = 4;
                container.position_8_ = feature->center_8_.unknown1_0_;
                func_02094d14((Struct_0201afd0_6*)(containers), (Struct_0201afd0_7*)(&container), chest->containerId_1c_);
            }
        }

        func_020de848(zone->unknown_struct_2754_);
        if (itemIdCount > 0) {
#if defined(jpn)
            func_020e0484(zone->unknown_struct_2754_, zone->pAllocator_68_, gItemDataPath_020f2a38, itemIds, itemIdCount, true);
#else
            BackgroundLoader::AddLockGlobal();
            unsigned int fileSize = 0;
            void* fileData = ExtractFileFromGP2((const char*)(gItemDataPath_020f2a38), (const char*)(data_020f2a30), (unsigned int*)(&fileSize));

            if (fileData != NULL) {
                LoadItemTableByIds_020de9a4(zone->unknown_struct_2754_, zone->pAllocator_68_, fileData, fileSize, itemIds, itemIdCount);
            }
            BackgroundLoader::RemoveLockGlobal();
#endif
        }
        allocator.Reset();
        allocator.Destroy();
    }
    return 1;
}
