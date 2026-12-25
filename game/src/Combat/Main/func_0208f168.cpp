#include <globaldefs.h>
#include "GameState/GameState.h"
#include "NitroSDK/Matrix.h"

extern "C" void* GetZone3D_02012fe4(void);
extern "C" void* GetFieldItemSpots_0208e0a8(void);
extern "C" void* GetEffectManager_02057924(void);
extern "C" int rand(void);
extern "C" int _s32_div_f(int arg0, int arg1);
extern "C" int GetGroundHeight_02018fbc(int zone, void* position);
extern "C" int HasFieldItemSpots_0208e824(void* itemSpots, char* mapShortName);

struct Struct_0208f168_2 {
    unsigned int unknown_0_0_ : 9;
    unsigned int positionCount_1_1_ : 4;
    unsigned int unknown_1_5_ : 4;
    unsigned int unknown_2_1_ : 8;
    unsigned int unknown_3_1_ : 4;
    unsigned int unknown_3_5_ : 2;
    unsigned int isSetUp_3_7_ : 1;
};

struct Struct_0208f168_3 {
    unsigned int unknown_0_0_ : 21;
    unsigned int itemMask_2_5_ : 8;
    unsigned int unknown_3_5_ : 3;
};

struct Struct_0208f168_4 {
    unsigned int itemIdAndSpotIndex_0_;
    struct Struct_0208f168_3 respawnSettings_4_;
    struct Struct_0208f168_2* pItemSpot_8_;
    Vector3i positions_c_[8];
    struct Struct_0208f168_4* pNext_6c_;
};

struct Struct_0208f168_5 {
    char unknown_0_[4];
    struct Struct_0208f168_4* pFirstMapSpot_4_;
};

struct Struct_0208f168_6 {
    int id_0_;
    Vector3i position_4_;
    int animationTime_10_;
    struct Struct_0208f168_6* pNext_14_;
};

struct Struct_0208f168 {
    char unknown_0_[8];
    void* pObject_8_;
    struct Struct_0208f168_6* pFirstMarker_c_;
};

// USA: BuildFieldItemSpotMarkers_0208f168
extern "C" ARM void BuildFieldItemSpotMarkers_0208f168(struct Struct_0208f168* itemSpotMarkers, void* allocator) {
    if (allocator == 0) {
        return;
    }

    void* zone = GetZone3D_02012fe4();
    char* currentMap = *(char**)((char*)zone + 8);
    struct Struct_0208f168_5* fieldItemSpots = (struct Struct_0208f168_5*)GetFieldItemSpots_0208e0a8();

    if (currentMap == 0) {
        return;
    }
    if (HasFieldItemSpots_0208e824(fieldItemSpots, currentMap + 5) == 0) {
        return;
    }

    if (itemSpotMarkers->pObject_8_ != 0) {
        ((Object3D*)itemSpotMarkers->pObject_8_)->MaybeSetBCFGAnimation(0, 0);
        void* animationConfig = ((Object3D*)itemSpotMarkers->pObject_8_)->GetCurrentAnimationConfig();
        if (animationConfig == 0) {
            return;
        }
        BCFG::AnimationRecord* animationRecord = ((BCFG*)animationConfig)->GetAnimationRecord(0);
        if (animationRecord == 0) {
            return;
        }

        GameState* gameState = GameState::GetInstance();
#if defined(jpn)
        struct Struct_0208f168_2* itemSpots = (struct Struct_0208f168_2*)((char*)gameState + 0x27c + 0x5800);
#else
        struct Struct_0208f168_2* itemSpots = (struct Struct_0208f168_2*)((char*)gameState + 0xdc + 0x5c00);
#endif
        struct Struct_0208f168_4* mapSpot = fieldItemSpots->pFirstMapSpot_4_;
        GetEffectManager_02057924();
        gameState->GetProtagonist();

        unsigned int mapSpotOrdinal = 0;
        while (mapSpot != 0) {
            int spotIndex = (mapSpot->itemIdAndSpotIndex_0_ << 9) >> 25;
            struct Struct_0208f168_2* itemSpot = &itemSpots[spotIndex];
            if (itemSpot->isSetUp_3_7_) {
                mapSpot->pItemSpot_8_ = itemSpot;
                mapSpot->respawnSettings_4_.itemMask_2_5_ = ((*(unsigned int*)itemSpot << 7) >> 24);
                int positionCount = itemSpot->positionCount_1_1_;
                if (spotIndex >= 0x62) {
                    positionCount = 8;
                }
                int positionIndex = 0;
                for (; positionIndex < positionCount; positionIndex++) {
                    Vector3i* positions = mapSpot->positions_c_;
                    if (((*(unsigned int*)itemSpot << 7) >> 24) & (1 << positionIndex)) {
                        struct Struct_0208f168_6* marker = (struct Struct_0208f168_6*)((SafeAllocator*)allocator)->Allocate(0x18);
                        if (marker == 0) {
                            return;
                        }
                        marker->id_0_ = positionIndex + (mapSpotOrdinal << 3);
                        int startTime = animationRecord->startTime;
                        marker->animationTime_10_ = startTime + (rand() % (animationRecord->endTime - startTime));
                        mapSpot->positions_c_[positionIndex].y = GetGroundHeight_02018fbc((int)zone, (void*)&positions[positionIndex]);
                        *(Vector3i*)((int*)&marker->position_4_) = *(Vector3i const*)((int*)&positions[positionIndex]);
                        struct Struct_0208f168_6* lastMarker = itemSpotMarkers->pFirstMarker_c_;
                        if (lastMarker == 0) {
                            itemSpotMarkers->pFirstMarker_c_ = marker;
                            marker->pNext_14_ = 0;
                        } else {
                            while (lastMarker->pNext_14_ != 0) {
                                lastMarker = lastMarker->pNext_14_;
                            }
                            lastMarker->pNext_14_ = marker;
                            marker->pNext_14_ = 0;
                        }
                    }
                }
            }
            mapSpotOrdinal = (mapSpotOrdinal + 1) & 0xff;
            mapSpot = mapSpot->pNext_6c_;
        }
    } else {
        return;
    }
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
