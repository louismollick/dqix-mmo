#include "Resource/ActionDataTables.h"
#include <globaldefs.h>

#include "Combat/ResourceScriptEntry.h"
#include "Combat/Main/BattleList.h"
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Resource/GameResources.h"
#include "Resource/StringList.h"
extern unsigned char g_fileScratchSpace[0x30000];

#if defined(jpn)
#define func_0201b5b0 func_0201b328
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define RG(u, j) (j)
#define FMT(a, b, c, d) func_020474a8(a, b, c, d)
#define ST(x) ((x) == 7 ? 8 : (x) == 0x11 ? 0x12 : (x) == 0x14 ? 0x15 : (x) == 0x26 ? 0x29 : (x) == 0x2b ? 0x2e : (x))
extern "C" void func_020474a8(void* arg0, int arg1, int arg2, char* arg3);
extern "C" GameObject* GetGameObjectByIndex_0200ff94(GameState* gameState, int index);
#else
#define RG(u, j) (u)
#define FMT(a, b, c, d) func_02046608(a, b, c, d, 0xe3, 0, 1)
#define ST(x) (x)
#endif
struct Struct_ov002_02157d40_19 {
    int unknown_0_;
    int unknown_4_;
    struct Struct_ov002_02157d40* unknown_8_[0xe9];
};
struct Struct_ov002_02157634_8 {
    char* pName_0_;
    int unknown_4_;
    unsigned int mpCost_8_0_ : 8;
    unsigned int unknown_9_0_ : 2;
    unsigned int usableContexts_9_2_ : 2;
    unsigned int unknown_9_4_ : 20;
};
struct Struct_ov002_02157d40 {
    unsigned short unknown_0_;
    char unknown_2_[0x132];
    struct BaseCombatStats* unknown_134_;
    struct ModifiableCombatStats* unknown_138_;
};
struct GameState;

struct Struct_0201099c_3;
struct Struct_ov002_02157d40_2;
struct Struct_ov002_02157d40_3;
struct Struct_ov002_02157634_6 {
    char unknown_0_[0xc];
    unsigned short entryCount_c_;
};
struct Struct_ov002_02157d40_4;
struct Struct_ov002_02157d40_5;
struct Struct_ov002_02157d40_6;
struct Struct_ov002_02157d40_7;
struct Struct_ov002_02157d40_8;
struct Struct_ov002_02157d40_9;
struct Struct_ov002_02157d40_10;
struct Struct_ov002_02157d40_11;
struct Struct_ov002_02157d40_12;
struct Struct_ov002_02157d40_13;
struct Struct_02001a40;

extern "C" void* __clear(void* arg0, int arg1);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" void* GetWirelessLockTable_020e2ff8(void);
extern "C" void* FindActionData_02079e2c(char* actionTables, int actionId);
extern "C" void* func_0202ae18(void);
extern "C" int GetLevel_0202053c(void* gameObject);
extern "C" void SetMessageNumberWidth_020465f0(unsigned char* window, int index, unsigned char width);
extern "C" void ResetSafePassageTask_ov017_021c2b28(void* task, unsigned char mode, unsigned char casterIndex);
extern "C" void ReleaseWirelessLock_020e3428(void* lockTable, int lockId);
extern "C" int func_0201b588(int arg0);
extern "C" int func_0201b5b0(int arg0);
extern "C" void func_020541a4(struct Struct_ov002_02157d40_5* arg0, unsigned char arg1);
extern "C" void SetMessageNumber_020465c0(struct Struct_ov002_02157d40_2* window, int index, int number);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
void* LoadFileIntoMemory(const char* path, void* buf, unsigned int* outSize);
extern "C" void ClearStatusFlags_02048418(unsigned char* gameObject, unsigned short statusFlags);
extern "C" void func_020a8170(struct Struct_ov002_02157634_6* arg0);
extern "C" int GetPartyOrder_020114ec(char* gameState, void* outPartyOrder);
extern "C" int func_0202663c(unsigned char* arg0);
extern "C" void InsertAfterQueueHead_02046a3c(struct Struct_ov002_02157d40_9* queue, struct Struct_ov002_02157d40_10* node);
extern "C" void AppendText_02042058(char* buffer, const char* text);
extern "C" void ClearTreasureMarkers_02026644(char* subScreenDisplay);
extern "C" void func_ov017_021c2744(struct Struct_ov002_02157d40_13* arg0);
extern "C" void ClearLevelEntries_0208247c(void* levelEntries);
extern "C" void SpendMP_02048350(struct Struct_ov002_02157d40_8* member, int mpCost);
extern "C" void InitFieldActionRequest_ov002_02157ce0(char* request);
extern "C" void SetMessageString_02046574(struct Struct_ov002_02157d40_6* window, int index, char* text);
extern "C" int func_02026a28(struct Struct_ov002_02157d40_11* arg0);
extern "C" int func_02026abc(struct Struct_ov002_02157d40_12* arg0);
extern "C" void func_ov017_021c2688(unsigned char* arg0);
extern "C" void StartTreasureMarkerLoad_02026678(char* subScreenDisplay);
extern "C" int CanHideFromMonstersInZone_0201bc94(struct Struct_ov002_02157d40_4* zone);
extern "C" void func_ov017_021d27a0(int, int, int);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void QueueTeleportTask_ov017_021acd30(char* gameResources, unsigned char arg1, unsigned char arg2, unsigned char isCeilingHit);
extern "C" int func_02026a78(char* arg0);
extern "C" void PlaySoundEffect_0205eaa0(struct Struct_ov002_02157d40_7* manager, int soundEffectIndex, int handle);
struct GameObject;
extern "C" void InitMemberNoun_020e4c74(void*, GameObject*);
extern "C" void InitPartyMemberNoun_020e4bf4(void* noun, int partyMemberIndex);
extern "C" int func_02048448(struct Struct_ov002_02157d40_3* arg0, int arg1);

extern "C" void* memcpy(void* arg0, const void* arg1, unsigned int arg2);
extern "C" void* memset(void* arg0, int arg1, unsigned int arg2);
extern "C" int sprintf(char* arg0, const char* arg1, ...);

extern "C" int GetResources_0200fb8c(int* gameState);

extern "C" int LoadTreasureMarkers_02026780(void* subScreenDisplay, void* treasureArchive, unsigned int archiveLength);
extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);
extern "C" void ClearMessageParams_02046380(void* window);
extern "C" void func_02046608(void* arg0, int arg1, int arg2, char* arg3, int arg4, int arg5, unsigned char arg6);
extern "C" void SetEquippedItem_02052d7c(void* gameObject, signed char slot, int itemId);
extern "C" void AddEquipmentToBag_0207c378(void* bag, short itemId, int count, unsigned int category);

extern "C" void func_020a818c(void* arg0, void* arg1);
extern "C" void func_020a8304(void* arg0);
extern "C" void ResetActionContext_ov002_021536e0(void* actionContext);
extern "C" int ApplyFieldActionEffects_ov002_021536ec(void* actionContext, void* request, int arg2);
extern "C" void func_ov002_0216c42c(void* arg0, void* arg1, void* arg2);
extern "C" void func_ov016_0218b5c0(int arg0, int arg1);
extern "C" void QueuePartyMemberModelLoad_ov017_0218f5a4(void* gameResources, int memberIndex, int isForced, int useAlternateAnimationPackage, int isFullReload);
extern "C" int SendPartyToTemple_ov017_0219ff58(int gameResources, int isFieldTravel, int isLoadQueued, int isPartyRestored);
extern "C" int StartEvac_ov017_021ab860(signed char userObjectIndex);
extern "C" void QueueAbbeyTask_ov017_021c12fc(void* gameResources, int isOpenedByPartyMember, int isPacketSkipped);
static inline short* inline_ov002_02157d40(char* arg0) {
    int* var0 = *(int**)(arg0 + 0x3000 + RG(0x71c, 0x50c));
    return (short*)((char*)var0 + 0x22);
}
extern "C" void SendPartyMemberEquippedItems_ov017_021c3fb4(signed char memberIndex, int requestModelLoad);
extern "C" void SendPartyMemberBodyAppearance_ov017_021c4418(signed char memberIndex, int recipientIndex);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(signed char memberIndex, int updateDeathState, int recalculateStats, int redrawPanels);

extern int gSoundEffectManager_02108760;
extern unsigned char data_ov002_0216c992;
extern int data_ov002_0216cf51;
extern int data_ov002_0216cf66;

struct Struct_ov002_02157d40_14 {
    unsigned char npcCompanionKind_0_0_ : 4;
    unsigned char unknown_0_4_ : 4;
};
struct Struct_ov002_02157d40_15 {
    int unknown_0_;
    int unknown_4_;
    unsigned int category_8_0_ : 4;
    unsigned int unknown_8_4_ : 14;
    unsigned int isCursed_a_2_ : 1;
    unsigned int unknown_a_3_ : 13;
    int unknown_c_;
    int unknown_10_;
    int unknown_14_;
    short itemId_18_;
    short unknown_1a_;
    int unknown_1c_;
};
struct Struct_ov002_02157d40_16 {
    char unknown_0_[0x138];
    int unknown_138_[0x17];
    struct Struct_ov002_02157d40_15 equipment_194_[11];
    char unknown_2f4_[0x277];
    struct Struct_ov002_02157d40_14 npcCompanion_56b_;
    char unknown_56c_[RG(0x3e4, 0x34c)];
    int vocation_950_;
};
struct Struct_ov002_02157d40_17 {
    unsigned short unknown_0_;
    short unknown_2_;
    short objectIndex_4_;
    char unknown_6_[0x12a];
    int* pStatus_130_;
    char* pBaseStats_134_;
    char unknown_138_[RG(0x18, 0xc)];
    struct Struct_ov002_02157d40_16* pPartyMemberData_150_;
};
struct Struct_ov002_02157d40_18 {
    char unknown_0_[0xf78];
    unsigned char memberObjectIndices_f78_[4];
    unsigned char memberCount_f7c_;
};
struct Struct_ov002_02157634_2 {
    char unknown_0_[8];
#if !defined(jpn)
    char unknown_8_[0xc];
    char unknown_14_[0xc];
#endif
    char unknown_20_[RG(0x880, 0x7fc)];
    char listAllocator_8a0_[RG(0x1318, 0x127c)];
    int activeWindowId_1bb8_;
    int nextWindowId_1bbc_;
    int step_1bc0_;
    char unknown_1bc4_[0xc];
    char* unknown_1bd0_;
    char* unknown_1bd4_;
    char unknown_1bd8_[0x48];
    signed char holderIndex_1c20_;
    signed char targetIndex_1c21_;
    char itemId_1c22_[4];
    short unknown_1c26_;
    short messageId_1c28_;
    short secondMessageId_1c2a_;
    char unknown_1c2c_[5];
    unsigned char unknown_1c31_;
    char unknown_1c32_[RG(6, 2)];
    int unknown_1c38_;
    int unknown_1c3c_[0xe];
    int waitTimeRemaining_1c74_;
    char unknown_1c78_[2];
    unsigned char isAwaitingReply_1c7a_;
    unsigned char replyStep_1c7b_;
    char unknown_1c7c_[0x4a];
    unsigned char isItemRequest_1cc6_;
    unsigned char isFieldActionRequest_1cc7_;
    char request_1cc8_[0x3c];
    char unknown_1d04_[RG(0x770, 0x6dc)];
    struct Struct_ov002_02157634_6* pDestinationList_2474_;
    char unknown_2478_[0x10];
    short pendingMessageId_2488_;
    unsigned char hasPendingMessage_248a_;
    unsigned char unknown_248b_;
    unsigned char unknown_248c_;
    char unknown_248d_[3];
    int treasureCount_2490_;
    int remainingTreasureCount_2494_;
    char unknown_2498_[0x8a];
    unsigned char isTargetPositionWatched_2522_;
    unsigned char hasTargetMoved_2523_;
    char targetPosition_2524_[0xc];
    int unknown_2530_;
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
struct Struct_ov002_02157d40_20 {
    signed char slots_0_[11];
};
struct Struct_ov002_02157d40_21 {
    void* actionContext_0_;
    void* actionContext_4_;
    unsigned int fileSize_8_;
    unsigned int scriptSize_c_;
    unsigned char partyOrder_10_[4];
    void* actionContext_14_;
    unsigned char partyOrder_18_[4];
    struct Struct_ov002_02157d40_20 slotTable_1c_;
    struct Struct_ov002_02157634_4 request_28_;
    struct Struct_ov002_02157634_4 request_64_;
    char path_a0_[0x28];
    struct Struct_ov002_02157634_4 request_c8_;
    int levelEntries_104_[0x15];
};

struct Struct_ov002_02157d40_22 {
    char unknown_0_[RG(0x20, 0xe8)];
    signed char unknown_20_;
    signed char unknown_21_;
    char unknown_22_[4];
    short unknown_26_;
    short unknown_28_;
    short secondMessageId_2a_;
};
static inline struct Struct_ov002_02157d40_22* inline_ov002_02157d40_2(struct Struct_ov002_02157634_2* arg0) {
    struct Struct_ov002_02157d40_22* var0 = (struct Struct_ov002_02157d40_22*)((char*)arg0 + RG(0x1c00, 0x1a00));
    return var0;
}
static inline int inline_ov002_02157d40_3(struct Struct_ov002_02157d40_16* arg0) {
    return arg0->unknown_138_[arg0->vocation_950_];
}

static inline int inline_ov002_02157d40_4(struct Struct_ov002_02157d40_17* arg0) { SDK_NULL_ASSERT(arg0); return arg0->objectIndex_4_; }
static inline char* inline_ov002_02157d40_5(struct Struct_ov002_02157d40_17* arg0) { SDK_NULL_ASSERT(arg0); return arg0->pBaseStats_134_; }

enum Enum_ov002_02157d40 { Enum_ov002_02157d40_m1 = -1, Enum_ov002_02157d40_9004 = 0x232c, Enum_ov002_02157d40_9018 = 0x233a };

// USA: UseFieldAction_ov002_02157d40
extern "C" ARM void UseFieldAction_ov002_02157d40(struct Struct_ov002_02157634_2* menu) {
    struct Struct_ov002_02157d40_21 scratch;
    char* actionTablesOrBuffer;
    struct Struct_ov002_02157d40_19* gameState = (Struct_ov002_02157d40_19*)GameState::GetInstance();
    int gameResources = GetResources_0200fb8c((int*)gameState);
    unsigned short* zone = (unsigned short*)GetZone3D_02012fe4();
    ActionTables_02108e10* actionTables = GetActionTables_020797dc();
    actionTablesOrBuffer = (char*)actionTables;
    struct Struct_ov002_02157634_8* actionData = (struct Struct_ov002_02157634_8*)FindActionData_02079e2c(actionTablesOrBuffer, menu->unknown_1c26_);
    #if defined(jpn)
    struct Struct_ov002_02157d40_17* member = (struct Struct_ov002_02157d40_17*)(Struct_ov002_02157d40*)GetGameObjectByIndex_0200ff94((GameState*)gameState, menu->holderIndex_1c20_);
#else
    struct Struct_ov002_02157d40_17* member = (struct Struct_ov002_02157d40_17*)(Struct_ov002_02157d40*)GetPartyMemberBaseByIndex_0200ff1c((GameState*)gameState, menu->holderIndex_1c20_);
#endif
    int* wireless = (int*)func_0202ae18();
    int isCastDone = 0;
    int isClosingMenu;
    bool isChoosingTarget;

    if (menu->activeWindowId_1bb8_ == ST(0x11)) {

        menu->messageId_1c28_ = 0x232d;
        menu->secondMessageId_1c2a_ = -1;
        isClosingMenu = 0;
        isChoosingTarget = 0;
        if (menu->unknown_1c26_ == 0xd7) {
            menu->messageId_1c28_ = 0x233b;
        }
        if (func_02048448((struct Struct_ov002_02157d40_3*)member, (unsigned short)actionData->mpCost_8_0_) == 0) {
            menu->messageId_1c28_ = 0x232f;
            menu->secondMessageId_1c2a_ = -1;
            menu->hasPendingMessage_248a_ = 0;
            menu->pendingMessageId_2488_ = -1;
            menu->activeWindowId_1bb8_ = ST(0x26);
            menu->nextWindowId_1bbc_ = ST(0x11);
            return;
        }
        if (menu->unknown_1c26_ == 0xd7) {
            isCastDone = 1;
            isClosingMenu = 1;
            char* gameResources = (char*)GetGameResources();
            *inline_ov002_02157d40(gameResources) = menu->holderIndex_1c20_;
            QueueAbbeyTask_ov017_021c12fc(gameResources, 1, 0);
        } else if (menu->unknown_1c26_ == 0xd9) {
            isCastDone = 1;
            if (CanHideFromMonstersInZone_0201bc94((struct Struct_ov002_02157d40_4*)GetZone3D_02012fe4()) != 0) {
                func_ov016_0218b5c0(0, -1);
                menu->targetIndex_1c21_ = menu->holderIndex_1c20_;
                menu->messageId_1c28_ = 0x754a;
                isClosingMenu = 1;
                struct Struct_ov002_02157d40_18* party = (struct Struct_ov002_02157d40_18*)GetParty_02010828((GameState*)gameState);
                for (int i = 0; i < party->memberCount_f7c_; i++) {
                    func_020541a4((struct Struct_ov002_02157d40_5*)(Struct_ov002_02157d40*)((GameState*)gameState)->GetPartyMemberByIndex(party->memberObjectIndices_f78_[i]), 0);
                }
            } else {
                menu->messageId_1c28_ = 0x754e;
                menu->hasPendingMessage_248a_ = 1;
                menu->pendingMessageId_2488_ = 0x754f;
                isCastDone = 0;
            }
        } else if (menu->unknown_1c26_ == 0xcd) {
            inline_ov002_02157d40_2(menu)->secondMessageId_2a_ = -1;
            menu->hasPendingMessage_248a_ = 1;
            int evacResult = StartEvac_ov017_021ab860(menu->holderIndex_1c20_);
            if (evacResult == 0) {
                menu->pendingMessageId_2488_ = 0x232b;
            } else if (evacResult == 1) {
                menu->pendingMessageId_2488_ = 0x2338;
            } else if (evacResult == 3) {
                menu->messageId_1c28_ = 0x233c;
                menu->targetIndex_1c21_ = menu->holderIndex_1c20_;
                isClosingMenu = 1;
                menu->hasPendingMessage_248a_ = 0;
                isCastDone = 1;
                menu->pendingMessageId_2488_ = -1;
            }
        } else if (menu->unknown_1c26_ == 0x1e || menu->unknown_1c26_ == 0x1f || menu->unknown_1c26_ == 0x20 || menu->unknown_1c26_ == 0x21 || menu->unknown_1c26_ == 0x23 || menu->unknown_1c26_ == 0x26 || menu->unknown_1c26_ == 0x27) {
            menu->activeWindowId_1bb8_ = ST(7);
            isChoosingTarget = 1;
        } else if (menu->unknown_1c26_ == 0x22 || menu->unknown_1c26_ == 0x310) {
            InitFieldActionRequest_ov002_02157ce0((char*)&scratch.request_c8_);
            InitFieldActionRequest_ov002_02157ce0((char*)&scratch.request_c8_);
            int castResult = 0;
            struct Struct_ov002_02157634_8* actionData = (struct Struct_ov002_02157634_8*)FindActionData_02079e2c(actionTablesOrBuffer, menu->unknown_1c26_);
            if (actionData != 0) {
                __clear(scratch.partyOrder_18_, 4);
                int memberCount = GetPartyOrder_020114ec((char*)gameState, scratch.partyOrder_18_);
                if (actionData->usableContexts_9_2_ & 1) {
                    func_ov016_0218b5c0(0, -1);
                    scratch.request_c8_.actionId_0_ = menu->unknown_1c26_;
                    scratch.request_c8_.casterIndex_2_ = menu->holderIndex_1c20_;
                    scratch.request_c8_.targetCount_3_ = memberCount;
                    for (int i = 0; i < memberCount; i++) {
                        scratch.request_c8_.targetIndices_4_[i] = scratch.partyOrder_18_[i];
                    }
                    ResetActionContext_ov002_021536e0(&scratch.actionContext_14_);
                    scratch.actionContext_14_ = actionTablesOrBuffer;
                    castResult = ApplyFieldActionEffects_ov002_021536ec(&scratch.actionContext_14_, &scratch.request_c8_, 0);
                }
                int hasTargetOutsideParty = 0;
                struct Struct_ov002_02157634_3* effectResults = scratch.request_c8_.effectResults_8_;
                struct Struct_ov002_02157634_3* addedEffectResults = scratch.request_c8_.addedEffectResults_20_;
                int i;
                for (i = 0; i < scratch.request_c8_.targetCount_3_; i++) {
                    struct Struct_ov002_02157634_3* effectResult = &effectResults[i];
                    struct Struct_ov002_02157634_3* addedEffectResult;
                    if (effectResult->isReplyPending_4_ != 0 || (addedEffectResult = &addedEffectResults[i])->isReplyPending_4_ != 0) {
                        hasTargetOutsideParty = 1;
                        break;
                    }
                }
                if (hasTargetOutsideParty) {
                    func_ov002_0216c42c(menu, &scratch.request_c8_, actionData);
                    menu->isItemRequest_1cc6_ = 0;
                    menu->isFieldActionRequest_1cc7_ = 1;
                    InitFieldActionRequest_ov002_02157ce0((char*)(menu->request_1cc8_));
                    memcpy(menu->request_1cc8_, &scratch.request_c8_, 0x3c);
                    menu->messageId_1c28_ = -1;
                    menu->secondMessageId_1c2a_ = -1;
                    menu->activeWindowId_1bb8_ = ST(0x26);
                    menu->nextWindowId_1bbc_ = ST(0x26);
                    menu->pendingMessageId_2488_ = -1;
                    menu->hasPendingMessage_248a_ = 0;
                    menu->isAwaitingReply_1c7a_ = 1;
                    menu->replyStep_1c7b_ = 0x14;
                    menu->waitTimeRemaining_1c74_ = 0x1e;
                    menu->step_1bc0_ = 0;
                    return;
                }
                unsigned char* messageWindow = (unsigned char*)GetMessageWindow_020421a0();
                ClearMessageParams_02046380(messageWindow);
                memset(menu->unknown_1bd0_, 0, RG(0x960, 0x800));
                actionTablesOrBuffer = menu->unknown_1bd0_;
                if (member != 0) {
                    SetMessageString_02046574((struct Struct_ov002_02157d40_6*)messageWindow, 0, member->pBaseStats_134_);
#if !defined(jpn)
                    InitPartyMemberNoun_020e4bf4(menu->unknown_8_, inline_ov002_02157d40_4(member));
                    *(void**)messageWindow = menu->unknown_8_;
#endif
                }
                SetMessageString_02046574((struct Struct_ov002_02157d40_6*)messageWindow, 1, actionData->pName_0_);
                if (castResult != 0) {
                    FMT(messageWindow, 0xc, ((int)((StringList*)((struct Struct_0201099c_3*)(menu->unknown_20_)))->GetString(0x232d)), (char*)(actionTablesOrBuffer + RG(0x860, 0x700)));
                    AppendText_02042058(menu->unknown_1bd0_, (const char*)(actionTablesOrBuffer + RG(0x860, 0x700)));
                    struct Struct_ov002_02157634_3* effectResultsForMessages = scratch.request_c8_.effectResults_8_;
                    for (int i = 0; i < scratch.request_c8_.targetCount_3_; i++) {
                        Enum_ov002_02157d40 messageId;
                        if (effectResultsForMessages[i].result_0_[0] == 3) {
                            messageId = Enum_ov002_02157d40_9004;
                        } else {
                            messageId = Enum_ov002_02157d40_9018;
                        }
                        if (messageId < 0) {
                            continue;
                        }
                        struct Struct_ov002_02157d40_17* target = (struct Struct_ov002_02157d40_17*)(Struct_ov002_02157d40*)GetPartyMemberBaseByIndex_0200ff1c((GameState*)gameState, scratch.request_c8_.targetIndices_4_[i]);
                        if (target == 0) {
                            continue;
                        }
                        ClearMessageParams_02046380(messageWindow);
                        SetMessageString_02046574((struct Struct_ov002_02157d40_6*)messageWindow, 2, inline_ov002_02157d40_5(target));
#if !defined(jpn)
                        InitPartyMemberNoun_020e4bf4(menu->unknown_14_, scratch.request_c8_.targetIndices_4_[i]);
                        *(void**)(messageWindow + 0x10) = menu->unknown_14_;
#endif
                        SetMessageNumber_020465c0((struct Struct_ov002_02157d40_2*)messageWindow, 9, target->objectIndex_4_);
                        FMT(messageWindow, 0xc, ((int)((StringList*)((struct Struct_0201099c_3*)(menu->unknown_20_)))->GetString(messageId)), (char*)(actionTablesOrBuffer + RG(0x860, 0x700)));
                        AppendText_02042058(menu->unknown_1bd0_, (const char*)((int)((StringList*)((struct Struct_0201099c_3*)(menu->unknown_20_)))->GetString(8)));
                        AppendText_02042058(menu->unknown_1bd0_, (const char*)(actionTablesOrBuffer + RG(0x860, 0x700)));
                    }
                    SpendMP_02048350((struct Struct_ov002_02157d40_8*)member, actionData->mpCost_8_0_);
                    if (IsLocalWirelessOn_0202b7d8(wireless) != 0) {
                        QueuePartyMemberStatusPacket_ov017_021c9e00(menu->holderIndex_1c20_, 0, 0, 1);
                    }
                } else {
                    struct Struct_ov002_02157d40* currentLeader = (Struct_ov002_02157d40*)((GameState*)gameState)->GetUnknownGameObject();
                    if (currentLeader != 0) {
                        SetMessageString_02046574((struct Struct_ov002_02157d40_6*)messageWindow, 2, ((struct Struct_ov002_02157d40_17*)currentLeader)->pBaseStats_134_);
#if !defined(jpn)
                        InitMemberNoun_020e4c74(menu->unknown_14_, (GameObject*)(Struct_ov002_02157d40*)((GameState*)gameState)->GetUnknownGameObject());
                        *(void**)(messageWindow + 0x10) = menu->unknown_14_;
#endif
                    }
                    AppendText_02042058((char*)(actionTablesOrBuffer + RG(0x860, 0x700)), (const char*)((int)((StringList*)((struct Struct_0201099c_3*)(menu->unknown_20_)))->GetString(0x2333)));
                    AppendText_02042058((char*)(actionTablesOrBuffer + RG(0x860, 0x700)), (const char*)((int)((StringList*)((struct Struct_0201099c_3*)(menu->unknown_20_)))->GetString(8)));
                    if (memberCount == 1) {
                        AppendText_02042058((char*)(actionTablesOrBuffer + RG(0x860, 0x700)), (const char*)((int)((StringList*)((struct Struct_0201099c_3*)(menu->unknown_20_)))->GetString(0x2334)));
                    } else {
                        AppendText_02042058((char*)(actionTablesOrBuffer + RG(0x860, 0x700)), (const char*)((int)((StringList*)((struct Struct_0201099c_3*)(menu->unknown_20_)))->GetString(0x2335)));
                    }
                    FMT(messageWindow, 0xc, (int)(actionTablesOrBuffer + RG(0x860, 0x700)), menu->unknown_1bd0_);
                }
                menu->unknown_1c31_ = 1;
                memcpy(menu->unknown_1bd4_, menu->unknown_1bd0_, RG(0x960, 0x800));
                menu->pendingMessageId_2488_ = -1;
                menu->hasPendingMessage_248a_ = 0;
            }
        } else if (menu->unknown_1c26_ == 0xca) {
            if (SendPartyToTemple_ov017_0219ff58(gameResources, 1, 0, 0) != 0) {
                isClosingMenu = 1;
                QueueTeleportTask_ov017_021acd30((char*)gameResources, 0, 0, 0);
            } else {
                ((SafeAllocator*)menu->listAllocator_8a0_)->Reset();
                menu->pDestinationList_2474_ = (struct Struct_ov002_02157634_6*)((SafeAllocator*)menu->listAllocator_8a0_)->Allocate(0x10);
                func_020a8170(menu->pDestinationList_2474_);
                func_020a818c(menu->pDestinationList_2474_, menu->listAllocator_8a0_);
                func_020a8304(menu->pDestinationList_2474_);
                if (menu->pDestinationList_2474_->entryCount_c_ == 0) {
                    menu->secondMessageId_1c2a_ = -1;
                    menu->hasPendingMessage_248a_ = 1;
                    menu->pendingMessageId_2488_ = 0x2338;
                    ((SafeAllocator*)menu->listAllocator_8a0_)->Reset();
                    menu->pDestinationList_2474_ = 0;
                } else {
                    menu->activeWindowId_1bb8_ = ST(0x14);
                    menu->step_1bc0_ = 0;
                    return;
                }
            }
        } else if (menu->unknown_1c26_ == 0xcf) {
            unsigned char* gameResources = (unsigned char*)GetGameResources();
            unsigned char* queue;
            unsigned char* node = *(unsigned char**)(gameResources + RG(0x3bac, 0x398c));
            queue = *(unsigned char**)(gameResources + RG(0x36fc, 0x34ec));
            if (node[2] == 0) {
                func_ov017_021c2744((struct Struct_ov002_02157d40_13*)node);
                *(int*)(node + 0x14) = member->objectIndex_4_;
                InsertAfterQueueHead_02046a3c((struct Struct_ov002_02157d40_9*)queue, (struct Struct_ov002_02157d40_10*)node);
            }
            menu->activeWindowId_1bb8_ = ST(0x2b);
            menu->nextWindowId_1bbc_ = ST(0x2b);
            return;
        } else if (menu->unknown_1c26_ == 0xd0) {
            unsigned char* messageWindow = (unsigned char*)GetMessageWindow_020421a0();
            memset(menu->unknown_1bd0_, 0, RG(0x960, 0x800));
            actionTablesOrBuffer = menu->unknown_1bd0_;
            struct Struct_ov002_02157d40_17* member = (struct Struct_ov002_02157d40_17*)(Struct_ov002_02157d40*)GetPartyMemberBaseByIndex_0200ff1c((GameState*)gameState, menu->holderIndex_1c20_);
            if (member != 0) {
                ClearMessageParams_02046380(messageWindow);
                SetMessageString_02046574((struct Struct_ov002_02157d40_6*)messageWindow, 0, member->pBaseStats_134_);
#if !defined(jpn)
                InitPartyMemberNoun_020e4bf4(menu->unknown_8_, menu->holderIndex_1c20_);
                *(void**)messageWindow = menu->unknown_8_;
#endif
                FMT(messageWindow, 0xc, ((int)((StringList*)((struct Struct_0201099c_3*)(menu->unknown_20_)))->GetString(0x7537)), (char*)(actionTablesOrBuffer + RG(0x860, 0x700)));
                AppendText_02042058(menu->unknown_1bd0_, (const char*)(actionTablesOrBuffer + RG(0x860, 0x700)));
            }
            __clear(scratch.partyOrder_10_, 4);
            int memberCount = GetPartyOrder_020114ec((char*)gameState, scratch.partyOrder_10_);
            int* levelEntries = scratch.levelEntries_104_;
            int i;
            for (i = 0; i < memberCount; i++) {
                struct Struct_ov002_02157d40_17* partyMember = (struct Struct_ov002_02157d40_17*)(Struct_ov002_02157d40*)GetPartyMemberBaseByIndex_0200ff1c((GameState*)gameState, scratch.partyOrder_10_[i]);
                if (partyMember == 0) {
                    continue;
                }
                struct Struct_ov002_02157d40_16* memberData = partyMember->pPartyMemberData_150_;
                int isNPCCompanion;
                if (memberData != 0) {
                    isNPCCompanion = memberData->npcCompanion_56b_.npcCompanionKind_0_0_ != 0;
                } else {
                    isNPCCompanion = 0;
                }
                if (isNPCCompanion) {
                    continue;
                }
                ClearMessageParams_02046380(messageWindow);
                SetMessageString_02046574((struct Struct_ov002_02157d40_6*)messageWindow, 0, partyMember->pBaseStats_134_);
#if !defined(jpn)
                InitPartyMemberNoun_020e4bf4(menu->unknown_8_, scratch.partyOrder_10_[i]);
                *(void**)messageWindow = menu->unknown_8_;
#endif
                int messageId;
                if (GetLevel_0202053c((void*)partyMember) == 0x63) {
                    messageId = 0x7539;
                } else {
                    BackgroundLoader::AddLockGlobal();
                    memberData = partyMember->pPartyMemberData_150_;
                    sprintf(scratch.path_a0_, (const char*)&data_ov002_0216cf51, memberData->vocation_950_);
                    void* scriptData = LoadFileIntoMemory(scratch.path_a0_, &g_fileScratchSpace, &scratch.scriptSize_c_);
                    ClearLevelEntries_0208247c(scratch.levelEntries_104_);
                    if (scriptData != 0) {
                        ReadLevelEntries_02082490(scratch.levelEntries_104_, scriptData, scratch.scriptSize_c_, GetLevel_0202053c((void*)partyMember) + 1, 0);
                    }
                    BackgroundLoader::RemoveLockGlobal();
                    int experienceNeeded = *levelEntries - inline_ov002_02157d40_3(partyMember->pPartyMemberData_150_);
                    if (experienceNeeded <= 0) {
                        messageId = 0x753a;
                    } else {
                        SetMessageNumber_020465c0((struct Struct_ov002_02157d40_2*)messageWindow, 0, experienceNeeded);
                        SetMessageNumberWidth_020465f0(messageWindow, 0, 0);
                        messageId = 0x7538;
                    }
                }
                memset(actionTablesOrBuffer + RG(0x860, 0x700), 0, 0x100);
                FMT(messageWindow, 0xc, ((int)((StringList*)((struct Struct_0201099c_3*)(menu->unknown_20_)))->GetString(messageId)), (char*)(actionTablesOrBuffer + RG(0x860, 0x700)));
                AppendText_02042058(menu->unknown_1bd0_, (const char*)((int)((StringList*)((struct Struct_0201099c_3*)(menu->unknown_20_)))->GetString(8)));
                AppendText_02042058(menu->unknown_1bd0_, (const char*)(actionTablesOrBuffer + RG(0x860, 0x700)));
            }
            menu->unknown_1c31_ = 1;
            memcpy(menu->unknown_1bd4_, menu->unknown_1bd0_, RG(0x960, 0x800));
            menu->pendingMessageId_2488_ = -1;
            menu->hasPendingMessage_248a_ = 0;
            isClosingMenu = 1;
        } else if (menu->unknown_1c26_ == 0xd1) {
            menu->activeWindowId_1bb8_ = ST(7);
            isChoosingTarget = 1;
        } else if (menu->unknown_1c26_ == 0xd2) {
            menu->unknown_248b_ = 1;
            unsigned char* queue;
            unsigned char* node = *(unsigned char**)((unsigned char*)gameResources + RG(0x3ba8, 0x3988));
            queue = *(unsigned char**)((unsigned char*)gameResources + RG(0x36fc, 0x34ec));
            func_ov017_021c2688(node);
            node[0xc] = menu->holderIndex_1c20_;
            InsertAfterQueueHead_02046a3c((struct Struct_ov002_02157d40_9*)queue, (struct Struct_ov002_02157d40_10*)node);
            menu->activeWindowId_1bb8_ = ST(0x2b);
            menu->nextWindowId_1bbc_ = ST(0x2b);
            return;
        } else if (menu->unknown_1c26_ == 0xd5) {
            unsigned char* subScreenDisplay = *(unsigned char**)((unsigned char*)GetGameResources() + RG(0x36d0, 0x34c0));
            menu->messageId_1c28_ = 0x7543;
            isCastDone = 1;
            if (IsLocalWirelessGuest_0202c540(wireless) != 0 && func_0201b588(*zone) == 0) {
                menu->hasPendingMessage_248a_ = 1;
                menu->pendingMessageId_2488_ = 0x7548;
                isCastDone = 0;
            } else if (func_0202663c(subScreenDisplay) == 0) {
                func_ov016_0218b5c0(0, -1);
                menu->targetIndex_1c21_ = menu->holderIndex_1c20_;
                StartTreasureMarkerLoad_02026678((char*)subScreenDisplay);
            } else {
                menu->hasPendingMessage_248a_ = 1;
                menu->pendingMessageId_2488_ = 0x232b;
                menu->activeWindowId_1bb8_ = ST(0x26);
                menu->nextWindowId_1bbc_ = ST(0x11);
                isCastDone = 0;
            }
            isClosingMenu = 1;
        } else if (menu->unknown_1c26_ == 0xd3) {
            int hasTreasureData = 1;
            unsigned char* subScreenDisplay = *(unsigned char**)((unsigned char*)GetGameResources() + RG(0x36d0, 0x34c0));
            menu->treasureCount_2490_ = 0;
            menu->remainingTreasureCount_2494_ = 0;
            isCastDone = hasTreasureData;
            menu->hasPendingMessage_248a_ = isCastDone;
            menu->messageId_1c28_ = 0x7544;
            if (IsLocalWirelessGuest_0202c540(wireless) != 0) {
                menu->pendingMessageId_2488_ = 0x7549;
                isCastDone = 0;
            } else {
                if (func_0201b5b0(*zone) != 0) {
                    hasTreasureData = 0;
                } else if (func_0202663c(subScreenDisplay) != 0) {
                    menu->treasureCount_2490_ = func_02026a28((struct Struct_ov002_02157d40_11*)subScreenDisplay);
                    menu->remainingTreasureCount_2494_ = func_02026abc((struct Struct_ov002_02157d40_12*)subScreenDisplay);
                } else {
                    ClearTreasureMarkers_02026644((char*)subScreenDisplay);
                    BackgroundLoader::AddLockGlobal();
                    scratch.fileSize_8_ = 0;
                    void* treasureData = LoadFileIntoMemory((const char*)&data_ov002_0216cf66, &g_fileScratchSpace, &scratch.fileSize_8_);
                    if (LoadTreasureMarkers_02026780(subScreenDisplay, treasureData, scratch.fileSize_8_) == 0) {
                        hasTreasureData = 0;
                    } else {
                        func_02026a78((char*)subScreenDisplay);
                        menu->treasureCount_2490_ = func_02026a28((struct Struct_ov002_02157d40_11*)subScreenDisplay);
                        menu->remainingTreasureCount_2494_ = func_02026abc((struct Struct_ov002_02157d40_12*)subScreenDisplay);
                    }
                    BackgroundLoader::RemoveLockGlobal();
                }
                if (hasTreasureData) {
                    if (menu->treasureCount_2490_ > 0 && menu->remainingTreasureCount_2494_ == 0) {
                        menu->pendingMessageId_2488_ = 0x7546;
                        isClosingMenu = 1;
                    } else if (*(int*)&menu->treasureCount_2490_ > 0) {
                        menu->pendingMessageId_2488_ = 0x7545;
                        isClosingMenu = 1;
                    } else {
                        menu->pendingMessageId_2488_ = 0x7547;
                    }
                } else {
                    menu->pendingMessageId_2488_ = 0x232b;
                    isCastDone = 0;
                }
            }
            menu->activeWindowId_1bb8_ = ST(0x26);
            menu->nextWindowId_1bbc_ = ST(0x26);
        } else if (menu->unknown_1c26_ == 0xce) {
            unsigned char* gameResources = (unsigned char*)GetGameResources();
            unsigned char* queue;
            unsigned char* node = *(unsigned char**)(gameResources + RG(0x3bb0, 0x3990));
            queue = *(unsigned char**)(gameResources + RG(0x36fc, 0x34ec));
            if (node[2] == 0) {
                ResetSafePassageTask_ov017_021c2b28(node, 0, member->objectIndex_4_);
                InsertAfterQueueHead_02046a3c((struct Struct_ov002_02157d40_9*)queue, (struct Struct_ov002_02157d40_10*)node);
            }
            menu->messageId_1c28_ = 0x233c;
            isCastDone = 1;
            isClosingMenu = 1;
            menu->targetIndex_1c21_ = menu->holderIndex_1c20_;
        } else if (menu->unknown_1c26_ == 0xa2 || menu->unknown_1c26_ == 0xa4) {
            menu->targetIndex_1c21_ = menu->holderIndex_1c20_;
            int castResult = 0;
            struct Struct_ov002_02157634_8* actionData = (struct Struct_ov002_02157634_8*)FindActionData_02079e2c(actionTablesOrBuffer, menu->unknown_1c26_);
            if (actionData != 0 && (actionData->usableContexts_9_2_ & 1)) {
                func_ov016_0218b5c0(castResult, -1);
                InitFieldActionRequest_ov002_02157ce0((char*)&scratch.request_64_);
                InitFieldActionRequest_ov002_02157ce0((char*)&scratch.request_64_);
                scratch.request_64_.actionId_0_ = menu->unknown_1c26_;
                scratch.request_64_.casterIndex_2_ = menu->holderIndex_1c20_;
                scratch.request_64_.targetCount_3_ = 1;
                scratch.request_64_.targetIndices_4_[0] = menu->targetIndex_1c21_;
                ResetActionContext_ov002_021536e0(&scratch.actionContext_4_);
                scratch.actionContext_4_ = actionTablesOrBuffer;
                castResult = ApplyFieldActionEffects_ov002_021536ec(&scratch.actionContext_4_, &scratch.request_64_, castResult);
            }
            if (menu->unknown_1c26_ == 0xa2) {
                menu->messageId_1c28_ = 0x754c;
            } else if (menu->unknown_1c26_ == 0xa4) {
                menu->messageId_1c28_ = 0x754b;
            }
            menu->secondMessageId_1c2a_ = -1;
            if (castResult != 0) {
                menu->hasPendingMessage_248a_ = 1;
                if (menu->unknown_1c26_ == 0xa2) {
                    menu->pendingMessageId_2488_ = 0x754d;
                    menu->unknown_248c_ = 1;
                } else if (menu->unknown_1c26_ == 0xa4) {
                    menu->pendingMessageId_2488_ = 0x232c;
                    menu->unknown_248c_ = 1;
                }
                SpendMP_02048350((struct Struct_ov002_02157d40_8*)member, actionData->mpCost_8_0_);
                if (IsLocalWirelessOn_0202b7d8(wireless) != 0) {
                    QueuePartyMemberStatusPacket_ov017_021c9e00(menu->holderIndex_1c20_, 0, 0, 1);
                }
            } else {
                menu->hasPendingMessage_248a_ = 1;
                menu->pendingMessageId_2488_ = 0x232b;
            }
        } else {
            menu->secondMessageId_1c2a_ = -1;
            menu->hasPendingMessage_248a_ = 1;
            menu->pendingMessageId_2488_ = 0x232b;
        }
        menu->step_1bc0_ = 0;
        if (isClosingMenu != 0) {
            PlaySoundEffect_0205eaa0((struct Struct_ov002_02157d40_7*)&gSoundEffectManager_02108760, 0x64, 0);
            menu->activeWindowId_1bb8_ = ST(0x26);
            menu->nextWindowId_1bbc_ = ST(0x2b);
            if (menu->unknown_1c26_ == 0xd7) {
                menu->activeWindowId_1bb8_ = ST(0x2b);
            }
        } else if (isChoosingTarget == 0) {
            PlaySoundEffect_0205eaa0((struct Struct_ov002_02157d40_7*)&gSoundEffectManager_02108760, 0x64, 0);
            menu->activeWindowId_1bb8_ = ST(0x26);
            menu->nextWindowId_1bbc_ = ST(0x11);
        }
    } else if (menu->activeWindowId_1bb8_ == ST(7)) {
        menu->isTargetPositionWatched_2522_ = 0;
        menu->hasTargetMoved_2523_ = 0;
        memset(menu->targetPosition_2524_, 0, 0xc);
        int castResult = 0;
        menu->unknown_2530_ = castResult;
        menu->hasPendingMessage_248a_ = 1;
        menu->pendingMessageId_2488_ = -1;
        menu->secondMessageId_1c2a_ = -1;
        InitFieldActionRequest_ov002_02157ce0((char*)&scratch.request_28_);
        InitFieldActionRequest_ov002_02157ce0((char*)&scratch.request_28_);
        scratch.request_28_.actionId_0_ = menu->unknown_1c26_;
        scratch.request_28_.casterIndex_2_ = menu->holderIndex_1c20_;
        scratch.request_28_.targetCount_3_ = 1;
        scratch.request_28_.targetIndices_4_[0] = menu->targetIndex_1c21_;
        struct Struct_ov002_02157634_8* actionData = (struct Struct_ov002_02157634_8*)FindActionData_02079e2c(actionTablesOrBuffer, menu->unknown_1c26_);
        if (actionData != 0 && (actionData->usableContexts_9_2_ & 1)) {
            func_ov016_0218b5c0(0, -1);
            ResetActionContext_ov002_021536e0(&scratch.actionContext_0_);
            scratch.actionContext_0_ = actionTablesOrBuffer;
            castResult = ApplyFieldActionEffects_ov002_021536ec(&scratch.actionContext_0_, &scratch.request_28_, 0);
        }
        int hasTargetOutsideParty = 0;
        struct Struct_ov002_02157634_3* effectResults = scratch.request_28_.effectResults_8_;
        struct Struct_ov002_02157634_3* addedEffectResults = scratch.request_28_.addedEffectResults_20_;
        int i;
        for (i = 0; i < scratch.request_28_.targetCount_3_; i++) {
            struct Struct_ov002_02157634_3* effectResult = &effectResults[i];
            struct Struct_ov002_02157634_3* addedEffectResult;
            if (effectResult->isReplyPending_4_ != 0 || (addedEffectResult = &addedEffectResults[i])->isReplyPending_4_ != 0) {
                hasTargetOutsideParty = 1;
                break;
            }
        }
        if (hasTargetOutsideParty) {
            func_ov002_0216c42c(menu, &scratch.request_28_, actionData);
            menu->isItemRequest_1cc6_ = 0;
            menu->isFieldActionRequest_1cc7_ = 1;
            InitFieldActionRequest_ov002_02157ce0((char*)(menu->request_1cc8_));
            memcpy(menu->request_1cc8_, &scratch.request_28_, 0x3c);
            menu->messageId_1c28_ = -1;
            menu->secondMessageId_1c2a_ = -1;
            menu->activeWindowId_1bb8_ = ST(0x26);
            menu->nextWindowId_1bbc_ = ST(0x26);
            menu->pendingMessageId_2488_ = -1;
            menu->hasPendingMessage_248a_ = 0;
            menu->isAwaitingReply_1c7a_ = 1;
            menu->replyStep_1c7b_ = 0x14;
            menu->waitTimeRemaining_1c74_ = 0x1e;
            menu->step_1bc0_ = 0;
            return;
        }
        if (menu->unknown_1c26_ == 0xd1) {
            if (IsLocalWirelessOn_0202b7d8((int*)func_0202ae18()) != 0) {
                int isTargetNotInList = 1;
                int i;
                for (i = 0; i < menu->unknown_1c38_; i++) {
                    if (menu->targetIndex_1c21_ == menu->unknown_1c3c_[i]) {
                        isTargetNotInList = 0;
                    }
                }
                if (isTargetNotInList) {
                    func_ov016_0218b5c0(0, -1);
                    func_ov017_021d27a0(1, menu->holderIndex_1c20_, menu->targetIndex_1c21_);
                    PlaySoundEffect_0205eaa0((struct Struct_ov002_02157d40_7*)&gSoundEffectManager_02108760, 0x64, 0);
                    menu->messageId_1c28_ = 0x7536;
                    menu->secondMessageId_1c2a_ = -1;
                    menu->activeWindowId_1bb8_ = ST(0x26);
                    menu->nextWindowId_1bbc_ = ST(0x26);
                    menu->pendingMessageId_2488_ = -1;
                    menu->hasPendingMessage_248a_ = 0;
                    menu->isAwaitingReply_1c7a_ = 1;
                    menu->replyStep_1c7b_ = 0xa;
                    menu->waitTimeRemaining_1c74_ = 0x12c;
                    menu->step_1bc0_ = 0;
                    return;
                }
            }
            ReleaseWirelessLock_020e3428(GetWirelessLockTable_020e2ff8(), 1);
            menu->messageId_1c28_ = 0x7535;
            menu->secondMessageId_1c2a_ = -1;
            int isCursed = 0;
            struct Struct_ov002_02157d40_17* target = (struct Struct_ov002_02157d40_17*)(Struct_ov002_02157d40*)GetPartyMemberBaseByIndex_0200ff1c((GameState*)gameState, menu->targetIndex_1c21_);
            if (target != 0 && (*target->pStatus_130_ & 4)) {
                isCursed = 1;
            }
            if (isCursed) {
                int* wireless = (int*)func_0202ae18();
                ClearStatusFlags_02048418((unsigned char*)target, 4);
                if (IsLocalWirelessOn_0202b7d8(wireless) != 0) {
                    QueuePartyMemberStatusPacket_ov017_021c9e00(menu->targetIndex_1c21_, 0, 0, 1);
                }
                unsigned char* party = (unsigned char*)GetParty_02010828((GameState*)gameState);
                scratch.slotTable_1c_ = *(struct Struct_ov002_02157d40_20*)&data_ov002_0216c992;
                int hasReturnedItem = 0;
                int i;
                for (i = 0; i < 0xb; i++) {
                    if (i == 2 || i == 3 || i == 4) {
                        continue;
                    }
                    struct Struct_ov002_02157d40_15* equipment = &target->pPartyMemberData_150_->equipment_194_[(unsigned char)i];
                    if (equipment == 0) {
                        continue;
                    }
                    if (equipment->isCursed_a_2_ == 0) {
                        continue;
                    }
                    AddEquipmentToBag_0207c378(party + 0x1d4, equipment->itemId_18_, 1, equipment->category_8_0_);
                    SetEquippedItem_02052d7c((void*)target, scratch.slotTable_1c_.slots_0_[i], -1);
                    hasReturnedItem = 1;
                }
                if (hasReturnedItem) {
                    if (IsLocalWirelessOn_0202b7d8(wireless) != 0) {
                        SendPartyMemberEquippedItems_ov017_021c3fb4(menu->targetIndex_1c21_, 1);
                        SendPartyMemberBodyAppearance_ov017_021c4418(menu->targetIndex_1c21_, -1);
                    }
                    void* gameResources = GetGameResources();
                    BackgroundLoader::GetInstance();
                    QueuePartyMemberModelLoad_ov017_0218f5a4(gameResources, menu->targetIndex_1c21_, 1, 0, 0);
                }
                menu->pendingMessageId_2488_ = -1;
                menu->hasPendingMessage_248a_ = 0;
                isCastDone = 1;
            } else {
                menu->pendingMessageId_2488_ = 0x232b;
                menu->hasPendingMessage_248a_ = 1;
            }
        } else {
            ReleaseWirelessLock_020e3428(GetWirelessLockTable_020e2ff8(), 1);
            struct Struct_ov002_02157d40_17* target = (struct Struct_ov002_02157d40_17*)(Struct_ov002_02157d40*)((GameState*)gameState)->GetPartyMemberByIndex(menu->targetIndex_1c21_);
            if (castResult != 0) {
                if (menu->unknown_1c26_ == 0x1e || menu->unknown_1c26_ == 0x1f || menu->unknown_1c26_ == 0x20 || menu->unknown_1c26_ == 0x21) {
                    menu->pendingMessageId_2488_ = 0x232c;
                    isCastDone = 1;
                } else if (menu->unknown_1c26_ == 0x23) {
                    menu->pendingMessageId_2488_ = 0x794b;
                    isCastDone = 1;
                } else if (menu->unknown_1c26_ == 0x27 || menu->unknown_1c26_ == 0x26) {
                    menu->pendingMessageId_2488_ = 0x2336;
                    isCastDone = 1;
                }
            } else {
                int isDead = (*target->pStatus_130_ & 1) != 0;
                if (isDead) {
                    if (menu->unknown_1c26_ == 0x26) {
                        menu->pendingMessageId_2488_ = 0x2337;
                        isCastDone = 1;
                    } else {
                        menu->pendingMessageId_2488_ = 0x232b;
                    }
                } else {
                    menu->messageId_1c28_ = 0x2333;
                    menu->pendingMessageId_2488_ = 0x2334;
                }
            }
        }
        PlaySoundEffect_0205eaa0((struct Struct_ov002_02157d40_7*)&gSoundEffectManager_02108760, 0x64, 0);
        menu->activeWindowId_1bb8_ = ST(0x26);
        menu->nextWindowId_1bbc_ = ST(0x11);
        menu->step_1bc0_ = 0;
    }
    if (isCastDone != 0) {
        SpendMP_02048350((struct Struct_ov002_02157d40_8*)member, actionData->mpCost_8_0_);
        if (IsLocalWirelessOn_0202b7d8(wireless) != 0) {
            QueuePartyMemberStatusPacket_ov017_021c9e00(menu->holderIndex_1c20_, 0, 0, 1);
        }
    }
}
