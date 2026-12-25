#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "Resource/GameResources.h"
#include "World/LootableContainer.h"
#include "Resource/Brightness.h"
#include "Resource/TextQueue.h"
#include "Resource/GameStrings.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
enum { Enum_ov017_021adcb0_10020 = 0x2764, Enum_ov017_021adcb0_10068 = 0x2794, Enum_ov017_021adcb0_96 = 0x2c, Enum_ov017_021adcb0_2400 = 0x800 };
extern const char* data_ov017_021d7f9c[];
extern const char* data_ov017_021d7fb4[];
extern char data_ov017_021d8068[], data_ov017_021d8082[], data_ov017_021d80ac[];
extern char data_ov017_021d80b0[], data_ov017_021d80b3[];
extern unsigned char data_ov017_021d6ec0[];
#else
enum { Enum_ov017_021adcb0_10020 = 0x2724, Enum_ov017_021adcb0_10068 = 0x2754, Enum_ov017_021adcb0_96 = 0x60, Enum_ov017_021adcb0_2400 = 0x960 };
#endif

struct Struct_02018300_3;
struct Struct_02033834_2;
struct Struct_02033b68;
struct Party_02053f7c;
struct TimedMessageQueue_020d7aa0_2;
struct Struct_020d805c;
struct Struct_ov017_0218d618_2;
struct SoundEffectManager_02108760;
struct Struct_02046574_2;
struct Struct_ov017_021adcb0;
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
struct Queue_02046a3c_2;
struct QueueNode_02046a3c;
struct Struct_02015ef4_3;
struct ItemTable_0201099c_10;

typedef LootableContainerManager::Container Container;

struct Struct_ov017_021adcb0_2 {
    char unknown_0_[0x16];
    unsigned char state_16_;
    unsigned char chestType_17_;
    char unknown_18_[4];
    unsigned short containerId_1c_;
};

struct Struct_ov017_021adcb0_3 {
    char unknown_0_[2];
    unsigned char isQueued_2_;
    char unknown_3_[0xe];
    unsigned char isWhistleSkipped_11_;
    char unknown_12_[2];
    int partyMemberIndex_14_;
    int monsterId_18_;
};

struct Struct_ov017_021a7e14_4 {
    SafeAllocator unknown_0_; char itemTable_14_[0x18]; ItemTable_0201099c_10* pItemTable_2c_;
    int unknown_30_; int unknown_34_;
};

struct Struct_ov017_021adcb0_4 {
    char unknown_0_[8];
    unsigned char partyMemberIndex_8_;
    unsigned char step_9_;
    unsigned char chestIndex_a_;
    unsigned char isMiniMedal_b_;
    signed char openDelay_c_;
    char unknown_d_;
    unsigned short lockedMessageTime_e_;
    short facing_10_;
    char unknown_12_[0xe];
    unsigned char isGrottoChest_20_;
    unsigned char isAmbush_21_;
    unsigned short ambushMonsterId_22_;
    char unknown_24_[8];
    SafeAllocator effectAllocator_2c_;
};

extern "C" void* GetMessageWindow_020421a0(void);
extern "C" unsigned char* GetZone3D_02012fe4(void);
extern "C" void* GetTimedMessageQueue_020d7a50(void);
extern "C" void EndChestOpeningTask_ov017_021ae760(Struct_ov017_021adcb0_4* task);
extern "C" void func_ov017_0218d5ac(void* arg0);
extern "C" void* GetFollowCamera_020100f8(char* gameState);
extern "C" void DisableCameraFollow_020a27a0(void* camera);
extern "C" void EnableCameraFollow_020a2794(void* camera);
extern "C" void SetFacing_02033834(Struct_02033834_2* object, int angle);
extern "C" int* func_0202ae18(void);
extern "C" unsigned char* GetChest_020177a8(unsigned char* zone, int index);
extern "C" Container* func_02094d5c(Struct_02015ef4_3* arg0, int arg1);
extern "C" void* GetParty_02010828(GameState* gameState);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);
extern "C" void InitPartyMemberNoun_020e4bf4(void* noun, int partyMemberIndex);
extern "C" void func_02046608(void* arg0, int arg1, int arg2, char* arg3, int arg4, int arg5, unsigned char arg6);
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3* object, int standStill);
extern "C" int func_020d805c(Struct_020d805c* arg0);
extern "C" void ClearTimedMessageQueue_020d7aa0(TimedMessageQueue_020d7aa0_2* queue);
extern "C" short CountOwnedItem_02086aec(Party_02053f7c* party, int itemId);
extern "C" int sprintf(char* arg0, const char* arg1, ...);
extern "C" void func_020113a8(void* arg0, int arg1, int arg2);
extern "C" void SetMotionIfDifferent_02033b68(Struct_02033b68* object, int motion);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" void func_ov017_0218d510(GameResources* arg0, SafeAllocator* arg1);
extern "C" void EnablePlayerControl_020397c0(void* object);
struct Struct_02015a98;
extern "C" void func_02015a98(Struct_02015a98*, int, int, int);
extern "C" void func_ov017_021cfd5c(unsigned char arg0, unsigned short arg1, unsigned short arg2);
extern "C" int func_ov017_0218d618(Struct_ov017_0218d618_2* arg0);
extern "C" void* memset(void* arg0, int arg1, unsigned int arg2);
extern "C" void* func_0205ec34(void);
extern "C" void ResetTreasureMapRewardTask_ov017_021a9bc4(void* task, int triggerConditionValue);
extern "C" void GenerateTreasureMapReward_ov017_021a9a9c(void* task, int mapType, int qualityOrLegacyBossID, int seedOrLegacyBossLevel, int mapLocation);
extern "C" void AppendToQueue_020469b4(Queue_0201bdac_2* queue, QueueNode_0201bdac* node);
extern "C" void* InitItemTable_020de824(void*);
extern "C" void ResetItemContext_0207cbe8(char*);
extern "C" int CollectLoot_0207d538(void*, int, int, char*, int);
extern "C" void func_ov017_0218d644(GameResources*, Vector3fix*, int);
extern "C" void UnloadExtraSoundSet_0205eb80(void* manager);
extern "C" void LoadExtraSoundSet_0205eb54(void* manager, int soundSetToLoad, int soundSet);
extern "C" void PlayExtraSoundEffect_0205eb90(void* manager, int soundEffectIndex, int handle);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" void SetFlag_0206df6c(void* flagManager, unsigned char* flags, int flagIndex, int isSet);
extern "C" void func_ov017_021cdb00(int, int, int, int);
extern "C" int IsMiniMedalEffectPlaying_ov017_0218d75c(void* gameResources);
extern "C" void SetMessageString_02046574(Struct_02046574_2* window, int index, char* text);
extern "C" void func_ov017_021c2744(Struct_ov017_021adcb0* arg0);
extern "C" void InsertAfterQueueHead_02046a3c(Queue_02046a3c_2* queue, QueueNode_02046a3c* node);

extern char data_ov017_021d799c[];
extern char data_ov017_021d79a2[];
extern AllocatorUnion gMainHeap_02114e20;
extern char gSoundEffectManager_02108760;
extern short data_ov017_021d6ac4[];
extern unsigned char data_ov017_021d6ac0[];

// USA: UpdateChestOpeningTask_ov017_021adcb0
// JPN: func_ov017_021ae4b8
extern "C" ARM void UpdateChestOpeningTask_ov017_021adcb0(Struct_ov017_021adcb0_4* task) {
    GameState* gameState = GameState::GetInstance();
    void* messageWindow = GetMessageWindow_020421a0();
    unsigned char* zone = GetZone3D_02012fe4();
    LootableContainerManager* containerManager = LootableContainerManager::GetMainInstance();
    Struct_02015ef4_3* grottoContainers = (Struct_02015ef4_3*)(zone + Enum_ov017_021adcb0_10020);
    void* timedMessageQueue = GetTimedMessageQueue_020d7a50();
    GameObject* member = gameState->GetPartyMemberByIndex(task->partyMemberIndex_8_);
    GameResources* gameResources = GetGameResources();
    Queue_0201bdac_2* queue = (Queue_0201bdac_2*)gameResources->unknown_ptr_array_36fc[0];

    if (member == NULL) {
        EndChestOpeningTask_ov017_021ae760(task);
        return;
    }
    if (gameResources) {
        func_ov017_0218d5ac(gameResources);
    }

    if (task->step_9_ == 0) {
        GameState* currentGameState = GameState::GetInstance();
        void* camera = GetFollowCamera_020100f8((char*)currentGameState);
        if (camera) {
            DisableCameraFollow_020a27a0(camera);
        }
        if (gameResources) {
            SetFlags04(gameResources, 0x80);
        }
        *(unsigned short*)((char*)member + 0xb2) = 0;
        SetFacing_02033834((Struct_02033834_2*)member, task->facing_10_);
        int* wireless = func_0202ae18();
        Struct_ov017_021adcb0_2* chest = (Struct_ov017_021adcb0_2*)GetChest_020177a8(zone, task->chestIndex_a_);
        Container* container = NULL;
        if (chest) {
            if (task->isGrottoChest_20_) {
                container = func_02094d5c(grottoContainers, chest->containerId_1c_);
            } else {
                container = containerManager->GetContainerByID(chest->containerId_1c_, NULL);
            }
        }
        Party_02053f7c* party = (Party_02053f7c*)GetParty_02010828(currentGameState);
        if (IsLocalWirelessOn_0202b7d8(wireless) && IsLocalWirelessGuest_0202c540(wireless) && container && container->containerType == 0) {
#if !defined(jpn)
            char noun[0xc];
#endif
            char messageText[0x50];
#if defined(jpn)
            sprintf(messageText, data_ov017_021d7f9c[2], member->baseStats_->unk);
            func_020d7e10(GetTimedMessageQueue_020d7a50(), messageText, 0, 0, 1);
#else
            InitPartyMemberNoun_020e4bf4(noun, task->partyMemberIndex_8_);
            *(char**)messageWindow = noun;
            func_02046608(messageWindow, 0xc, ((int)GetGameString((eGameString)(0x28))), messageText, 0xe3, 0, 1);
            func_020d7e10(GetTimedMessageQueue_020d7a50(), messageText, 0, 0, 1, 1);
#endif
            EndChestOpeningTask_ov017_021ae760(task);
        } else if (container && container->unk_4_0 != 0) {
            DisablePlayerControl_020397cc((Struct_02018300_3*)member, 1);
            void* currentMessageQueue = GetTimedMessageQueue_020d7a50();
            if (func_020d805c((Struct_020d805c*)currentMessageQueue)) {
                ClearTimedMessageQueue_020d7aa0((TimedMessageQueue_020d7aa0_2*)currentMessageQueue);
            }
            int hasMatchingKey = 0;
            int ultimateKeyCount = CountOwnedItem_02086aec(party, 0x561c);
            int thiefsKeyCount = CountOwnedItem_02086aec(party, 0x561a);
            int magicKeyCount = CountOwnedItem_02086aec(party, 0x561b);
            if (ultimateKeyCount > 0) {
                hasMatchingKey = 1;
            } else if (container->unk_4_0 == 1 && (thiefsKeyCount > 0 || magicKeyCount > 0)) {
                hasMatchingKey = 1;
            } else if (container->unk_4_0 == 2 && magicKeyCount > 0) {
                hasMatchingKey = 1;
            }
            if (hasMatchingKey) {
#if defined(jpn)
                char messageText[0x78];
                sprintf(messageText, data_ov017_021d8068, data_ov017_021d7f9c[1], member->baseStats_->unk);
                func_020d7e10(GetTimedMessageQueue_020d7a50(), messageText, 0, 0, 1);
#else
                char messageText[0x100];
                char noun[0xc];
                char unformattedText[0x100];
                int chestLockedText = ((int)GetGameString((eGameString)(0x29)));
                sprintf(unformattedText, data_ov017_021d799c, chestLockedText, ((int)GetGameString((eGameString)(0x2b))));
                InitPartyMemberNoun_020e4bf4(noun, task->partyMemberIndex_8_);
                *(char**)messageWindow = noun;
                func_02046608(messageWindow, 0xc, (int)unformattedText, messageText, 0xe3, 0, 1);
                func_020d7e10(GetTimedMessageQueue_020d7a50(), messageText, 0, 0, 1, 1);
#endif
                task->openDelay_c_ = 0xf;
                task->step_9_ = 9;
            } else {
#if defined(jpn)
                char messageText[0x78];
                if (thiefsKeyCount > 0 || magicKeyCount > 0) {
                    sprintf(messageText, data_ov017_021d8082, data_ov017_021d7f9c[1]);
                } else {
                    sprintf(messageText, data_ov017_021d80ac, data_ov017_021d7f9c[1]);
                }
                func_020d7e10(GetTimedMessageQueue_020d7a50(), messageText, 0, 0, 1);
#else
                char messageText[0x100];
                if (thiefsKeyCount > 0 || magicKeyCount > 0) {
                    int chestLockedText = ((int)GetGameString((eGameString)(0x29)));
                    sprintf(messageText, data_ov017_021d799c, chestLockedText, ((int)GetGameString((eGameString)(0x2c))));
                } else {
                    sprintf(messageText, data_ov017_021d79a2, ((int)GetGameString((eGameString)(0x29))));
                }
                func_020d7e10(GetTimedMessageQueue_020d7a50(), messageText, 0, 0, 1, 1);
#endif
                task->lockedMessageTime_e_ = 0;
                task->step_9_ = 8;
            }
        } else {
            DisablePlayerControl_020397cc((Struct_02018300_3*)member, 1);
            if (task->isGrottoChest_20_) {
                func_020113a8(currentGameState, *(unsigned short*)zone % 20, task->chestIndex_a_);
            }
            SetMotionIfDifferent_02033b68((Struct_02033b68*)member, 7);
            task->step_9_ = 1;
        }
        if ((task->step_9_ == 1 || task->step_9_ == 9) && container && container->itemIDOrRank == 0x5617) {
            task->isMiniMedal_b_ = 1;
            task->effectAllocator_2c_.ResetAllocatorPointer();
            task->effectAllocator_2c_.CreateTypeA(AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x4000), 0x4000);
            task->effectAllocator_2c_.Reset();
            func_ov017_0218d510(GetGameResources(), &task->effectAllocator_2c_);
        }
    } else if (task->step_9_ == 8) {
        task->lockedMessageTime_e_ += gameState->GetEffectiveDeltaTime();
        if (task->lockedMessageTime_e_ > 0x2ee) {
            GameObject* currentLeader = gameState->GetUnknownGameObject();
            if (currentLeader) {
                EnablePlayerControl_020397c0(currentLeader);
            }
            EndChestOpeningTask_ov017_021ae760(task);
        }
    } else if (task->step_9_ == 9) {
        task->openDelay_c_--;
        if (task->openDelay_c_ <= 0) {
            SetMotionIfDifferent_02033b68((Struct_02033b68*)member, 7);
            task->step_9_ = 1;
        }
    } else if (task->step_9_ == 1) {
        if (member->obj3D_.normalizedAnimationTime_ >= 0x666) {
            Struct_ov017_021adcb0_2* chest = (Struct_ov017_021adcb0_2*)GetChest_020177a8(zone, task->chestIndex_a_);
            if (chest) {
                if (chest->chestType_17_ == 2 || chest->chestType_17_ == 1) {
                    func_02015a98((Struct_02015a98*)chest, member->obj3D_.unknown_4_, 1, 1);
                } else {
                    func_02015a98((Struct_02015a98*)chest, member->obj3D_.unknown_4_, 1, 0);
                }
            }
            func_ov017_021cfd5c(member->obj3D_.unknown_4_, *(unsigned short*)zone, task->chestIndex_a_);
            task->step_9_ = 2;
        }
    } else if (task->step_9_ == 2) {
        if (member->obj3D_.normalizedAnimationTime_ >= 0xb33) {
            if (task->isMiniMedal_b_ && !func_ov017_0218d618((Struct_ov017_0218d618_2*)GetGameResources())) {
                return;
            }
            if (!task->isAmbush_21_ && !task->isMiniMedal_b_) {
                GameObject* currentLeader = gameState->GetUnknownGameObject();
                if (currentLeader) {
                    EnablePlayerControl_020397c0(currentLeader);
                }
                void* camera = GetFollowCamera_020100f8((char*)GameState::GetInstance());
                if (camera) {
                    EnableCameraFollow_020a2794(camera);
                }
                if (gameResources) {
                    ClearFlags04(gameResources, 0x80);
                }
            }
            task->step_9_ = 4;
        }
    } else if (task->step_9_ == 4) {
        zone = GetZone3D_02012fe4();
        Struct_ov017_021adcb0_2* chest = (Struct_ov017_021adcb0_2*)GetChest_020177a8(zone, task->chestIndex_a_);
        if (chest) {
            char* messageText = *(char**)((char*)messageWindow + Enum_ov017_021adcb0_96);
            memset(messageText, 0, Enum_ov017_021adcb0_2400);
            int hasLoot = 0;
            if (chest) {
                func_0205ec34();
                unsigned short listPosition = 0;
                Container* container;
                if (task->isGrottoChest_20_) {
                    container = func_02094d5c(grottoContainers, chest->containerId_1c_);
                } else {
                    container = containerManager->GetContainerByID(chest->containerId_1c_, &listPosition);
                }
                if (container) {
                    if (container->lootType == 4) {
                        void* treasureMapTask = gameResources->unknown_ptr_array_3afc[0x1b];
                        ResetTreasureMapRewardTask_ov017_021a9bc4(treasureMapTask, 0);
                        GenerateTreasureMapReward_ov017_021a9a9c(treasureMapTask, 1, 0, 0, 0);
                        AppendToQueue_020469b4(queue, (QueueNode_0201bdac*)treasureMapTask);
                        hasLoot = 1;
                    } else if (container->lootType == 3) {
                        hasLoot = 1;
                        task->isAmbush_21_ = hasLoot;
                        task->ambushMonsterId_22_ = container->itemIDOrRank;
                    } else {
                        Struct_ov017_021a7e14_4 itemContext;
                        InitItemTable_020de824(itemContext.itemTable_14_);
                        ResetItemContext_0207cbe8((char*)&itemContext);
                        char lootMessage[0x80] = {};
                        ResetItemContext_0207cbe8((char*)&itemContext);
                        itemContext.pItemTable_2c_ = (ItemTable_0201099c_10*)(zone + Enum_ov017_021adcb0_10068);
                        if (CollectLoot_0207d538(&itemContext, container->lootType, container->itemIDOrRank, lootMessage, 1)) {
#if defined(jpn)
                            sprintf(messageText, data_ov017_021d80b0, lootMessage);
#else
                            sprintf(messageText, data_ov017_021d79a2, lootMessage);
#endif
                            hasLoot = 1;
                        }
                    }
                }
            }
            if (!hasLoot) {
#if defined(jpn)
                sprintf(messageText, data_ov017_021d80b3);
#else
                sprintf(messageText, (char*)((int)GetGameString((eGameString)(0x2d))));
#endif
            }
        }
        Struct_ov017_021adcb0_2* openedChest = (Struct_ov017_021adcb0_2*)GetChest_020177a8(zone, task->chestIndex_a_);
        if (openedChest) {
            LootableContainerManager* mainContainerManager = LootableContainerManager::GetMainInstance();
            unsigned short listPosition = 0;
            Container* container;
            if (task->isGrottoChest_20_) {
                container = func_02094d5c(grottoContainers, openedChest->containerId_1c_);
            } else {
                container = mainContainerManager->GetContainerByID(openedChest->containerId_1c_, &listPosition);
            }
            if (container) {
                GameResources* resources = GetGameResources();
                if (task->isMiniMedal_b_) {
                    func_ov017_0218d644(resources, &container->position, 0);
                }
                int lootType = container->lootType;
                if (lootType != 4) {
#if defined(jpn)
                    func_020d7e10(timedMessageQueue, *(char**)((char*)messageWindow + Enum_ov017_021adcb0_96), lootType == 2, container->lootType == 2, 0);
#else
                    func_020d7e10(timedMessageQueue, *(char**)((char*)messageWindow + Enum_ov017_021adcb0_96), lootType == 2, container->lootType == 2, 0, 0);
#endif
                    if (task->isAmbush_21_) {
                        UnloadExtraSoundSet_0205eb80(&gSoundEffectManager_02108760);
                        LoadExtraSoundSet_0205eb54(&gSoundEffectManager_02108760, 0x15e, 0x15e);
                        PlayExtraSoundEffect_0205eb90(&gSoundEffectManager_02108760, 0, 0);
                    } else if (container->lootType != 0 && container->itemIDOrRank != 0x5617) {
                        PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 0xe, 0);
                    }
                }
                int containerId = container->uniqueID;
                unsigned char* flagManager = (unsigned char*)func_0205ec34();
                if (container->containerType == 0) {
                    SetFlag_0206df6c(flagManager, flagManager + 0x8c, containerId + 0x212, 1);
                    func_ov017_021cdb00(1, containerId, 1, -1);
                } else if (!task->isGrottoChest_20_) {
                    SetFlag_0206df6c(flagManager, flagManager + 0x8c, containerId + 0x79e, 1);
                }
                container->unk_4_0 = 0;
                container->lootType = 0;
            }
        }
        task->step_9_ = 5;
    } else if (task->step_9_ == 5) {
        if (task->isMiniMedal_b_) {
            if (!IsMiniMedalEffectPlaying_ov017_0218d75c(GetGameResources())) {
                GameObject* currentLeader = gameState->GetUnknownGameObject();
                if (currentLeader) {
                    EnablePlayerControl_020397c0(currentLeader);
                }
                EndChestOpeningTask_ov017_021ae760(task);
            }
        } else if (task->isAmbush_21_) {
            task->step_9_ = 6;
        } else {
            EndChestOpeningTask_ov017_021ae760(task);
        }
    } else if (task->step_9_ == 6) {
        Struct_ov017_021adcb0_3* monsterSummonTask = (Struct_ov017_021adcb0_3*)gameResources->unknown_ptr_array_3afc[0x2c];
        if (monsterSummonTask->isQueued_2_ == 0) {
            Struct_ov017_021adcb0_2* chest = (Struct_ov017_021adcb0_2*)GetChest_020177a8(zone, task->chestIndex_a_);
            if (chest) {
                chest->state_16_ = 0;
            }
            char messageText[0x78];
            messageText[0] = 0;
#if defined(jpn)
            const char** monsterNames = data_ov017_021d7fb4;
            const unsigned char* monsterIds = data_ov017_021d6ec0;
#else
            const short* monsterNameStringIds = data_ov017_021d6ac4;
            const unsigned char* monsterIds = data_ov017_021d6ac0;
#endif
            for (int i = 0; i < 3; i++) {
                unsigned char monsterId = monsterIds[i];
                if (monsterId == task->ambushMonsterId_22_) {
#if defined(jpn)
                    sprintf(messageText, data_ov017_021d7f9c[0], monsterNames[i]);
#else
                    SetMessageString_02046574((Struct_02046574_2*)messageWindow, 0, (char*)((int)GetGameString((eGameString)(monsterNameStringIds[i]))));
                    func_02046608(messageWindow, 0xc, ((int)GetGameString((eGameString)(0x2a))), messageText, 0xe3, 0, 1);
#endif
                }
            }
#if defined(jpn)
            func_020d7e10(GetTimedMessageQueue_020d7a50(), messageText, 0, 0, 1);
#else
            func_020d7e10(GetTimedMessageQueue_020d7a50(), messageText, 0, 0, 1, 1);
#endif
            func_ov017_021c2744((Struct_ov017_021adcb0*)monsterSummonTask);
            monsterSummonTask->partyMemberIndex_14_ = member->obj3D_.unknown_4_;
            monsterSummonTask->isWhistleSkipped_11_ = 1;
            monsterSummonTask->monsterId_18_ = task->ambushMonsterId_22_;
            InsertAfterQueueHead_02046a3c((Queue_02046a3c_2*)queue, (QueueNode_02046a3c*)monsterSummonTask);
        }
        EndChestOpeningTask_ov017_021ae760(task);
    }
}
