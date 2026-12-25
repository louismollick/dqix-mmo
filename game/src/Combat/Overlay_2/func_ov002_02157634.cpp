#include "Resource/ActionDataTables.h"
#include "GameState/GameState.h"
#include <globaldefs.h>
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif



struct Struct_ov002_02157634_5;
struct Struct_ov002_02157634_6 {
    char unknown_0_[0xc];
    unsigned short entryCount_c_;
};
struct Struct_ov002_02157634_7 {
    int unknown_0_;
    int unknown_4_;
    unsigned int unknown_8_0_ : 4;
    unsigned int subcategory_8_4_ : 5;
    unsigned int unknown_9_1_ : 23;
    int unknown_c_;
    int unknown_10_;
    short actionId_14_;
    short unknown_16_;
    short itemId_18_;
};
struct Struct_ov002_02157634_8 {
    char* pName_0_;
    int unknown_4_;
    unsigned int mpCost_8_0_ : 8;
    unsigned int unknown_9_0_ : 2;
    unsigned int usableContexts_9_2_ : 2;
    unsigned int unknown_9_4_ : 20;
    int unknown_c_;
    int unknown_10_;
    unsigned int unknown_14_0_ : 28;
    unsigned int targetScope_17_4_ : 4;
    unsigned int unknown_18_0_ : 5;
    unsigned int effect_18_5_ : 7;
    unsigned int unknown_19_4_ : 20;
};
struct Struct_ov002_02157634_9 {
    unsigned char isUsableInField_0_0_ : 1;
    unsigned char unknown_0_1_ : 7;
};
struct Struct_ov002_02157634_2 {
#if defined(jpn)
    char unknown_0_[0x750];
    char itemTable_7ec_[0xb4];
    char listAllocator_8a0_[0x127c];
#else
    char unknown1_0_[0x7ec];
    char itemTable_7ec_[0xb4];
    char listAllocator_8a0_[0x1318];
#endif
    int activeWindowId_1bb8_;
    int nextWindowId_1bbc_;
    int step_1bc0_;
    char unknown_1bc4_[0x24];
    short itemCursorIndex_1be8_;
    char unknown_1bea_[0x36];
    signed char holderIndex_1c20_;
    signed char targetIndex_1c21_;
    short itemId_1c22_;
    char unknown_1c24_[4];
    short messageId_1c28_;
    short secondMessageId_1c2a_;
    char unknown_1c2c_[2];
    unsigned char isYesNoQuestion_1c2e_;
#if defined(jpn)
    char unknown_1af7_[0x41];
#else
    char unknown_1c2f_[0x45];
#endif
    int waitTimeRemaining_1c74_;
    char unknown_1c78_[2];
    unsigned char isAwaitingReply_1c7a_;
    unsigned char replyStep_1c7b_;
    char unknown_1c7c_[7];
    unsigned char effect_1c83_;
    unsigned char targetScope_1c84_;
    struct Struct_ov002_02157634_9 itemUseFlags_1c85_;
    char unknown_1c86_[0x40];
    unsigned char isItemRequest_1cc6_;
    unsigned char isFieldActionRequest_1cc7_;
    char request_1cc8_[0x3c];
#if defined(jpn)
    char unknown_1bc8_[0x6dc];
#else
    char unknown_1d04_[0x770];
#endif
    struct Struct_ov002_02157634_6* pDestinationList_2474_;
    char unknown_2478_[0x10];
    short pendingMessageId_2488_;
    unsigned char hasPendingMessage_248a_;
};
struct Struct_ov002_02157634_3 {
    unsigned char result_0_[4];
    unsigned char isReplyPending_4_;
    unsigned char unknown_5_;
};
struct Struct_ov002_02157634_4 {
    short actionId_0_;
    signed char casterIndex_2_;
    unsigned char targetCount_3_;
    signed char targetIndices_4_[4];
    struct Struct_ov002_02157634_3 effectResults_8_[4];
    struct Struct_ov002_02157634_3 addedEffectResults_20_[4];
    int isClosingMenu_38_;
};

extern "C" struct Struct_ov002_02157634_7* FindItemData_020dedd0(struct Struct_ov002_02157634_5* itemTable, int itemId);
extern "C" void* FindActionData_02079e2c(char* actionTables, int actionId);
extern "C" int func_0201b868(void* arg0, int arg1);
extern "C" void QueueStarflightBoardingTask_ov017_021a6b9c(void* gameResources, int isSkyDestination);
extern "C" void SetFlag_0206df6c(void* flagManager, unsigned char* flags, int flagIndex, int isSet);
extern "C" unsigned char GetOwnPartyLeaderObjectIndex_020100b0(GameState* gameState);
extern "C" void* GetParty_02010828(GameState* gameState);
extern "C" unsigned char GetPartyOrder_020114ec(char* gameState, void* outPartyOrder);
extern "C" void InitFieldActionRequest_ov002_02157ce0(char* request);
extern "C" void func_020a8170(struct Struct_ov002_02157634_6* arg0);
extern "C" void* __clear(void* arg0, int arg1);
extern "C" void* memcpy(void* arg0, const void* arg1, unsigned int arg2);
extern "C" void* func_0202ae18(void);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" unsigned char* func_0205ec34(void);
extern "C" void func_020a818c(void* arg0, void* arg1);
extern "C" void func_020a8304(void* arg0);
extern "C" int StartEvac_ov017_021ab860(signed char userObjectIndex, int isWholeParty);
extern "C" void func_ov016_0218b5c0(int arg0, int arg1);
extern "C" void ResetActionContext_ov002_021536e0(void* actionContext);
extern "C" int ApplyFieldActionEffects_ov002_021536ec(void* actionContext, void* request, int arg2);
extern "C" void RemoveItemFromHolder_ov002_0215a7b4(char* menu, int holderIndex, int itemId, int heldItemIndex, unsigned char isConsumableOnly);
extern "C" void func_ov002_0216c42c(void* arg0, void* arg1, void* arg2);
extern "C" void BuildItemUseMessage_ov002_02159900(char* menu, char* request, int isEffectApplied);

#if defined(jpn)
enum { Enum_ov002_02157634_6 = 7, Enum_ov002_02157634_7 = 8, Enum_ov002_02157634_20 = 0x15, Enum_ov002_02157634_38 = 0x29, Enum_ov002_02157634_43 = 0x2e };
#else
enum { Enum_ov002_02157634_6 = 6, Enum_ov002_02157634_7 = 7, Enum_ov002_02157634_20 = 0x14, Enum_ov002_02157634_38 = 0x26, Enum_ov002_02157634_43 = 0x2b };
#endif

// USA: UseFieldItem_ov002_02157634
extern "C" ARM void UseFieldItem_ov002_02157634(struct Struct_ov002_02157634_2* menu) {
    struct Struct_ov002_02157634_4 request;
    unsigned char partyOrder[4];
    void* actionContext;
    struct Struct_ov002_02157634_7* item = FindItemData_020dedd0((struct Struct_ov002_02157634_5*)menu->itemTable_7ec_, menu->itemId_1c22_);
    if (item == 0) {
        return;
    }
    GameState* gameState = GameState::GetInstance();
    menu->nextWindowId_1bbc_ = menu->activeWindowId_1bb8_;
    menu->step_1bc0_ = 0;
    int isTargetChosen = 0;
    int openedWindowId = Enum_ov002_02157634_38;
    if (menu->activeWindowId_1bb8_ == Enum_ov002_02157634_6) {
        void* wireless = func_0202ae18();
        unsigned short* zone = (unsigned short*)GetZone3D_02012fe4();
        unsigned short zoneId = *zone;
        switch (item->itemId_18_) {
        case 0x5612:
            if (IsLocalWirelessGuest_0202c540(wireless) != 0) {
                menu->messageId_1c28_ = 0x797c;
                menu->secondMessageId_1c2a_ = -1;
                menu->activeWindowId_1bb8_ = Enum_ov002_02157634_38;
                menu->nextWindowId_1bbc_ = 5;
                menu->isYesNoQuestion_1c2e_ = 1;
                return;
            }
            break;
        case 0x56f0:
            if (IsNotLocalWirelessGuest_0202c508(wireless) != 0) {
                if (func_0201b868(zone, zoneId) != 0) {
                    QueueStarflightBoardingTask_ov017_021a6b9c(GetGameResources(), 1);
                    menu->messageId_1c28_ = 0x7530;
                    menu->secondMessageId_1c2a_ = -1;
                    menu->nextWindowId_1bbc_ = Enum_ov002_02157634_43;
                    openedWindowId = Enum_ov002_02157634_38;
                } else {
                    menu->messageId_1c28_ = 0x7530;
                    menu->secondMessageId_1c2a_ = -1;
                    menu->nextWindowId_1bbc_ = 5;
                    menu->pendingMessageId_2488_ = 0x7531;
                    menu->hasPendingMessage_248a_ = 1;
                }
            } else {
                menu->messageId_1c28_ = 0x7533;
                menu->secondMessageId_1c2a_ = -1;
                menu->nextWindowId_1bbc_ = 5;
                menu->pendingMessageId_2488_ = 0x7534;
                menu->hasPendingMessage_248a_ = 1;
            }
            menu->activeWindowId_1bb8_ = openedWindowId;
            {
                unsigned char* flagManager = func_0205ec34();
                SetFlag_0206df6c(flagManager, flagManager + 0x8c, 0x1141, 1);
            }
            return;
        case 0x5603:
            ((SafeAllocator*)menu->listAllocator_8a0_)->Reset();
            menu->pDestinationList_2474_ = (struct Struct_ov002_02157634_6*)((SafeAllocator*)menu->listAllocator_8a0_)->Allocate(0x10);
            func_020a8170(menu->pDestinationList_2474_);
            func_020a818c(menu->pDestinationList_2474_, menu->listAllocator_8a0_);
            func_020a8304(menu->pDestinationList_2474_);
            if (menu->pDestinationList_2474_->entryCount_c_ == 0) {
                menu->secondMessageId_1c2a_ = 0x7936;
                menu->secondMessageId_1c2a_ = -1;
                menu->pendingMessageId_2488_ = 0x7919;
                menu->hasPendingMessage_248a_ = 1;
                menu->activeWindowId_1bb8_ = Enum_ov002_02157634_38;
                menu->nextWindowId_1bbc_ = 5;
                ((SafeAllocator*)menu->listAllocator_8a0_)->Reset();
                menu->pDestinationList_2474_ = 0;
            } else {
                menu->activeWindowId_1bb8_ = Enum_ov002_02157634_20;
                menu->step_1bc0_ = 0;
            }
            return;
        case 0x56f1:
            menu->messageId_1c28_ = 0x792c;
            menu->secondMessageId_1c2a_ = -1;
            menu->activeWindowId_1bb8_ = Enum_ov002_02157634_38;
            menu->nextWindowId_1bbc_ = 5;
            {
                unsigned int evacResult = StartEvac_ov017_021ab860(menu->holderIndex_1c20_, 1);
                if (evacResult <= 1) {
                    menu->messageId_1c28_ = 0x7936;
                    menu->hasPendingMessage_248a_ = 1;
                    menu->pendingMessageId_2488_ = 0x7919;
                } else if (evacResult == 3) {
                    menu->hasPendingMessage_248a_ = 0;
                    menu->pendingMessageId_2488_ = -1;
                    menu->nextWindowId_1bbc_ = Enum_ov002_02157634_43;
                    RemoveItemFromHolder_ov002_0215a7b4((char*)menu, menu->holderIndex_1c20_, menu->itemId_1c22_, menu->itemCursorIndex_1be8_, 1);
                }
            }
            return;
        }
        {
            ActionTables_02108e10* actionTables = GetActionTables_020797dc();
            int actionId = item->actionId_14_;
            if (item->subcategory_8_4_ == 0x1f) {
                actionId = 0xfc;
            }
            struct Struct_ov002_02157634_8* actionData = (struct Struct_ov002_02157634_8*)FindActionData_02079e2c((char*)actionTables, actionId);
            if (actionData != 0) {
                if (actionData->usableContexts_9_2_ & 1) {
                    menu->itemUseFlags_1c85_.isUsableInField_0_0_ = 1;
                }
                menu->effect_1c83_ = actionData->effect_18_5_;
                menu->targetScope_1c84_ = actionData->targetScope_17_4_;
            }
        }
        if (menu->targetScope_1c84_ == 2 || menu->targetScope_1c84_ == 7) {
            openedWindowId = Enum_ov002_02157634_7;
        } else {
            menu->targetIndex_1c21_ = GetOwnPartyLeaderObjectIndex_020100b0(gameState);
            isTargetChosen = 1;
        }
    } else if (menu->activeWindowId_1bb8_ == Enum_ov002_02157634_7) {
        isTargetChosen = 1;
    }
    if (isTargetChosen) {
        int useResult = 0;
        signed char casterIndex = menu->holderIndex_1c20_;
        signed char targetIndex = menu->targetIndex_1c21_;
        int isHeldByMember;
        if (casterIndex >= 0 && casterIndex <= 3) {
            isHeldByMember = 1;
        } else {
            isHeldByMember = 0;
        }
        if (!isHeldByMember) {
            casterIndex = GetOwnPartyLeaderObjectIndex_020100b0(gameState);
        }
        ActionTables_02108e10* actionTables = GetActionTables_020797dc();
        GetParty_02010828(gameState);
        InitFieldActionRequest_ov002_02157ce0((char*)&request);
        InitFieldActionRequest_ov002_02157ce0((char*)&request);
        if (menu->itemUseFlags_1c85_.isUsableInField_0_0_) {
            int actionId = item->actionId_14_;
            if (item->subcategory_8_4_ == 0x1f) {
                actionId = 0xfc;
            }
            request.actionId_0_ = actionId;
            request.casterIndex_2_ = casterIndex;
            request.targetCount_3_ = 1;
            request.targetIndices_4_[0] = targetIndex;
            struct Struct_ov002_02157634_8* actionData = (struct Struct_ov002_02157634_8*)FindActionData_02079e2c((char*)actionTables, actionId);
            if (actionData != 0) {
                func_ov016_0218b5c0(0, -1);
                if (actionData->targetScope_17_4_ == 3) {
                    __clear(partyOrder, 4);
                    request.targetCount_3_ = GetPartyOrder_020114ec((char*)gameState, partyOrder);
                    for (int i = 0; i < request.targetCount_3_; i++) {
                        request.targetIndices_4_[i] = partyOrder[i];
                    }
                }
                ResetActionContext_ov002_021536e0(&actionContext);
                actionContext = actionTables;
                useResult = ApplyFieldActionEffects_ov002_021536ec(&actionContext, &request, 0);
            }
            int hasTargetOutsideParty = 0;
            struct Struct_ov002_02157634_3* effectResults = request.effectResults_8_;
            struct Struct_ov002_02157634_3* addedEffectResults = request.addedEffectResults_20_;
            int i;
            for (i = 0; i < request.targetCount_3_; i++) {
                struct Struct_ov002_02157634_3* effectResult = &effectResults[i];
                struct Struct_ov002_02157634_3* addedEffectResult;
                if (effectResult->isReplyPending_4_ != 0 || (addedEffectResult = &addedEffectResults[i])->isReplyPending_4_ != 0) {
                    hasTargetOutsideParty = 1;
                    break;
                }
            }
            if (hasTargetOutsideParty) {
                func_ov002_0216c42c(menu, &request, actionData);
                menu->isItemRequest_1cc6_ = 1;
                menu->isFieldActionRequest_1cc7_ = 0;
                InitFieldActionRequest_ov002_02157ce0(menu->request_1cc8_);
                memcpy(menu->request_1cc8_, &request, 0x3c);
                menu->messageId_1c28_ = -1;
                menu->secondMessageId_1c2a_ = -1;
                menu->activeWindowId_1bb8_ = Enum_ov002_02157634_38;
                menu->nextWindowId_1bbc_ = Enum_ov002_02157634_38;
                menu->pendingMessageId_2488_ = -1;
                menu->hasPendingMessage_248a_ = 0;
                menu->isAwaitingReply_1c7a_ = 1;
                menu->replyStep_1c7b_ = 0x14;
                menu->waitTimeRemaining_1c74_ = 0x1e;
                menu->step_1bc0_ = 0;
                return;
            }
            if (useResult != 0) {
                RemoveItemFromHolder_ov002_0215a7b4((char*)menu, menu->holderIndex_1c20_, menu->itemId_1c22_, menu->itemCursorIndex_1be8_, 1);
            }
        }
        BuildItemUseMessage_ov002_02159900((char*)menu, (char*)&request, useResult);
        if (request.isClosingMenu_38_ != 0) {
            menu->activeWindowId_1bb8_ = Enum_ov002_02157634_38;
            menu->nextWindowId_1bbc_ = Enum_ov002_02157634_43;
            return;
        }
        menu->activeWindowId_1bb8_ = Enum_ov002_02157634_38;
        menu->nextWindowId_1bbc_ = 5;
    }
    menu->activeWindowId_1bb8_ = openedWindowId;
}
