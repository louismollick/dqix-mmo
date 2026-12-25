#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "World/LootableContainer.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif


struct PotOrBarrel_0201777c {
    unsigned short unknown_0_;
    char unknown_2_[0x22];
    Vector3fix position_24_;
};

struct Zone3D_02017098 {
    unsigned short unknown_0_;
};

struct Struct_ov017_021b5aec {
    SafeAllocator unknown_0_;
    char itemTable_14_[0x18];
    void* pItemTable_2c_;
    int unknown_30_;
    int unknown_34_;
};

struct Struct_ov017_021b5aec_2 {
    unsigned char unknown_0_;
    unsigned char isFinished_1_;
    char unknown_2_[0xe];
    unsigned short potOrBarrelIndex_10_;
    unsigned short itemIdOrGoldAmount_12_;
    char unknown_14_[0x8];
    void* pCurrentLeader_1c_;
    char unknown_20_[0x4];
    LootableContainerManager::Container* pContainer_24_;
    char unknown_28_[0x4];
    Vector3fix position_2c_;
    char unknown_38_[0x4];
    int textBuffer_3c_;
};

extern "C" Zone3D_02017098* GetZone3D_02012fe4(void);
extern "C" unsigned char* func_0205ec34(void);
extern "C" PotOrBarrel_0201777c* GetPotOrBarrel_0201777c(Zone3D_02017098* zone, int index);
extern "C" void EnablePlayerControl_020397c0(void* object);
extern "C" void EndPotOrBarrelLoot_ov017_021b5a30(Struct_ov017_021b5aec_2* task);
extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);
extern "C" void* InitItemTable_020de824(void* itemTable);
extern "C" void ResetItemContext_0207cbe8(char* itemContext);
extern "C" void CollectLoot_0207d538(Struct_ov017_021b5aec* itemContext, int lootType, int itemIdOrGoldAmount, int message, int isNameLoadedById);
extern "C" void func_ov017_021b6174(int arg0, int arg1, int arg2);
extern "C" void func_ov017_021cfde0(unsigned short arg0, unsigned short arg1, unsigned short arg2);

// USA: CollectPotOrBarrelLoot_ov017_021b5aec
extern "C" ARM int CollectPotOrBarrelLoot_ov017_021b5aec(Struct_ov017_021b5aec_2* task) {
#if defined(jpn)
 enum { Enum_ov017_021b5aec_10068 = 0x2794 };
#else
 enum { Enum_ov017_021b5aec_10068 = 0x2754 };
#endif
    Zone3D_02017098* zone = GetZone3D_02012fe4();
    unsigned char* flagManager = func_0205ec34();
    LootableContainerManager* containerManager = LootableContainerManager::GetMainInstance();
    PotOrBarrel_0201777c* potOrBarrel = GetPotOrBarrel_0201777c(zone, task->potOrBarrelIndex_10_);
    if (containerManager == 0 || flagManager == 0 || potOrBarrel == 0) {
        EnablePlayerControl_020397c0(task->pCurrentLeader_1c_);
        EndPotOrBarrelLoot_ov017_021b5a30(task);
        task->isFinished_1_ = 1;
        return 6;
    }

    task->position_2c_.x = potOrBarrel->position_24_.x;
    task->position_2c_.y = potOrBarrel->position_24_.y;
    task->position_2c_.z = potOrBarrel->position_24_.z;
    int isLooted = 1;
    int hasLoot = 0;
    unsigned short listPosition = 0;
    unsigned short containerId = 0;
    LootableContainerManager::Container* container = containerManager->GetContainerByID(potOrBarrel->unknown_0_, &listPosition);
    if (container != 0) {
        containerId = container->uniqueID;
        isLooted = func_0206dfb0((int)flagManager, flagManager + 0x8c, containerId + 0x79e);
        if (!isLooted) {
            task->pContainer_24_ = container;
            if (container->lootType) {
                hasLoot = 1;
                Struct_ov017_021b5aec itemContext;
                InitItemTable_020de824(itemContext.itemTable_14_);
                ResetItemContext_0207cbe8((char*)&itemContext);
                ResetItemContext_0207cbe8((char*)&itemContext);
                itemContext.pItemTable_2c_ = (char*)zone + Enum_ov017_021b5aec_10068;
                CollectLoot_0207d538(&itemContext, container->lootType, container->itemIDOrRank, task->textBuffer_3c_, 1);
                task->itemIdOrGoldAmount_12_ = container->itemIDOrRank;
            }
        }
    }
    func_ov017_021b6174(zone->unknown_0_, task->potOrBarrelIndex_10_, containerId);
    func_ov017_021cfde0(zone->unknown_0_, task->potOrBarrelIndex_10_, containerId);
    if (!isLooted && hasLoot) {
        SetFlags04(GetGameResources(), 0x40);
        return 1;
    }
    EnablePlayerControl_020397c0(task->pCurrentLeader_1c_);
    EndPotOrBarrelLoot_ov017_021b5a30(task);
    task->isFinished_1_ = 1;
    return 6;
}
