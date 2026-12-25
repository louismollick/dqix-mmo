#include <globaldefs.h>
#include "Combat/LootPointEvent.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif


struct Struct_01ff91ac_7;

struct Struct_0204a054;
struct Struct_0204a054_2;

extern "C" void GetFieldItemSpots_0208e0a8(void);
extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);
extern "C" void* func_0205ec34(void);
extern "C" void func_0208f048(unsigned char* arg0);
extern "C" int rand(void);
extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);

struct Struct_0208ec78_2 {
    char unknown_0_[0x10];
    int animationTime_10_;
    struct Struct_0208ec78_2* pNext_14_;
};

struct Struct_0208ec78_3 {
    unsigned char spotIndex_0_;
    float secondsSincePass_4_;
    struct Struct_01ff91ac_7* pObject_8_;
    struct Struct_0208ec78_2* pFirstMarker_c_;
};

// USA: UpdateFieldItemSpots_0208ec78
extern "C" ARM void UpdateFieldItemSpots_0208ec78(struct Struct_0208ec78_3* itemSpotMarkers) {
    GameState* gameState = GameState::GetInstance();
    GetFieldItemSpots_0208e0a8();
    void* wireless;
    char* animationRecordBytes;
#if defined(jpn)
    Struct_0208ec78* itemSpots = (Struct_0208ec78*)((char*)gameState + 0x5a7c);
#else
    Struct_0208ec78* itemSpots = (Struct_0208ec78*)((char*)gameState + 0x5cdc);
#endif
    wireless = func_0202ae18();

    if (itemSpotMarkers->pObject_8_ != 0) {
        void* animationConfig = ((Object3D*)itemSpotMarkers->pObject_8_)->GetCurrentAnimationConfig();
        if (animationConfig != 0) {
            Struct_0204a054_2* animationRecord = (Struct_0204a054_2*)((BCFG*)((Struct_0204a054*)animationConfig))->GetAnimationRecord(0);
            if (animationRecord != 0) {
                animationRecordBytes = (char*)animationRecord;
                int frameDelta = (int)(4096.0f * ((float)(unsigned int)gameState->GetEffectiveDeltaTime() / 16.666666f));
                int frameRate = *(int*)(animationRecordBytes + 0x18);
                int animationStep = (int)(((long long)frameRate * frameDelta + 0x800) >> 12);
                struct Struct_0208ec78_2* marker = itemSpotMarkers->pFirstMarker_c_;
                while (marker != 0) {
                    marker->animationTime_10_ += animationStep;
                    if (*(int*)(animationRecordBytes + 0x14) < marker->animationTime_10_) {
                        marker->animationTime_10_ = *(int*)(animationRecordBytes + 0x10);
                    }
                    marker = marker->pNext_14_;
                }
            }
        }
    }

    if (IsLocalWirelessGuest_0202c540(wireless) != 0) {
        return;
    }

    itemSpotMarkers->secondsSincePass_4_ = itemSpotMarkers->secondsSincePass_4_ + (float)(unsigned int)gameState->GetEffectiveDeltaTime() / 1000.0f;
    if (itemSpotMarkers->secondsSincePass_4_ < 60.0f) {
        if (itemSpotMarkers->spotIndex_0_ == 0) return;
    }
    if (itemSpotMarkers->secondsSincePass_4_ >= 60.0f) {
        itemSpotMarkers->secondsSincePass_4_ = 0.0f;
    }

    unsigned char spotIndex = itemSpotMarkers->spotIndex_0_;
    Struct_0208ec78* itemSpot;
    int isSkipped = 0;
    itemSpot = &itemSpots[spotIndex];
    if (itemSpot->bits_0_.unknown_3_7_ == 0) isSkipped = 1;
    unsigned int condition = itemSpot->bits_0_.unknown_3_5_;
    if (condition != 1) {
        void* flagManager = func_0205ec34();
        if (itemSpot->bits_0_.unknown_3_5_ == 2 && func_0206dfb0((int)flagManager, (unsigned char*)flagManager + 0x8c, 1944) == 0) {
            isSkipped = 1;
        } else if (itemSpot->bits_0_.unknown_3_5_ == 3 && func_0206dfb0((int)flagManager, (unsigned char*)flagManager + 0x8c, 1942) == 0) {
            isSkipped = 1;
        }
    }

    if (isSkipped != 0) {
        itemSpotMarkers->spotIndex_0_ = (unsigned char)((itemSpotMarkers->spotIndex_0_ + 1) % 100);
        return;
    }

    unsigned char itemCount = 0;
    {
        int i;
        for (i = 0; i < 8; i++) {
            if (((itemSpot->word_0_ << 7) >> 24) & (1u << i)) itemCount++;
        }
    }

    unsigned int updatedItemCount = itemCount;
    if (itemSpot->bits_0_.unknown_0_0_ == 0) {
        unsigned char addedItemCount = 0;
        if (itemCount == 0) {
            addedItemCount = rand() % (itemSpot->bits_0_.unknown_1_1_ + 1);
            if (addedItemCount < itemSpot->bits_0_.unknown_1_5_) addedItemCount = itemSpot->bits_0_.unknown_1_5_;
        } else if (itemCount < itemSpot->bits_0_.unknown_1_1_) {
            addedItemCount = rand() % (itemSpot->bits_0_.unknown_1_1_ - itemCount + 1);
        }

        if (itemSpotMarkers->spotIndex_0_ < 0x62) {
            updatedItemCount = (itemCount + addedItemCount) & 0xff;
            unsigned int positionIndex = rand() % itemSpot->bits_0_.unknown_1_1_;
            while (addedItemCount != 0) {
                unsigned int positionBit = 1u << positionIndex;
                unsigned int itemMask = (itemSpot->word_0_ << 7) >> 24;
                if ((itemMask & positionBit) == 0) {
                    itemSpot->bits_0_.unknown_2_1_ = itemMask | positionBit;
                    addedItemCount--;
                }
                positionIndex++;
                if (positionIndex >= itemSpot->bits_0_.unknown_1_1_) positionIndex = 0;
            }
            SendFieldItemSpotAction_ov017_021d38f8(0, 0, (unsigned char)((itemSpot->word_0_ << 7) >> 24), itemSpotMarkers->spotIndex_0_, itemSpot);
        } else {
            func_0208f048((unsigned char*)itemSpotMarkers);
        }

        itemSpot->bits_0_.unknown_0_0_ = itemSpot->bits_0_.unknown_3_1_ * 30;
    }

    if (updatedItemCount != itemSpot->bits_0_.unknown_1_1_ || itemSpotMarkers->spotIndex_0_ >= 0x62) {
        itemSpot->bits_0_.unknown_0_0_ = itemSpot->bits_0_.unknown_0_0_ - 1;
    }
    itemSpotMarkers->spotIndex_0_ = (unsigned char)((itemSpotMarkers->spotIndex_0_ + 1) % 100);
}
