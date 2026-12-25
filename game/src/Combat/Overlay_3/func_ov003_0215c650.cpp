#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "GameState/GameState.h"
#include "Graphics/LightingManager.h"
#include "NitroSDK/Graphics.h"
#include "Combat/MapDisplay.h"
#include "Graphics/BGLayer.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/StringList.h"

struct BGControlSave_02074af4 {
    unsigned short unknown_0_;
    char unknown_2_[2];
    unsigned short bg1Control_4_;
    char unknown_6_[2];
    unsigned short bg2Control_8_;
    char unknown_a_[2];
    unsigned short bg3Control_c_;
    char unknown_e_[2];
    unsigned char isMainSaved_10_;
    unsigned char isSubSaved_11_;
};

struct StringTable_0201099c_14 {
    char unknown_0_[0x18];
};

struct TextWindowManager_0205cfd4 {
    char unknown_0_[0xbc];
};

struct Struct_02000c9c_83 {
    char unknown_0_[0xe0];
};

struct Struct_ov003_0215c650 {
    SafeAllocator stringAllocator_0_;
    SafeAllocator unknown_14_;
    SafeAllocator bgAllocator_28_;
    SafeAllocator loadTaskIdAllocator_3c_;
    SafeAllocator spriteAllocator_50_;
    struct StringTable_0201099c_14 stringList_64_;
#if defined(jpn)
    struct StringTable_0201099c_14 commonStringList_7c_;
#endif
    void* pTextBuffer_7c_;
    struct BGControlSave_02074af4 bgControlSave_80_;
    int savedMainScreenLayers_94_;
    struct TextWindowManager_0205cfd4 windowManager_98_;
    struct BGLayer_02020cb8 bgLayers_154_[2];
    struct Struct_02000c9c_83 textWindows_194_[2];
    int pCharacterData_354_;
    char spriteSet_358_[0x3ac - 0x358];
    int pMetatiles_3ac_;
    int pSpriteList_3b0_;
    int pLoadTaskIds_3b4_;
    unsigned char step_3b8_;
    unsigned char unknown_3b9_;
    unsigned char cursorChange_3ba_;
    unsigned char goldMode_3bb_;
    unsigned char state_3bc_;
    unsigned char options_3bd_[3];
    unsigned char optionCount_3c0_;
    signed char cursorIndex_3c1_;
    unsigned char isCursorShown_3c2_;
    unsigned char guestCount_3c3_;
    unsigned char guests_3c4_[4];
    int pricePerGuest_3c8_;
    int totalPrice_3cc_;
    int isMorningDayOrEvening_3d0_;
    float nightToMorning_3d4_;
    float morningToDay_3d8_;
    float dayToEvening_3dc_;
    float eveningToNight_3e0_;
    float transitionTime_3e4_;
    int jingleWaitTicks_3e8_;
    unsigned char isFontLoading_3ec_;
    unsigned char fontLoadStep_3ed_;
    unsigned char textSoundType_3ee_;
    unsigned char hasTextSound_3ef_;
    unsigned char isQuestersRest_3f0_;
    unsigned char isReturningToReception_3f1_;
    unsigned char isFree_3f2_;
    unsigned char isUnattended_3f3_;
    unsigned char isHostDisconnected_3f4_;
    unsigned char isSleeping_3f5_;
    int angle_3f8_;
};

extern "C" void SaveMainBGControl_02074af4(struct BGControlSave_02074af4* save);
extern "C" void InitTextWindowManager_0205cfd4(struct TextWindowManager_0205cfd4* windowManager);
extern "C" void InitTextWindow_0204c684(struct Struct_02000c9c_83* textWindow);

// USA: ResetInn_ov003_0215c650
extern "C" ARM void ResetInn_ov003_0215c650(struct Struct_ov003_0215c650* inn) {
    inn->bgControlSave_80_.isMainSaved_10_ = 0;
    inn->bgControlSave_80_.isSubSaved_11_ = 0;
    SaveMainBGControl_02074af4(&inn->bgControlSave_80_);
    inn->savedMainScreenLayers_94_ = (DISPCNT & 0x1f00) >> 8;
    DISPCNT = (DISPCNT & ~0x1f00) | 0x100;

    inn->stringAllocator_0_.ResetAllocatorPointer();
    inn->bgAllocator_28_.ResetAllocatorPointer();
    inn->loadTaskIdAllocator_3c_.ResetAllocatorPointer();
    inn->spriteAllocator_50_.ResetAllocatorPointer();
    ((StringList*)(&inn->stringList_64_))->Reset();
#if defined(jpn)
    ((StringList*)(&inn->commonStringList_7c_))->Reset();
#endif
    inn->pTextBuffer_7c_ = 0;
    InitTextWindowManager_0205cfd4(&inn->windowManager_98_);

    for (int i = 0; i < 2; i++) {
        ((BGLayer*)(&inn->bgLayers_154_[i]))->Reset();
    }
    for (int i = 0; i < 2; i++) {
        InitTextWindow_0204c684(&inn->textWindows_194_[i]);
    }

    inn->pCharacterData_354_ = 0;
    ((OBJSpriteSet*)(inn->spriteSet_358_))->Reset();
    inn->pMetatiles_3ac_ = 0;
    inn->pSpriteList_3b0_ = 0;
    inn->pLoadTaskIds_3b4_ = 0;
    inn->step_3b8_ = 0;
    inn->unknown_3b9_ = 0;
    inn->state_3bc_ = 0;
    inn->cursorChange_3ba_ = 0;
    inn->goldMode_3bb_ = 0;
    for (int i = 0; i < 3; i++) {
        inn->options_3bd_[i] = 0xff;
    }
    inn->optionCount_3c0_ = 0;
    inn->cursorIndex_3c1_ = -1;
    inn->isCursorShown_3c2_ = 0;
    inn->guestCount_3c3_ = 0;
    for (int i = 0; i < 4; i++) {
        inn->guests_3c4_[i] = 0xff;
    }
    inn->pricePerGuest_3c8_ = -1;
    inn->totalPrice_3cc_ = -1;
    GetDayThresholds(&inn->nightToMorning_3d4_, &inn->morningToDay_3d8_, &inn->dayToEvening_3dc_,
                     &inn->eveningToNight_3e0_, &inn->transitionTime_3e4_);
    inn->isMorningDayOrEvening_3d0_ = GameState::GetInstance()->IsMorningDayOrEvening();
    inn->isFontLoading_3ec_ = 0;
    inn->fontLoadStep_3ed_ = 0;
    inn->textSoundType_3ee_ = 0;
    inn->hasTextSound_3ef_ = 1;
    inn->isQuestersRest_3f0_ = 0;
    inn->isReturningToReception_3f1_ = 0;
    inn->isFree_3f2_ = 0;
    inn->isUnattended_3f3_ = 0;
    inn->angle_3f8_ = 0;
    inn->isHostDisconnected_3f4_ = 0;
    inn->isSleeping_3f5_ = 0;
    inn->jingleWaitTicks_3e8_ = 0;
}
