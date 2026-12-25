#include <globaldefs.h>
#include "Resource/ActionDataTables.h"
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Resource/GameResources.h"

extern "C" int IsPartyMemberReachable_020dc920(int memberIndex, int isWirelessStatusChecked, int isPairedZoneAllowed, int isBenediction);
extern "C" int AddEquipmentToBag_0207c378(void* bag, int itemId, int count, int category);
extern "C" void SetEquippedItem_02052d7c(void* gameObject, int slot, short itemId);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(int memberIndex, int updateDeathState, int recalculateStats, int redrawPanels);
extern "C" void SendPartyMemberEquippedItems_ov017_021c3fb4(int memberIndex, int requestModelLoad);
extern "C" void SendPartyMemberBodyAppearance_ov017_021c4418(int memberIndex, int recipientIndex);
extern "C" void QueuePartyMemberModelLoad_ov017_0218f5a4(void* gameResources, int memberIndex, int isForced, int useAlternateAnimationPackage, int isFullReload);

extern "C" int GetProtagonistObjectIndex_020100a8(GameState*);
extern "C" void* GetParty_02010828(GameState*);
extern "C" void* GetMessageWindow_020421a0();
extern "C" int IsPerformingGesture_020535c8(signed char*);
extern "C" int IsQueueEmpty_02046b08(void**);
extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState*, int);
extern "C" int ClearStatusFlags_02048418(unsigned char*, unsigned short);
extern "C" void func_ov017_021d27a0(int, int, int);
extern "C" void* FindActionData_02079e2c(char*, int);
struct PartyMember_02048350_2;
extern "C" int SpendMP_02048350(struct PartyMember_02048350_2*, int);

extern "C" void func_ov017_021a5a68();
typedef void (*Type_ov017_021d27e4)(int tag, int first, int second);
typedef void (*Type_ov017_021d27e4_2)(void* obj, int arg);

#if defined(jpn)
enum { Enum_ov017_021d27e4_2456 = 0x868, Enum_ov017_021d27e4_336 = 0x144 };
#else
enum { Enum_ov017_021d27e4_2456 = 0x998, Enum_ov017_021d27e4_336 = 0x150 };
#endif

struct Struct_ov017_021d27e4 {
    char unknown_0_[8];
    unsigned int category_8_0_ : 4;
    unsigned int unknown_8_4_ : 14;
    unsigned int isCursed_a_2_ : 1;
    unsigned int unknown_a_3_ : 13;
    char unknown_c_[0xc];
    short itemId_18_;
    unsigned char unknown_1a_[6];
};

struct Struct_ov017_021d27e4_2 {
    unsigned char unknown_0_;
    char unknown_1_[3];
    unsigned char messageKind_4_;
    signed char casterIndex_5_;
    signed char targetIndex_6_;
};

struct Struct_ov017_021d27e4_3 {
    char unknown_0_[8];
    unsigned int mpCost_8_0_ : 8;
};

struct Struct_ov017_021d6d0c {
    signed char equipmentSlots_0_[11];
};

#if defined(jpn)
extern Struct_ov017_021d6d0c gPartSlotEquipmentSlots_ov017_jpn_021d7154;
#else
extern Struct_ov017_021d6d0c gPartSlotEquipmentSlots_ov017_021d6d0c;
#endif

// USA: HandleBenedictionPacket_ov017_021d27e4
extern "C" ARM void HandleBenedictionPacket_ov017_021d27e4(void* senderIndex, Struct_ov017_021d27e4_2* packet, GameState* gameState, GameResources* gameResources) {
    GetProtagonistObjectIndex_020100a8(gameState);
    unsigned char* party = static_cast<unsigned char*>(GetParty_02010828(gameState));
    signed char casterIndex = packet->casterIndex_5_;
    signed char targetIndex = packet->targetIndex_6_;
    unsigned char* memberObjectIndices = party + 0xf78;
    int isCasterInParty = 0;
    int isTargetInParty = 0;
    int memberCount = party[0xf7c];
    int i;
    for (i = 0; i < memberCount; i++) {
        unsigned char memberIndex = memberObjectIndices[i];
        if (memberIndex == casterIndex) isCasterInParty = 1;
        if (memberIndex == targetIndex) isTargetInParty = 1;
    }

    switch (packet->messageKind_4_) {
    case 1: {
        if (!isTargetInParty) return;
        int isAllowed = 1;
        if ((*reinterpret_cast<int*>(static_cast<char*>(GetMessageWindow_020421a0()) + Enum_ov017_021d27e4_2456)) != 0) isAllowed = 0;
        if (IsPerformingGesture_020535c8((signed char*)gameState->GetUnknownGameObject()) != 0) isAllowed = 0;
        if (IsQueueEmpty_02046b08(static_cast<void**>(gameResources->unknown_ptr_array_36fc[0])) == 0) isAllowed = 0;
        if (IsPartyMemberReachable_020dc920((unsigned char)casterIndex, 1, 1, 0) == 0) isAllowed = 0;
        if (isAllowed) {
            int isCursed = 0;
            GameObject* target = GetPartyMemberBaseByIndex_0200ff1c(gameState, targetIndex);
            if (target != NULL) {
                if (**(unsigned int**)((char*)target + 0x130) & 4) isCursed = 1;
            }
            if (isCursed) {
                party = static_cast<unsigned char*>(GetParty_02010828(gameState));
#if defined(jpn)
                Struct_ov017_021d6d0c equipmentSlots = gPartSlotEquipmentSlots_ov017_jpn_021d7154;
#else
                Struct_ov017_021d6d0c equipmentSlots = gPartSlotEquipmentSlots_ov017_021d6d0c;
#endif
                int hasReturnedItem = 0;
                for (int j = 0; j < 11; j++) {
                    if (j == 2 || j == 3 || j == 4) continue;
                    Struct_ov017_021d27e4* equipment = reinterpret_cast<Struct_ov017_021d27e4*>(*reinterpret_cast<char**>(reinterpret_cast<char*>(target) + Enum_ov017_021d27e4_336) + 0x194) + (unsigned char)j;
                    if (equipment != NULL && equipment->isCursed_a_2_) {
                        AddEquipmentToBag_0207c378((char*)party + 0x1d4, equipment->itemId_18_, 1, equipment->category_8_0_);
                        SetEquippedItem_02052d7c(target, equipmentSlots.equipmentSlots_0_[j], -1);
                        hasReturnedItem = 1;
                    }
                }
                if (hasReturnedItem) {
                    ClearStatusFlags_02048418((unsigned char*)target, 4);
                    QueuePartyMemberStatusPacket_ov017_021c9e00(targetIndex, 0, 0, 1);
                    SendPartyMemberEquippedItems_ov017_021c3fb4(targetIndex, 1);
                    SendPartyMemberBodyAppearance_ov017_021c4418(targetIndex, -1);
                    GameResources* fetchedGameResources = GetGameResources();
                    BackgroundLoader::GetInstance();
                    QueuePartyMemberModelLoad_ov017_0218f5a4(fetchedGameResources, targetIndex, 1, 0, 0);
                    ((Type_ov017_021d27e4)func_ov017_021d27a0)(2, casterIndex, targetIndex);
                    return;
                }
            }
        }
        ((Type_ov017_021d27e4)func_ov017_021d27a0)(3, casterIndex, targetIndex);
        return;
    }
    case 2: {
        if (!isCasterInParty) return;
        Struct_ov017_021d27e4_3* actionData = (Struct_ov017_021d27e4_3*)FindActionData_02079e2c((char*)GetActionTables_020797dc(), 0xd1);
        if (actionData != NULL) {
            GameObject* caster = GetPartyMemberBaseByIndex_0200ff1c(gameState, casterIndex);
            if (caster != NULL) {
                SpendMP_02048350((struct PartyMember_02048350_2*)caster, actionData->mpCost_8_0_);
                QueuePartyMemberStatusPacket_ov017_021c9e00(casterIndex, 0, 0, 1);
            }
        }
        ((Type_ov017_021d27e4_2)func_ov017_021a5a68)(gameResources->unknown_ptr_array_371c[0], 0xb);
        return;
    }
    case 3:
        if (!isCasterInParty) return;
        ((Type_ov017_021d27e4_2)func_ov017_021a5a68)(gameResources->unknown_ptr_array_371c[0], 0xc);
        return;
    }
}
