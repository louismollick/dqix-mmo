#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"
#include "Combat/MapDisplay.h"
#include "Graphics/BGLayer.h"
#include "Graphics/OBJSpriteSet.h"

#if defined(jpn)
#define func_020de848 func_020e01c4
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct TextWindowManager_0205cfd4 { char unknown_0_[0xbc]; };
struct KeyMenuCursor_0205bef8 { char unknown_0_[0x40]; };
struct CallToArms_02092aa4 { char unknown_0_[0x3c]; };
#if defined(jpn)
struct Struct_0203c0cc { char unknown_0_[0x38]; };
enum { Enum_ov000_021723a8_1096 = 0x488, Enum_ov000_021723a8_9 = 5 };
#else
struct Struct_0203c0cc { char unknown_0_[0x18]; };
enum { Enum_ov000_021723a8_1096 = 0x448, Enum_ov000_021723a8_9 = 9 };
#endif

extern "C" void func_020de848(void* arg0);
extern "C" void InitTextWindowManager_0205cfd4(struct TextWindowManager_0205cfd4* windowManager);
extern "C" void InitKeyMenuCursor_0205bef8(struct KeyMenuCursor_0205bef8* cursor);
extern "C" void InitTextWindow_0204c684(void* textWindow);
extern "C" void ResetCallToArms_02092aa4(CallToArms_02092aa4* callToArms, int callerIndex);
extern "C" void* func_0202ae18(GameState* arg0);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void func_0203c0cc(struct Struct_0203c0cc* arg0);

struct Struct_ov000_021723a8;
extern "C" void RefreshPartyMemberPanelOrder_ov000_0217228c(struct Struct_ov000_021723a8* battleUI);
extern "C" void func_ov000_0216ff28(void* arg0);
extern "C" void func_ov000_0217feb0(struct Struct_ov000_021723a8* arg0, unsigned char arg1, int arg2);
extern "C" void PositionPartyMemberPanels_ov000_02174b14(struct Struct_ov000_021723a8* battleUI);

struct Struct_ov000_021723a8_2 {
    void* pItemTable_0_;
    void* pStringList_4_;
    char unknown_8_[0x38 - 0x8];
    void* pWindowManager_38_;
    char unknown_3c_[0x44 - 0x3c];
    int x_44_;
    int y_48_;
    char unknown_4c_[Enum_ov000_021723a8_1096 - 0x4c];
};

struct Struct_ov000_021723a8 {
    char unknown_0_[0x20];
    int scriptedBattleId_20_;
    char unknown_24_[0x68 - 0x24];
    int weaponTypeMask_68_;
    signed char panelOrder_6c_[4];
    char unknown_70_[0x7c - 0x70];
    struct CallToArms_02092aa4 callToArms_7c_;
    char stringList_b8_[0xd0 - 0xb8];
    char itemTable_d0_[0xe8 - 0xd0];
    char dropItemTable_e8_[0x11c - 0xe8];
    char spriteSet_11c_[0x170 - 0x11c];
    int pMetatiles_170_;
    int pSpriteList_174_;
    int pCharacterData_178_;
    int selectedMemberIndex_17c_;
    volatile unsigned short savedSubBG0Control_180_;
    volatile unsigned short savedSubBG1Control_182_;
    int savedSubBGVRAMBanks_184_;
    struct TextWindowManager_0205cfd4 windowManager_188_;
    char unknown_244_[0x244 - 0x188 - sizeof(struct TextWindowManager_0205cfd4)];
    struct KeyMenuCursor_0205bef8 keyMenuCursor_244_;
    char unknown_284_[0x284 - 0x244 - sizeof(struct KeyMenuCursor_0205bef8)];
    char textWindows_284_[7][0xe0];
    struct BGLayer_02020cb8 bgLayers_8a4_[3];
    char unknown_904_[4];
    int step_908_;
    int loadTaskId_90c_;
    int slideStep_910_;
    int unknown_914_;
    int unknown_918_;
    int unknown_91c_;
    int unknown_920_;
    int unknown_924_;
    int unknown_928_;
    int unknown_92c_;
    char unknown_930_[4];
    int metatileSlideStep_934_;
    char unknown_938_[4];
    int shakeTimer_93c_;
    int shakeOffsetX_940_;
    int shakeOffsetY_944_;
    char unknown_948_[0x950 - 0x948];
    int turnCount_950_;
    unsigned char surpriseSide_954_;
    unsigned char surpriseMessageVariant_955_;
    unsigned char confirmDelayCount_956_;
    char unknown_957_;
    struct Struct_ov000_021723a8_2 panels_958_[4];
    SafeAllocator spriteAllocator_1a78_;
    SafeAllocator stringListAllocator_1a8c_;
    SafeAllocator textWindowAllocator_1aa0_;
    SafeAllocator bgLayerAllocator_1ab4_;
    SafeAllocator itemTableAllocator_1ac8_;
    SafeAllocator dropItemTableAllocator_1adc_;
    int pAllocator_1af0_;
    char unknown_1af4_[4];
    SafeAllocator allocator_1af8_;
#if !defined(jpn)
    struct Struct_0203c0cc enemyGroupNameTexts_1b0c_[3];
#endif
    struct Struct_0203c0cc waitingText_1b54_;
    struct Struct_0203c0cc allTargetsText_1b6c_;
    struct Struct_0203c0cc labelTexts_1b84_[Enum_ov000_021723a8_9];
    struct Struct_0203c0cc enemyNameTexts_1c5c_[8];
    char unknown_1d1c_[0x1d5c - 0x1d1c];
    unsigned char aliveEnemyCount_1d5c_;
    char unknown_1d5d_;
    unsigned short slideDelay_1d5e_;
    unsigned char windowStack_1d60_[8];
    signed char windowStackTop_1d68_;
    unsigned char partyCommandRow_1d69_;
    char unknown_1d6a_;
    signed char memberListRow_1d6b_;
    signed char tacticRow_1d6c_;
    char unknown_1d6d_;
    signed char weaponTypeRow_1d6e_;
    signed char weaponListRow_1d6f_;
    unsigned char messageStep_1d70_;
    char unknown_1d71_;
    unsigned short flags_1d72_;
    char unknown_1d74_[4];
    unsigned char isBattleUnwinnable_1d78_;
    unsigned char isDescriptionRewriteEnabled_1d79_;
    unsigned char isJinglePlaying_1d7a_;
    char unknown_1d7b_;
    int pSlidePositions_1d7c_;
    unsigned char isCommandInputDone_1d80_;
    unsigned char windowRebuildStep_1d81_;
};

struct Struct_ov000_02184288_3 {
    int unknown_0_;
    int unknown_4_;
    struct Struct_ov000_021723a8* pBattleUI_8_;
};
extern struct Struct_ov000_02184288_3 data_ov000_02184288;

// USA: InitBattleUI_ov000_021723a8
extern "C" ARM void InitBattleUI_ov000_021723a8(struct Struct_ov000_021723a8* battleUI, int allocator) {
    battleUI->scriptedBattleId_20_ = -1;
    battleUI->spriteAllocator_1a78_.ResetAllocatorPointer();
    battleUI->stringListAllocator_1a8c_.ResetAllocatorPointer();
    battleUI->bgLayerAllocator_1ab4_.ResetAllocatorPointer();
    battleUI->textWindowAllocator_1aa0_.ResetAllocatorPointer();
    battleUI->itemTableAllocator_1ac8_.ResetAllocatorPointer();
    battleUI->dropItemTableAllocator_1adc_.ResetAllocatorPointer();
    battleUI->allocator_1af8_.ResetAllocatorPointer();
    func_020de848(battleUI->itemTable_d0_);
    func_020de848(battleUI->dropItemTable_e8_);
    data_ov000_02184288.pBattleUI_8_ = battleUI;
    battleUI->weaponTypeMask_68_ = 0;
    battleUI->pCharacterData_178_ = 0;
    battleUI->selectedMemberIndex_17c_ = -1;
    battleUI->flags_1d72_ = 0;
    battleUI->flags_1d72_ |= 2;
    battleUI->savedSubBGVRAMBanks_184_ = 0;
    {
        volatile unsigned short* bgControlRegisters = (volatile unsigned short*)0x4001008;
        volatile short bg0ControlCopy, bg1ControlCopy;
        {
            unsigned short bg0Control = bgControlRegisters[0];
            bg0ControlCopy = bg0Control;
            battleUI->savedSubBG0Control_180_ = bg0Control;
            bg0ControlCopy;
        }
        {
            unsigned short bg1Control = bgControlRegisters[1];
            bg1ControlCopy = bg1Control;
            battleUI->savedSubBG1Control_182_ = bg1Control;
            bg1ControlCopy;
        }
    }
    ((BGLayer*)(&battleUI->bgLayers_8a4_[0]))->Reset();
    ((BGLayer*)(&battleUI->bgLayers_8a4_[1]))->Reset();
    ((BGLayer*)(&battleUI->bgLayers_8a4_[2]))->Reset();
    InitTextWindowManager_0205cfd4(&battleUI->windowManager_188_);
    InitKeyMenuCursor_0205bef8(&battleUI->keyMenuCursor_244_);
    for (int i = 0; i < 7; i++) {
        InitTextWindow_0204c684(battleUI->textWindows_284_[i]);
    }
    battleUI->pAllocator_1af0_ = allocator;
    ResetCallToArms_02092aa4(&battleUI->callToArms_7c_, 0);
    ((OBJSpriteSet*)(battleUI->spriteSet_11c_))->Reset();
    battleUI->pMetatiles_170_ = 0;
    battleUI->pSpriteList_174_ = 0;
    battleUI->slideStep_910_ = 0;
    battleUI->metatileSlideStep_934_ = 0;
    battleUI->step_908_ = 0;
    battleUI->loadTaskId_90c_ = -1;
    battleUI->unknown_914_ = 0;
    battleUI->unknown_918_ = 0;
    battleUI->unknown_91c_ = 0;
    battleUI->unknown_920_ = 0x100;
    battleUI->unknown_924_ = 0x100;
    battleUI->unknown_928_ = 0x100;
    battleUI->unknown_92c_ = 0;
    battleUI->slideDelay_1d5e_ = 0x10;
    battleUI->shakeTimer_93c_ = 0;
    battleUI->shakeOffsetX_940_ = 0;
    battleUI->shakeOffsetY_944_ = 0;
    memset(battleUI->windowStack_1d60_, 0, 8);
    battleUI->windowStackTop_1d68_ = 0;
    battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_] = 1;
    battleUI->partyCommandRow_1d69_ = 0;
    battleUI->memberListRow_1d6b_ = -1;
    battleUI->tacticRow_1d6c_ = -1;
    battleUI->weaponTypeRow_1d6e_ = -1;
    battleUI->weaponListRow_1d6f_ = -1;
    battleUI->messageStep_1d70_ = 0;
    battleUI->isDescriptionRewriteEnabled_1d79_ = 1;
    battleUI->isCommandInputDone_1d80_ = 0;
    battleUI->windowRebuildStep_1d81_ = 0;
    battleUI->aliveEnemyCount_1d5c_ = 0;
    battleUI->isJinglePlaying_1d7a_ = 0;
    GameState* gameState = GameState::GetInstance();
    func_0202ae18(gameState);
    int protagonistIndex = GetProtagonistObjectIndex_020100a8(gameState);
    if (protagonistIndex < 0) {
        protagonistIndex = 0;
    }
    battleUI->selectedMemberIndex_17c_ = protagonistIndex;
    RefreshPartyMemberPanelOrder_ov000_0217228c(battleUI);
    func_0203c0cc(&battleUI->waitingText_1b54_);
    func_0203c0cc(&battleUI->allTargetsText_1b6c_);
    for (int i = 0; i < Enum_ov000_021723a8_9; i++) {
        func_0203c0cc(&battleUI->labelTexts_1b84_[i]);
    }
#if !defined(jpn)
    for (int i = 0; i < 3; i++) {
        func_0203c0cc(&battleUI->enemyGroupNameTexts_1b0c_[i]);
    }
#endif
    for (int i = 0; i < 8; i++) {
        func_0203c0cc(&battleUI->enemyNameTexts_1c5c_[i]);
    }
    struct Struct_ov000_021723a8_2* panel;
    for (int i = 0; i < 4; i++) {
        panel = &battleUI->panels_958_[battleUI->panelOrder_6c_[i]];
        func_ov000_0216ff28(panel);
        panel->x_44_ = 0;
        panel->y_48_ = 0;
        panel->pWindowManager_38_ = &battleUI->windowManager_188_;
        panel->pStringList_4_ = battleUI->stringList_b8_;
        panel->pItemTable_0_ = battleUI->itemTable_d0_;
    }
    func_ov000_0217feb0(battleUI, 0, -1);
    func_ov000_0217feb0(battleUI, 1, GetProtagonistObjectIndex_020100a8(gameState));
    PositionPartyMemberPanels_ov000_02174b14(battleUI);
    battleUI->pSlidePositions_1d7c_ = 0;
    battleUI->isBattleUnwinnable_1d78_ = 0;
    battleUI->turnCount_950_ = 0;
    battleUI->surpriseSide_954_ = 0;
    battleUI->surpriseMessageVariant_955_ = 0;
    battleUI->confirmDelayCount_956_ = 0;
}
