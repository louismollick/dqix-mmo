#include <globaldefs.h>

#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "World/LootableContainer.h"
#include "Graphics/LightingManager.h"
#include "Graphics/SPRSprite.h"

extern "C" void func_020133cc(Struct_020133cc* arg0);
extern "C" void func_02013d24(Zone3D* arg0);

// USA: CreatePotsAndBarrels_02013b70
extern "C" ARM void CreatePotsAndBarrels_02013b70(Zone3D* zone, SafeAllocator* allocator)
{
    LootableContainerManager* containerManager = LootableContainerManager::GetMainInstance();
    const unsigned short diffuseColor = LightingManager::GetInstance()->maybePotBarrelDiffuseColor_;
    LootableContainerManager::Container* container = containerManager->pContainerList_;
    unsigned int potOrBarrelCount = 0;

    for (; container != NULL; container = container->pNext)
    {
        if (container->containerType == 1 || container->containerType == 2)
            potOrBarrelCount++;
    }

    zone->unknown_478_ = (int)static_cast<Struct_020133cc*>(
        allocator->Allocate(potOrBarrelCount * sizeof(Struct_020133cc)));
    if (zone->unknown_478_ == NULL)
        return;

    for (container = containerManager->pContainerList_; container != NULL; container = container->pNext)
    {
        if (container->containerType != 1 && container->containerType != 2)
            continue;

        Struct_020133cc* potOrBarrel = &((Struct_020133cc*)zone->unknown_478_)[(unsigned char)zone->unknown_476_];

        func_020133cc((Struct_020133cc*)((int)(potOrBarrel)));
        ((SPRSprite*)(&potOrBarrel->sprites_8_[0]))->Reset();
        potOrBarrel->sprites_8_[0].tint_80_ = diffuseColor;
        ((SPRSprite*)(&potOrBarrel->sprites_8_[1]))->Reset();
        potOrBarrel->sprites_8_[1].tint_80_ = diffuseColor;

        for (int i = 0; i < 4; ++i)
        {
            ((SPRSprite*)(&potOrBarrel->pieces_118_[i]))->Reset();
            potOrBarrel->pieces_118_[i].tint_80_ = diffuseColor;
        }

        Vector3fix* position = reinterpret_cast<Vector3fix*>(&potOrBarrel->sprites_8_[0].unknown_1c_[0]);
        *position = container->position;

        potOrBarrel->sprites_8_[0].unknown_1c_[6] = 0x80;
        potOrBarrel->sprites_8_[0].unknown_1c_[7] = 0x80;
        potOrBarrel->sprites_8_[0].unknown_1c_[8] = 0x80;
        potOrBarrel->containerId_0_ = container->uniqueID;
        potOrBarrel->state_2_ = 0;
        zone->unknown_476_ = (char)((unsigned char)zone->unknown_476_ + 1);
    }

    func_02013d24(zone);
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
