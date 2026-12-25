#include "Resource/ActionDataTables.h"
#include <globaldefs.h>
#include "std_library_functions.h"
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"

extern "C" void* GetBattleScene_ov000_02160130();
extern "C" void* GetCurrentBattleAction_ov000_02160f20(void* battleScene);
struct BattleAction_ov000_0215440c_2;
extern "C" void* GetActionActor_ov000_02160094(BattleAction_ov000_0215440c_2*, int);
struct BattleAction_ov000_0215440c;
extern "C" void* GetActionTarget_ov000_021600f8(BattleAction_ov000_0215440c*, int);
struct GameState;
extern "C" void* GetEnemyByIndex_0200fea4(GameState*, int);
extern "C" void LoadExtraSoundSet_0205ebc0(void* manager, int soundSetToLoad, int soundSet);
extern "C" void StopSoundEffect_0205eabc(void* manager, void* handle, int fadeDuration);
extern "C" void* FindActionData_02079e2c(char*, int);
extern "C" int func_ov025_021eb42c(void* arg0, short arg1, short arg2);
extern "C" int func_ov025_021eb148(void*, short, int, unsigned char);
extern "C" void* GetLatestTargetCombatantIndex_ov000_0215ffa0(void* entry);
extern "C" void* GetTargetResult_ov000_0215fff4(void* target, int index, int listIndex);
extern "C" int HasActionResultFlag_ov000_0215fd90(void* result, int flagIndex);
extern "C" void func_ov025_021ed124(unsigned char* arg0);
extern "C" void ClearResultDisplays_ov025_021ebab4(char* resultDisplays);
extern "C" void SetBattleMessageQueueStrings_ov025_021ed31c(char*, int);
extern "C" void SetBattleMessageQueueItemName_ov025_021ed324(void* messageQueue, const char* itemName);
extern "C" void SetBattleMessageQueueAction_ov025_021ed314(char*, int);
struct Struct_ov000_0216fe48;
extern "C" void func_ov000_0216fe48(Struct_ov000_0216fe48*);
struct Struct_ov000_0216fd0c;
extern "C" void func_ov000_0216fd0c(Struct_ov000_0216fd0c*);
#if defined(jpn)
struct SafeAllocator;
extern int data_ov025_021efb88;
#else
#endif
extern "C" void* GetBattleUI_ov000_02160f08(void* battleScene);
extern "C" short* FindPartyMemberPanel_ov025_021dafd0(char*, int);
extern "C" void func_ov025_021ded50(void* arg0, void* arg1);

extern int data_ov025_021ef990;
extern int data_ov025_021ef9a4;
extern int data_ov025_021ef9c0;
extern int gSoundEffectManager_02108760;
extern int data_ov025_021ef9a8[6];
extern int data_ov025_021ef8b4;
extern int data_ov025_021ef8ca;

static inline int inline_ov000_0215f57c(int arg0) {
    return arg0 >= 0xc0 && arg0 <= 0xc7;
}

#if defined(jpn)
enum { Enum_ov025_021e8d20_20 = 0x8 };
#else
enum { Enum_ov025_021e8d20_20 = 0x14 };
#endif

struct Struct_ov000_021700dc {
    unsigned short unknown_0_;
    short unknown_2_;
    short unknown_4_;
    short unknown_6_;
    char unknown_8_;
    unsigned char targetCount_9_;
    char unknown_a_[2];
    unsigned char unknown_c_0_ : 1;
    unsigned char unknown_c_1_ : 1;
    unsigned char unknown_c_2_ : 1;
    unsigned char unknown_c_3_ : 1;
    unsigned char unknown_c_4_ : 1;
    unsigned char unknown_c_5_ : 1;
    char unknown_d_[3];
    struct Struct_ov000_0215b278* unknown_10_;
};

struct Struct_ov000_0215b278 {
    char unknown_0_[0x20];
    unsigned short combatantIndex_20_;
    char unknown_22_[10];
    unsigned char unknown_2c_;
    char unknown_2d_[3];
    struct Struct_ov000_0215b278* pNext_30_;
};

struct Entry {
    char unknown_0_[0x14];
    unsigned int unknown_14_;
    unsigned int unknown_18_;
    unsigned int unknown_1c_;
    unsigned int unknown_20_0_ : 10;
};

struct Struct_ov014_02185c90_4 {
    short unknown_0_;
    short actionId_2_;
    short messageId_4_;
};

struct Struct_ov000_0215ab88 {
    char unknown_0_[2];
    short monsterId_2_;
    char unknown_4_[0x134];
    char* pCurrentStats_138_;
    char unknown_13c_[Enum_ov025_021e8d20_20];
    char* pPartyMemberData_150_;
};

// USA: StartBACTEntry_ov025_021e8d20
extern "C" ARM void StartBACTEntry_ov025_021e8d20(char* bactResources, char* entry) {
    char* shiftedTargetBytes;
    int isPreviousTargetParty;
    int listIndex;
    void* gameState = GameState::GetInstance();
    ActionTables_02108e10* actionTables = GetActionTables_020797dc();
    void* battleScene = GetBattleScene_ov000_02160130();
    Struct_ov000_021700dc* action = (Struct_ov000_021700dc*)GetCurrentBattleAction_ov000_02160f20(battleScene);
    *(char**)bactResources = entry;
    *(int*)(bactResources + 4) = *(int*)(entry + 8);
    int isEnemyInvolved = 0;
    data_ov025_021ef9a4 = 0;
    data_ov025_021ef990 = 0;
    data_ov025_021ef9c0 = 0;
    *(int*)(bactResources + 0x1c4) = 0;
    *(int*)(bactResources + 0x1d8) = 0;
    *(short*)(bactResources + 0x21c) = 1;
    *(short*)(bactResources + 0x21e) = 0;
    *(short*)(bactResources + 0x220) = 0x1e;
    *(short*)(bactResources + 0x222) = -1;
    bactResources[0x5ca] = 0;
    bactResources[0x5cb] = 0;
    bactResources[0x5cc] = 0;
    bactResources[0x5d0] = 0;
    bactResources[0x5d1] = 0;
    *(int*)(bactResources + 0x5e4) = 0;
    Struct_ov000_0215b278* actor = (Struct_ov000_0215b278*)GetActionActor_ov000_02160094((BattleAction_ov000_0215440c_2*)action, 0);
    if (actor != 0) {
        if (inline_ov000_0215f57c(actor->combatantIndex_20_)) {
            isEnemyInvolved = 1;
            void* actorObject = ((GameState*)gameState)->GetGameObjectByIndex(actor->combatantIndex_20_);
            if (actorObject != 0) {
                int soundSetToLoad = ((Object3D*)actorObject)->GetField78();
                int soundSet = ((Object3D*)actorObject)->GetField7a();
                LoadExtraSoundSet_0205ebc0(&gSoundEffectManager_02108760, soundSetToLoad, soundSet);
            }
        }
    }
    if (action->unknown_0_ == 1 || action->unknown_0_ == 2) {
        *(int*)(bactResources + 0x224) = 1;
    } else {
        *(int*)(bactResources + 0x224) = 0;
    }
    Entry* actionData = (Entry*)FindActionData_02079e2c((char*)actionTables, (short)action->unknown_0_);
    *(Entry**)(bactResources + 8) = actionData;
    if ((actionData != 0 && ((actionData->unknown_18_ << 16) >> 28) == 2) || action->unknown_0_ == 0x1f8 || action->unknown_0_ == 0x392) {
        int isPartyActor = 0;
        GetActionActor_ov000_02160094((BattleAction_ov000_0215440c_2*)action, isPartyActor);
        Struct_ov000_0215b278* actor = (Struct_ov000_0215b278*)GetActionActor_ov000_02160094((BattleAction_ov000_0215440c_2*)action, isPartyActor);
        if (actor->combatantIndex_20_ <= 3) isPartyActor = 1;
        if (isPartyActor != 0) {
            func_ov025_021eb42c(bactResources, 4, 0x14);
            *(int*)(bactResources + 0x1c4) |= 2;
        } else {
            func_ov025_021eb42c(bactResources, 4, 0x6f);
        }
    }
    for (int i = 0; i < action->targetCount_9_; i++) {
        char* target = (char*)GetActionTarget_ov000_021600f8((BattleAction_ov000_0215440c*)action, i);
        if (target == 0) continue;
        unsigned char* redirectKinds = (unsigned char*)target + 0x14;
        int j = 1;
        for (; j < (unsigned char)target[0x17]; j++) {
            int redirectKind = redirectKinds[j];
            if (redirectKind == 3) {
                unsigned short previousTargetIndex = *(unsigned short*)(target + (j - 1) * 2 + 0xe);
                int isPreviousTargetParty = previousTargetIndex <= 3 ? 1 : 0;
                if (isPreviousTargetParty == 0) {
                    Struct_ov000_0215ab88* enemy = (Struct_ov000_0215ab88*)GetEnemyByIndex_0200fea4((GameState*)gameState, previousTargetIndex);
                    if (enemy != 0 && enemy->monsterId_2_ == 0xf4) {
                        func_ov025_021eb148(bactResources, 0x1a, 0xcfe5, 1);
                    }
                    isEnemyInvolved = 1;
                } else {
                    func_ov025_021eb42c(bactResources, 0x22, 1);
                }
            } else if (redirectKind == 2) {
                func_ov025_021eb148(bactResources, 0x20, 0x2c6, 3);
            } else if (!(redirectKind != 5 && redirectKind != 4)) {
                short previousTargetIndex = *(short*)(target + (j - 1) * 2 + 0xe);
                isPreviousTargetParty = 0;
                if (previousTargetIndex >= 0) isPreviousTargetParty = previousTargetIndex <= 3;
                if (isPreviousTargetParty == 0) isEnemyInvolved = 1;
                func_ov025_021eb148(bactResources, 0x23, 0x4d8, 3);
            }
        }
        {
            void* combatantIndex = GetLatestTargetCombatantIndex_ov000_0215ffa0(target);
            Struct_ov000_0215ab88* combatant = (Struct_ov000_0215ab88*)((GameState*)gameState)->GetCombatantByIndex((int)combatantIndex);
            if (combatant != 0 && (*(unsigned int*)(combatant->pCurrentStats_138_ + 0x18) & 0x20)) {
                func_ov025_021eb148(bactResources, 0x1f, 0xb2c, 3);
                *(short*)(bactResources + 0x21c) = 0x1f;
            }
        }
        for (int j = 0; j < 3; j++) {
            listIndex = (unsigned char)j;
            int k = 0;
            shiftedTargetBytes = target + j;
            for (; k < (unsigned char)shiftedTargetBytes[0x18]; k++) {
                void* result = GetTargetResult_ov000_0215fff4(target, k, listIndex);
                if (result != 0 && result != 0) {
                    if (HasActionResultFlag_ov000_0215fd90(result, 0xd)) {
                        func_ov025_021eb42c(bactResources, 0x1b, 0x3c);
                    }
                    if (HasActionResultFlag_ov000_0215fd90(result, 0xc)) {
                        func_ov025_021eb148(bactResources, 0x19, 0x38e, 2);
                    } else if (HasActionResultFlag_ov000_0215fd90(result, 6) == 0) {
                        StopSoundEffect_0205eabc(&gSoundEffectManager_02108760, 0, 0);
                        if (((unsigned char*)result)[0x1c] != 0 && isEnemyInvolved != 0) {
                            unsigned int actionId = action->unknown_0_;
                            if (actionId == 0xf4 || actionId == 0xf5 || actionId == 0x48 || actionId == 0x70) {
                                func_ov025_021eb42c(bactResources, 0x24, 0xb);
                            }
                        }
                    }
                }
            }
        }
    }
    memset(bactResources + 0x1c8, 0, 0x10);
    data_ov025_021ef9a8[0] = 0;
    data_ov025_021ef9a8[1] = -1;
    data_ov025_021ef9a8[2] = 0;
    data_ov025_021ef9a8[3] = 0;
    data_ov025_021ef9a8[4] = 0;
    data_ov025_021ef9a8[5] = 0;
    func_ov025_021ed124((unsigned char*)(bactResources + 0x5e8));
    ClearResultDisplays_ov025_021ebab4(bactResources + 0x22c);
    *(char**)(bactResources + 0x538) = bactResources + 0x5e8;
    *(int*)(bactResources + 0x540) = 0;
    *(int*)(bactResources + 0x544) = 0;
    *(int*)(bactResources + 0x548) = 0;
    *(int*)(bactResources + 0x54c) = 0;
    *(int*)(bactResources + 0x550) = 0;
    *(short*)(bactResources + 0x554) = -1;
    *(short*)(bactResources + 0x556) = -1;
    *(int*)(bactResources + 0x558) = 0;
    *(short*)(bactResources + 0x55c) = -1;
    *(short*)(bactResources + 0x55e) = -1;
    *(int*)(bactResources + 0x560) = 0;
    *(short*)(bactResources + 0x564) = 0;
    *(short*)(bactResources + 0x566) = 0;
    *(short*)(bactResources + 0x568) = 0;
    *(short*)(bactResources + 0x56c) = 0;
    *(short*)(bactResources + 0x56a) = 0;
    *(short*)(bactResources + 0x572) = 0;
    *(short*)(bactResources + 0x570) = 0;
    *(short*)(bactResources + 0x56e) = 0;
    bactResources[0x574] = 0;
    bactResources[0x575] = 0;
    bactResources[0x578] = 0;
    actionData = (Entry*)FindActionData_02079e2c((char*)actionTables, (short)action->unknown_0_);
    if (actionData != 0) {
        unsigned int targetScope = actionData->unknown_14_ >> 28;
        if (!(targetScope != 3 && targetScope != 4)) {
            if (((actionData->unknown_18_ << 20) >> 25) == 1) bactResources[0x53d] = 1;
        }
    }
    if (action->unknown_0_ == 1 && actor != 0) {
        Struct_ov000_0215ab88* partyMember = (Struct_ov000_0215ab88*)(void*)GetPartyMemberBaseByIndex_0200ff1c((GameState*)gameState, actor->combatantIndex_20_);
        if (partyMember != 0) {
            char* weaponItemData = partyMember->pPartyMemberData_150_ + 0x294;
            if (weaponItemData != 0) {
                unsigned int weaponType = (*(unsigned int*)(weaponItemData + 8) << 23) >> 27;
                if (weaponType == 4 || weaponType == 10) bactResources[0x53d] = 1;
            }
        }
    }
    if ((action->unknown_c_1_ && action->unknown_c_2_) || (action->unknown_c_4_ && action->unknown_c_5_)) {
        bactResources[0x5d0] = 1;
    }
    SetBattleMessageQueueStrings_ov025_021ed31c(bactResources + 0x5e8, (int)(bactResources + 0x798));
    SetBattleMessageQueueItemName_ov025_021ed324(bactResources + 0x5e8, 0);
    SetBattleMessageQueueAction_ov025_021ed314(bactResources + 0x5e8, (int)action);
    func_ov000_0216fe48((Struct_ov000_0216fe48*)(bactResources + 0x798));
    func_ov000_0216fd0c((Struct_ov000_0216fd0c*)(bactResources + 0x798));
    bactResources[0x87c] = 0;
    *(int*)(bactResources + 0x880) = -1;
    void* backgroundLoader = BackgroundLoader::GetInstance();
    int itemId = 0;
    Struct_ov000_0215b278* actorForItem = (Struct_ov000_0215b278*)GetActionActor_ov000_02160094((BattleAction_ov000_0215440c_2*)action, 0);
    void* battleUI = GetBattleUI_ov000_02160f08(battleScene);
    short* panel = 0;
    if (actorForItem != 0) panel = FindPartyMemberPanel_ov025_021dafd0((char*)battleUI, actorForItem->combatantIndex_20_);
    if (panel != 0) itemId = panel[0x2c / 2];
    if (action->unknown_4_ != 0) itemId = action->unknown_4_;
    if (itemId > 0) {
        if (itemId == *(int*)(bactResources + 0x884)) {
            SetBattleMessageQueueItemName_ov025_021ed324(bactResources + 0x5e8, bactResources + 0x83c);
#if !defined(jpn)
            *(short*)(bactResources + 0x794) = itemId;
#endif
            bactResources[0x87c] = 1;
        } else {
            *(int*)(bactResources + 0x884) = itemId;
#if defined(jpn)
            *(int*)(bactResources + 0x880) = ((BackgroundLoader*)backgroundLoader)->QueueLoadFile((const char*)&data_ov025_021efb88, (SafeAllocator*)0);
#else
            *(int*)(bactResources + 0x880) = ((BackgroundLoader*)backgroundLoader)->QueueLoadFileInGP2((const char*)&data_ov025_021ef8b4, (const char*)&data_ov025_021ef8ca, (SafeAllocator*)0);
#endif
            if (*(int*)(bactResources + 0x880) < 0) bactResources[0x87c] = 1;
        }
    } else {
        *(int*)(bactResources + 0x884) = 0;
        bactResources[0x87c] = 1;
        SetBattleMessageQueueItemName_ov025_021ed324(bactResources + 0x5e8, 0);
    }
    for (Struct_ov000_0215b278* actorNode = action->unknown_10_; actorNode != 0; actorNode = actorNode->pNext_30_) {
        void* combatant = ((GameState*)gameState)->GetCombatantByIndex(actorNode->combatantIndex_20_);
        if (combatant != 0) {
            ((Object3D*)combatant)->EnableFlag(0x800);
            if (actorNode->unknown_2c_ != 0) {
                int isPartyActor = actorNode->combatantIndex_20_ <= 3 ? 1 : 0;
                if (isPartyActor != 0) {
                    void* coupDeGraceData = FindActionData_02079e2c((char*)actionTables, 0x39a);
                    if (coupDeGraceData != 0) {
                        Struct_ov014_02185c90_4 coupDeGraceMessage;
                        coupDeGraceMessage.unknown_0_ = actorNode->combatantIndex_20_;
                        coupDeGraceMessage.actionId_2_ = 0x39a;
                        coupDeGraceMessage.messageId_4_ = ((Entry*)coupDeGraceData)->unknown_20_0_;
                        func_ov025_021ded50(battleScene, &coupDeGraceMessage);
                    }
                }
            }
        }
    }
    *(short*)(bactResources + 0x57c) = 0;
    *(short*)(bactResources + 0x57e) = 0;
    *(short*)(bactResources + 0x580) = 0x333;
    bactResources[0x582] = 0;
    bactResources[0x5c5] = 0;
    bactResources[0x5c6] = 0;
    *(int*)(bactResources + 0x228) = 0;
    *(short*)(bactResources + 0x5c8) = 0xff;
    *(short*)(bactResources + 0x5ce) = 0;
}
