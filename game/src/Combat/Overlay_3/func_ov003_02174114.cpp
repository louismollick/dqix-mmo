#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/BGLayer.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/StringList.h"

struct StringTable_0201099c_14;
struct Struct_ov003_02174114_4;
struct KeyRepeat_02081ee4;
struct RepeatedKey_02081ee4_2;
struct BGLayer_02020cb8;

struct Struct_ov003_02174114 {
#if defined(jpn)
    char unknown_0_[0x28];
    int pTextBuffer_5c_;
    char unknown_2c_[0x868 - 0x2c];
#else
    char unknown1_0_[0x5c];
    int pTextBuffer_5c_;
    char unknown_60_[0x998 - 0x60];
#endif
    int isOpen_998_;
    int textSoundType_99c_;
};

struct Struct_ov003_02174114_2 {
    char unknown_0_[0x56b];
    unsigned char npcCompanionKind_56b_0_ : 4;
    unsigned char unknown_56b_4_ : 4;
};

struct Struct_ov003_02174114_3 {
    int unknown_0_;
    int pAllocators_4_;
    int pSelectedItem_8_;
    char stringList_c_[0x24 - 0xc];
    char bgControlSave_24_[0x34 - 0x24];
    unsigned char isMainSaved_34_;
    unsigned char isSubSaved_35_;
    char unknown_36_[2];
    int savedMainScreenLayers_38_;
#if defined(jpn)
    char unknown_3c_[0x7d8 - 0x3c - 0x84];
#else
    char unknown1_3c_[0x7d8 - 0x3c];
#endif
    char spriteSet_7d8_[0x830 - 0x7d8];
    int pMetatiles_830_;
    char shopData_834_[0x88c - 0x834];
    char keyRepeat_88c_[0x898 - 0x88c];
    char repeatedKey_898_[0x89c - 0x898];
    int pMenuLayout_89c_;
    char bgLayers_8a0_[0x8e0 - 0x8a0];
    char textWindows_8e0_[0xfe0 - 0x8e0];
    int ticks_fe0_;
    int cursorMoveFlags_fe4_;
    int unknown_fe8_;
    int loadTaskId_fec_;
    int savedTextSoundType_ff0_;
    int pCharacterData_ff4_;
    int pCursorTextId_ff8_;
    short cursorMarkWindowId_ffc_;
    short windowId_ffe_;
    short cursorTextIds_1000_[10];
    short page_1014_;
    short pageCount_1016_;
    int unknown_1018_;
    int memberIndices_101c_[5];
    int memberCount_1030_;
    short unknown_1034_[4];
    unsigned char quantity_103c_;
    unsigned char unknown_103d_;
    unsigned char state_103e_;
    unsigned char step_103f_;
    unsigned char messageStep_1040_;
    unsigned char fontLoadStep_1041_;
    unsigned char unknown_1042_;
    signed char memberIndex_1043_;
    signed char previousMemberIndex_1044_;
    char unknown_1045_;
    short flags_1046_;
    short equippedItemId_1048_;
    char unknown_104a_;
    unsigned char isQuantityRaised_104b_;
    unsigned char isQuantityLowered_104c_;
    char unknown_104d_;
    unsigned char isForceClosed_104e_;
    unsigned char isPurchasePending_104f_;
};

extern "C" Struct_ov003_02174114 *GetMessageWindow_020421a0(void);
#if defined(jpn)
extern "C" void StartMessage_0204500c(Struct_ov003_02174114 *, int, int);
#else
extern "C" void StartMessage_0204500c(Struct_ov003_02174114 *, int, int, int);
#endif
extern "C" void SaveMainBGControl_02074af4(void *);
extern "C" void InitItemInfoPanel_ov023_021dc134(void *, int, int);
extern "C" void func_ov003_02174408(Struct_ov003_02174114_4 *);
extern "C" void InitKeyRepeat_02081ee4(KeyRepeat_02081ee4 *, RepeatedKey_02081ee4_2 *);
extern "C" void InitTextWindow_0204c684(void *);
extern "C" unsigned char GetOwnPartyOrder_02011494(char *, void *);
extern "C" GameObject *GetPartyMemberBaseByIndex_0200ff1c(GameState *, int);

#if defined(jpn)
#define FIGHTER_OFF_02174114 0x144
#else
#define FIGHTER_OFF_02174114 0x150
#endif

// USA: InitShop_ov003_02174114
extern "C" ARM void InitShop_ov003_02174114(Struct_ov003_02174114_3 *shop) {
    Struct_ov003_02174114 *messageWindow = GetMessageWindow_020421a0();
    int messageText             = messageWindow->pTextBuffer_5c_;
    shop->savedTextSoundType_ff0_       = messageWindow->textSoundType_99c_;
#if defined(jpn)
    StartMessage_0204500c(messageWindow, messageText, 0);
#else
    StartMessage_0204500c(messageWindow, messageText, 0, 0xe3);
#endif
    messageWindow->isOpen_998_ = 1;
    messageWindow->textSoundType_99c_ = shop->savedTextSoundType_ff0_;

    shop->pAllocators_4_ = 0;
    shop->pSelectedItem_8_ = 0;
    ((StringList*)((StringTable_0201099c_14 *) (shop->stringList_c_)))->Reset();
    shop->isMainSaved_34_ = 0;
    shop->isSubSaved_35_ = 0;
    SaveMainBGControl_02074af4(shop->bgControlSave_24_);
    volatile unsigned int *displayControl = (volatile unsigned int *) 0x4000000;
    unsigned int displayControlValue             = *displayControl;
    shop->savedMainScreenLayers_38_             = (displayControlValue & 0x1f00u) >> 8;
    displayControlValue                          = *displayControl;
    *displayControl                       = (displayControlValue & ~0x1f00u) | 0x100u;
    InitItemInfoPanel_ov023_021dc134((char *) shop + 0x3c, -1, 0);
    ((OBJSpriteSet*)(shop->spriteSet_7d8_))->Reset();
    shop->pMetatiles_830_ = 0;
    func_ov003_02174408((Struct_ov003_02174114_4 *) shop->shopData_834_);
    InitKeyRepeat_02081ee4((KeyRepeat_02081ee4 *) shop->keyRepeat_88c_, (RepeatedKey_02081ee4_2 *) shop->repeatedKey_898_);
    shop->pMenuLayout_89c_ = 0;
    for (int i = 0; i < 2; i++)
        ((BGLayer*)((BGLayer_02020cb8 *) (shop->bgLayers_8a0_ + i * 32)))->Reset();
    for (int i = 0; i < 8; i++)
        InitTextWindow_0204c684(shop->textWindows_8e0_ + i * 0xe0);

    shop->ticks_fe0_     = 0;
    shop->cursorMoveFlags_fe4_     = 0;
    shop->unknown_fe8_     = 0;
#if defined(jpn)
    shop->loadTaskId_fec_     = 0;
#else
    shop->loadTaskId_fec_     = -1;
#endif
    shop->pCharacterData_ff4_     = 0;
    shop->pCursorTextId_ff8_     = 0;
    shop->cursorMarkWindowId_ffc_     = -1;
    shop->windowId_ffe_     = -1;
    shop->cursorTextIds_1000_[0] = -1;
    shop->cursorTextIds_1000_[1] = -1;
    shop->cursorTextIds_1000_[2] = -1;
    shop->cursorTextIds_1000_[3] = -1;
    shop->cursorTextIds_1000_[4] = -1;
    shop->cursorTextIds_1000_[5] = -1;
    shop->cursorTextIds_1000_[6] = -1;
    shop->cursorTextIds_1000_[7] = -1;
    shop->cursorTextIds_1000_[8] = -1;
    shop->cursorTextIds_1000_[9] = -1;
    shop->page_1014_    = 0;
    shop->pageCount_1016_    = 0;
    shop->unknown_1018_    = 0;
    for (int i = 0; i < 5; i++)
        shop->memberIndices_101c_[i] = -1;
    shop->memberCount_1030_    = 0;
    shop->unknown_1034_[0] = -1;
    shop->unknown_1034_[1] = -1;
    shop->unknown_1034_[2] = -1;
    shop->unknown_1034_[3] = -1;
    shop->quantity_103c_    = 1;
    shop->unknown_103d_    = 0;
    shop->state_103e_    = 0;
    shop->step_103f_    = 0;
    shop->messageStep_1040_    = 0;
    shop->fontLoadStep_1041_    = 0;
    shop->unknown_1042_    = 0;
    shop->memberIndex_1043_    = -1;
    shop->previousMemberIndex_1044_    = -1;
    shop->flags_1046_    = 0;
    shop->equippedItemId_1048_    = -1;
    shop->isQuantityLowered_104c_    = 0;
    shop->isQuantityRaised_104b_    = 0;
    shop->isForceClosed_104e_    = 0;
    shop->isPurchasePending_104f_    = 0;

    GameState *gameState = GameState::GetInstance();
    unsigned char ownPartyOrder[8];
    int ownPartyCount = GetOwnPartyOrder_02011494((char *) gameState, ownPartyOrder);
    for (int i = 0; i < ownPartyCount; i++)
        shop->memberIndices_101c_[i] = ownPartyOrder[i];
    shop->memberCount_1030_ = ownPartyCount;

    int memberSlot = 0;
    while (memberSlot < shop->memberCount_1030_) {
        GameObject *partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, shop->memberIndices_101c_[memberSlot]);
        if (partyMember) {
            Struct_ov003_02174114_2 *memberData = *(Struct_ov003_02174114_2 **) ((char *) partyMember + FIGHTER_OFF_02174114);
            bool isNPCCompanion         = memberData ? (memberData->npcCompanionKind_56b_0_ != 0) : false;
            if (isNPCCompanion) {
                int shiftIndex = memberSlot;
                while (shiftIndex < shop->memberCount_1030_) {
                    shop->memberIndices_101c_[shiftIndex] = shop->memberIndices_101c_[shiftIndex + 1];
                    shiftIndex++;
                    shop->memberIndices_101c_[shiftIndex] = -1;
                }
                shop->memberCount_1030_--;
            }
        }
        memberSlot++;
    }
}
