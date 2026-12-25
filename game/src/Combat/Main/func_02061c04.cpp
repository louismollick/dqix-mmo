#include <globaldefs.h>
#include "Combat/CombatantRecovery.h"
#include "GameState/Field3b0.h"
#include "GameState/BattleRecordSnapshot.h"
#include "World/ZoneChest.h"
#include "Resource/GameResources.h"
#include "Filesystem/FileIO.h"

#if defined(jpn)
#define func_0208a9b4 func_0208b2a8
#endif

#if defined(jpn)
#define func_ov017_021b8478 func_ov017_021b8988
#endif

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

extern "C" void SetFlag_0206df6c(void *flagManager, unsigned char *flags, int flagIndex, int isSet);
extern "C" void *func_0202ae18(void);
extern "C" int IsLocalWirelessOn_0202b7d8(int *wireless);
struct LocalWireless_0202c1a4;
extern "C" int GetOwnProtagonistObjectIndex_0202c1a4(LocalWireless_0202c1a4 *wireless);
extern "C" void SendFlagManagerChange_ov017_021d0924(int changeType, int slot, int index, int value);
extern "C" void func_0206ece8(int arg0, int arg1, unsigned char *arg2, unsigned arg3);
extern "C" int IsNotLocalWirelessGuest_0202c508(void *wireless);
extern "C" void *GetZone3D_02012fe4(void);
extern "C" void *GetFirstZoneFeatureOfType_0201e838(unsigned char *zoneFeatures, unsigned type);
struct Struct_02061c04_25;
struct Struct_02061c04_26;
extern "C" void DeferTriggerAction_0206445c(int flagManager, Struct_02061c04_25 *action, Struct_02061c04_26 *triggerResult);
extern "C" void SendDayTimer_ov017_021cdaa0();
extern "C" void *GetQuestManager_02094d6c(void);
extern "C" int func_020961b0(void *arg0, int arg1);
extern "C" int func_0206dfb0(int arg0, unsigned char *arg1, int arg2);
struct Struct_02061c04_7;
extern "C" void func_020d9ae8(Struct_02061c04_7 *arg0, int arg1);
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
extern "C" void AppendToQueue_020469b4(Queue_0201bdac_2 *queue, QueueNode_0201bdac *node);
extern "C" void SetQuestState_0206e164(void *flagManager, int questId, int state);
struct QuestManager_0205faf4_7;
extern "C" void *FindAcceptedQuest_02096134(QuestManager_0205faf4_7 *questManager, int questId);
extern "C" void func_0206eb64(unsigned char *arg0, int arg1, int arg2);
extern "C" void func_ov017_021c1a98(void *arg0, int arg1);
extern "C" void LearnSkillEntry_02083acc(unsigned char*, int);
extern "C" void LearnSpell_02083b60(unsigned char*, int);
extern "C" void func_020ae6e8(int arg0);
extern "C" void func_020ae730(int arg0);
extern "C" void func_020ae7d4(int arg0);
extern "C" void func_020ae880(int arg0);
extern "C" void SendReturnZone_ov017_021d0d58();
struct Queue_02038598_5;
extern "C" int IsTypeInQueue_02046b60(Queue_02038598_5*, int);
extern "C" void *func_ov017_021b8478(void *arg0);
extern "C" int IsScriptedBattle_020a3694(int*);
struct Struct_02061c04_8;
extern "C" void ResetPartyHPToOneTask_ov017_021aa16c(Struct_02061c04_8*);
struct Queue_020469f8;
struct QueueNode_020469f8_2;
extern "C" void PrependToQueue_020469f8(Queue_020469f8*, QueueNode_020469f8_2*);
extern "C" void QueueStarflightBoardingTask_ov017_021a6b9c(void*, int);
extern "C" void * func_02064904(void*, int, unsigned int);
extern "C" void ResetFieldMenuTask_ov017_021a5568(void *fieldMenuTask);
extern "C" void func_ov017_021a55a4(unsigned char*, unsigned char, unsigned char);
void *GetBTRandom();
struct Random;
int NextRandomBetween(Random*, int, int);
int NextRandomMax(Random*, int);
extern short data_020e7de8[14];
extern "C" void *memmove(void *arg0, const void *arg1, unsigned int arg2);
struct Struct_02061c04_10 {
    short zoneId_0_, eventId_2_, syncEventId_4_, doneFlagOffset_6_;
    unsigned char unknown_8_;
    short alternateZoneId_a_;
    signed char targetPlayerIndex_c_;
    float dayTimer_10_;
};
extern "C" void func_ov017_021cd6d8(Struct_02061c04_10 *arg0);
extern "C" void ShakeCamera_0202ea10(unsigned char*, int, int);
extern "C" void func_0202ea3c(unsigned char*);
struct Struct_0202ea20;
extern "C" void func_0202ea20(Struct_0202ea20*);
extern "C" void *func_0208a9b4();
extern "C" void UpdateLocalWirelessPlayerCount_0202c288(void);
struct Struct_02061c04_11;
extern "C" void ResetTalkNPCAndReplies_ov017_021b994c(Struct_02061c04_11*);
extern "C" void func_ov017_021d079c(unsigned char, unsigned char, unsigned short);
extern "C" void func_020ae990(int arg0);
extern "C" void func_020aea40(int arg0, int arg1);
extern "C" void RemoveNPCCompanions_ov017_02191484(void *gameResources);
extern "C" void ClearNPCCompanionTable_020d3c08(char*);
struct Struct_02061c04_12;
extern "C" void func_020d3c28(Struct_02061c04_12*);
extern "C" void * func_020d3d78(unsigned char*, int);
extern "C" void QueueNPCCompanionLoad_ov017_021913d0(void *gameResources, int npcCompanionKind);
struct Struct_02061c04_13 { unsigned char unknown_0_0_ : 3; unsigned char unknown_0_3_ : 5; };
extern int data_02108844;
extern "C" void func_ov017_0218b664(char*);
extern "C" void func_ov017_021d0860(int, int, int);
extern "C" void func_ov017_02198f70(void*, int);
extern "C" void QueueRealmOfTheMightyMenuTask_ov017_0219c520(void);
extern "C" void func_ov017_0218d7b0(unsigned char*, char*);
struct Struct_02061c04_14 { unsigned int unknown_0_0_ : 17; unsigned int unknown_2_1_ : 1; };

struct FlagManager_0205faf4_3;
extern "C" int GetQuestState_0206e120(FlagManager_0205faf4_3*, int);
struct Struct_02061c04_15;
extern "C" void func_020d9dec(Struct_02061c04_15*, int);
struct Struct_02061c04_16;
extern "C" void func_020d9fb4(Struct_02061c04_16*, int);
extern "C" void * GetParty_02010828(GameState*);
extern "C" int GetStoryChapter_0201079c(char*);
extern "C" int GetStoryStep_020107d0(char*);
extern "C" int GetStorySubStep_02010804(char*);
extern "C" void ClearStoryChapterFlags_0206e080(char*, int);
extern "C" void ClearStoryStepFlags_0206e0d0(char*, int);
extern "C" void func_0206e348(unsigned char*, int, int);

#if defined(jpn)
#define REGION_VALUE(jpnValue, usaValue) jpnValue
#else
#define REGION_VALUE(jpnValue, usaValue) usaValue
#endif

struct Struct_02061c04_17 { unsigned short unknown_0_, unknown_2_, unknown_4_, unknown_6_, unknown_8_, unknown_a_; unsigned short unknown_c_[8]; };

struct Struct_02061c04_18 { unsigned short unknown_0_0_ : 4; unsigned short unknown_0_4_ : 12; };

extern "C" void func_020732cc(int arg0);
extern "C" void SetStarflightStop_ov017_021d1c2c(unsigned char starflightStop, unsigned short arg1);
extern "C" void SendStarflightDestination_ov017_021d1dc0(unsigned short, int, int*, int, int);
extern AllocatorUnion gMainHeap_02114e20;
extern "C" void *AllocateRoundedSize_02012d88(AllocatorUnion *allocator, unsigned int size);
extern "C" void func_02012da4(AllocatorUnion *arg0, void *arg1);
extern "C" void *func_02086f24(void *arg0, unsigned char arg1, SafeAllocator *arg2);
extern "C" void func_020aee04(unsigned short arg0, unsigned char arg1);
extern struct Struct_02109bf4 {
    char unknown_0_[0xc8];
    unsigned char unknown_c8_0_ : 2;
    unsigned char unknown_c8_2_ : 1;
} gMusicManager_02109bf4;
extern "C" void func_020dac40(void);
extern "C" void * func_02053c6c(unsigned char*);
struct PartyMemberData_02061c04_22;
extern "C" void RemoveHeldItemByIndex_0208386c(PartyMemberData_02061c04_22*, int);
struct ItemBag_02061c04_23;
extern "C" void RemoveItemFromBag_020a0a08(ItemBag_02061c04_23*, int, int);
extern "C" void func_020ae9f0(void);
extern "C" void GetCurrentDate_020cf0fc(int date);
extern "C" void GetCurrentTime_020cf1a8(int time);
extern "C" void func_02095cfc(int, int);
extern "C" int IsLocalWirelessGuest_0202c540(void *wireless);
extern "C" void GetAlchemyCount_020ac0b4(void *count);
struct Struct_02061c04_24;
extern "C" void func_020643e0(Struct_02061c04_24*, Struct_02061c04_24*);
extern "C" int GetDefeatedMonsterListCompletion_020a0870(BattleRecords_02061c04* records);
extern "C" int GetAlchenomiconCompletion_020a090c(BattleRecords_02061c04* records);
extern "C" int GetItemListCompletion_020a08a4(BattleRecords_02061c04* records);
extern "C" int GetWardrobeCompletion_020a08d8(BattleRecords_02061c04* records);

struct Struct_01ff91ac_2 {
    unsigned char unknown_0_[8];
    unsigned int unknown_8_0_ : 17;
    unsigned int unknown_a_1_ : 7;
    unsigned int unknown_b_0_ : 7;
    unsigned int unknown_b_7_ : 1;
    unsigned int unknown_c_0_ : 17;
    unsigned int unknown_e_1_ : 7;
    unsigned int unknown_f_0_ : 7;
    unsigned int unknown_f_7_ : 1;
    unsigned int unknown_10_0_ : 9;
    unsigned int unknown_11_1_ : 14;
    unsigned int unknown_12_7_ : 9;
    unsigned int unknown_14_0_ : 8;
    unsigned int unknown_15_0_ : 14;
    unsigned int unknown_16_6_ : 10;
    unsigned int unknown_18_0_ : 24;
    unsigned int unknown_1b_0_ : 1;
    unsigned int unknown_1b_1_ : 7;
    unsigned int unknown_1c_;
};
struct Struct_01ff91ac_3 { unsigned int unknown_0_0_ : 24; unsigned int unknown_3_0_ : 8; };
struct Struct_01ff91ac_4 { unsigned int unknown_0_0_ : 14; unsigned int unknown_1_6_ : 14; unsigned int unknown_3_4_ : 4; };
struct Struct_01ff91ac_5 { unsigned int unknown_0_0_ : 9; unsigned int unknown_1_1_ : 14; unsigned int unknown_2_7_ : 9; };
extern "C" void *GetNPCManager_0203cf4c(void);
extern "C" void *FindNPCById_0203df78(void *npcManager, int id);
struct NPC_0203e0a0;
extern "C" void * GetNPCPlacement_02040538(NPC_0203e0a0*);
extern "C" void GetCurrentDate_020cf0fc(int date);
extern "C" int GetAlchemyRecipeStates_020ac2d4(int arg0, void *recipeIds, void *states, int count);
extern "C" void SetAlchemyRecipeStates_020ac104(void *scratchBuffer, void *states, int count);
extern "C" void * ResetWingsAndHaloTask_ov017_021bdbf0(unsigned char*);
extern "C" void * ResetGrottoPopupTask_ov017_021beba4(char*);
struct Zone3D_02019508_3;
extern "C" void * FindBMDJEntry_02019508(Zone3D_02019508_3*, int, int);
extern "C" void func_0206ea8c(void *arg0, unsigned char arg1, short arg2, int arg3);
struct BMDJEntry_02013380;
extern "C" void SetBMDJEntryVisible_02013380(BMDJEntry_02013380*, int, int);
extern "C" void DisableInputForDuration_020e1154(void *durationMs);
extern "C" void ResetTreasureMapRewardTask_ov017_021a9bc4(void *task, unsigned char triggerConditionValue);
extern "C" void GenerateTreasureMapReward_ov017_021a9a9c(void *task, unsigned char mapType, unsigned char qualityOrLegacyBossID, unsigned short seedOrLegacyBossLevel, unsigned char mapLocation);
extern "C" void func_ov017_021a8614(void *arg0, short arg1, unsigned short arg2, unsigned short arg3, unsigned short arg4, unsigned short arg5);
extern "C" void func_ov017_021ce110(int arg0, unsigned short arg1, unsigned short arg2, unsigned char arg3);
extern "C" void func_0206e748(void *arg0, int arg1, int arg2, int arg3, int arg4);
struct TriggerArea_02061c04_27;
struct FlagManager_02061c04_28;
extern "C" void AppendTriggerArea_02064af8(FlagManager_02061c04_28*, TriggerArea_02061c04_27*);
struct PartyMember_0205faf4_11;
extern "C" int IsNPCCompanion_02061bd8(PartyMember_0205faf4_11*);
extern "C" void ClearStatusFlags_02048418(unsigned char*, unsigned short);
extern "C" void RebuildFieldPartyOrder_ov017_02191108(void *gameResources, int resumeFollowing, int updatePlayerControl, int clearFollowTrails, int recomputeCameraOffset);
struct Struct_02033b58;
extern "C" void SetMotionKeepingAnimation_02033b58(Struct_02033b58*, unsigned char);
extern "C" void *GetActiveZones_02027ca4(void);
struct ActiveZone_02028bac;
extern "C" void * GetActiveZoneByIndex_02028bac(ActiveZone_02028bac*, int);
extern "C" void DespawnFieldMonster_ov017_021a23b0(void *gameResources, unsigned short fieldMonsterId);
extern "C" void func_ov017_021c9544(int arg0, int arg1, int arg2, int arg3);
extern "C" int GetLocalWirelessState_0202ba00(int *wireless);
extern "C" void AddElapsedPlayTime_020ac4f8(int isMultiplayerTimeIncluded);
extern "C" void SetStoryProgress_02010810(char*, int);
extern "C" int GetStoryProgress_0201081c(char*);

// USA: RunTriggerAction_02061c04
struct Struct_01ff91ac_6 { unsigned int unknown_0_; unsigned short unknown_4_, unknown_6_, unknown_8_; };
struct Struct_ov009_0218aa28 { int unknown_0_, unknown_4_, unknown_8_; };
struct Struct_02061c04_29 { int unknown_0_[3]; };
struct Struct_02061c04_30 { unsigned int unknown_0_0_ : 7; unsigned int unknown_0_7_ : 4; unsigned int unknown_1_3_ : 5;
                          unsigned int unknown_2_0_ : 5; unsigned int unknown_2_5_ : 6; };
union Struct_02061c04_31 { unsigned int unknown_0_; struct { unsigned int unknown_0_0_ : 9; unsigned int unknown_1_1_ : 2; unsigned int unknown_1_3_ : 3; } unknown1_0_; };
struct Struct_02061c04_32 { unsigned int unknown_0_0_ : 10; unsigned int unknown_1_2_ : 1; unsigned int unknown_1_3_ : 21; };
struct Struct_02061c04_33 { unsigned short unknown_0_0_ : 2; unsigned short unknown_0_2_ : 1; unsigned short unknown_0_3_ : 13; };

struct Struct_02061c04_4 { short unknown_0_; unsigned short unknown_2_; unsigned short unknown_4_, unknown_6_, unknown_8_, unknown_a_, unknown_c_, unknown_e_; };

static inline char *inline_02061c04(void *arg0) { return (char *)arg0 + REGION_VALUE(0x2c4, 0x104); }
static inline char *inline_02061c04_2(char *arg0) { return arg0 + REGION_VALUE(0x7000, 0x7400); }
struct Struct_02061c04_5 { char unknown_0_[REGION_VALUE(0x7000, 0x7400)]; };
static inline int inline_02061c04_3(void *arg0) { return *((unsigned char *)arg0 + 0x332); }
static inline int inline_02061c04_4(void *arg0) { return *(unsigned short *)((char *)*(void **)((char *)arg0 + 0x134) + 0x30); }
static inline int inline_01ff91ac() { return 0x6488; }
static inline int inline_02061c04_5(int arg0, int arg1) { return (int)(((long long)arg0 * arg1 + 0x800) >> 12); }
extern "C" ARM int RunTriggerAction_02061c04(void *flagManager, Struct_02061c04_17 *action, void *triggerResult) {
    char var0[REGION_VALUE(0xa4, 0xb8)];
    struct { int unknown_0_, unknown_4_, unknown_8_, unknown_c_; } var1;
    struct { int unknown_0_, unknown_4_, unknown_8_; } var2;
    struct Struct_ov009_0218aa28 var3;
    Struct_02061c04_17 var4;
    Struct_02061c04_17 var5;
    Struct_02061c04_17 var6;
    Struct_02061c04_17 var7;
    Struct_02061c04_17 var8;
    struct Struct_02061c04_10 var9;
    unsigned short var10[14];
    struct { int unknown_0_, unknown_4_, unknown_8_; } var11;
    switch (action->unknown_0_) {
    SafeAllocator var12;
    struct Struct_ov009_0218aa28 var13;
    struct Struct_ov009_0218aa28 var14;
    struct Struct_ov009_0218aa28 var15;
    struct Struct_ov009_0218aa28 var16;
    struct Struct_02061c04_6 {
        short unknown_0_;
        short unknown_2_;
        unsigned int unknown_4_;
        unsigned short unknown_8_, unknown_a_, unknown_c_;
        unsigned char unknown_e_, unknown_f_;
        short unknown_10_;
        unsigned char unknown_12_, unknown_13_;
        struct Struct_02061c04_4 unknown_14_;
        struct Struct_02061c04_30 unknown_24_;
    } var17;
    case 0x64: {
        SetFlag_0206df6c(flagManager, (unsigned char *)flagManager + 0x8c, action->unknown_2_, 1);
        void *var18 = func_0202ae18();
        if (IsLocalWirelessOn_0202b7d8((int *)var18) && !GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4 *)var18))
            SendFlagManagerChange_ov017_021d0924(0, 0, action->unknown_2_, 1);
        return 1;
    }
    case 0x65: {
        SetFlag_0206df6c(flagManager, (unsigned char *)flagManager + 0x8c, action->unknown_2_, 0);
        void *var19 = func_0202ae18();
        if (IsLocalWirelessOn_0202b7d8((int *)var19) && !GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4 *)var19))
            SendFlagManagerChange_ov017_021d0924(0, 0, action->unknown_2_, 0);
        return 1;
    }
    case 0x66: {
        unsigned char var20 = *((unsigned char *)flagManager + 0x332);
        SetFlag_0206df6c(flagManager, (unsigned char *)flagManager + var20 * 0x1c + 3, action->unknown_2_, 1);
        void *var21 = func_0202ae18();
        if (IsLocalWirelessOn_0202b7d8((int *)var21) && !GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4 *)var21))
            SendFlagManagerChange_ov017_021d0924(3, *((unsigned char *)flagManager + 0x332), action->unknown_2_, 1);
        return 1;
    }
    case 0x67: {
        unsigned char var22 = *((unsigned char *)flagManager + 0x332);
        SetFlag_0206df6c(flagManager, (unsigned char *)flagManager + var22 * 0x1c + 3, action->unknown_2_, 0);
        void *var23 = func_0202ae18();
        if (IsLocalWirelessOn_0202b7d8((int *)var23) && !GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4 *)var23))
            SendFlagManagerChange_ov017_021d0924(3, *((unsigned char *)flagManager + 0x332), action->unknown_2_, 0);
        return 1;
    }
    case 0x68: {
        unsigned char var24 = *((unsigned char *)flagManager + 0x332);
        SetFlag_0206df6c(flagManager, (unsigned char *)flagManager + var24 * 0x1c + 0x10, action->unknown_2_, 1);
        void *var25 = func_0202ae18();
        if (IsLocalWirelessOn_0202b7d8((int *)var25) && !GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4 *)var25))
            SendFlagManagerChange_ov017_021d0924(5, *((unsigned char *)flagManager + 0x332), action->unknown_2_, 1);
        return 1;
    }
    case 0x69: {
        unsigned char var26 = *((unsigned char *)flagManager + 0x332);
        SetFlag_0206df6c(flagManager, (unsigned char *)flagManager + var26 * 0x1c + 0x10, action->unknown_2_, 0);
        void *var27 = func_0202ae18();
        if (IsLocalWirelessOn_0202b7d8((int *)var27) && !GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4 *)var27))
            SendFlagManagerChange_ov017_021d0924(5, *((unsigned char *)flagManager + 0x332), action->unknown_2_, 0);
        return 1;
    }
    case 0x6a: {
        void *var28 = GetGameResources();
        unsigned char *var29 = *(unsigned char **)((char *)var28 + 0x4000 + REGION_VALUE(0x214, 0x4c4));
        func_0206ece8((int)var29, action->unknown_2_, var29, 0x80);
        func_0206ece8((int)var29, action->unknown_2_, var29 + 0x80, 0x80);
        return 1;
    }
    case 0x6b: {
        void *var30 = func_0202ae18();
        if (IsNotLocalWirelessGuest_0202c508(var30))
            SetFlag_0206df6c(flagManager, (unsigned char *)flagManager + 0x8c, 0x113a, ((unsigned char *)action)[2] == 0);
        return 1;
    }
    case 0x6c: {
        void *var31 = GetZone3D_02012fe4();
        void *var32 = GetFirstZoneFeatureOfType_0201e838((unsigned char *)((char *)var31 + REGION_VALUE(0x8c, 0x6c)), 2);
        while (var32) {
            if (*((unsigned char *)var32 + 0x2c) == action->unknown_4_ &&
                *((unsigned char *)var32 + 0x2d) == action->unknown_6_ &&
                *(short *)((char *)var32 + 0x20) == (short)action->unknown_2_) {
                Struct_02061c04_18 *var33 = (Struct_02061c04_18 *)((char *)var32 + 0x2e);
                if (!(var33->unknown_0_4_ & 1))
                    var33->unknown_0_4_ |= 4;
            }
            var32 = *(void **)((char *)var32 + 0x70);
        }
        return 1;
    }
    case 0x6d: {
        Zone3D* var34 = (Zone3D*)GetZone3D_02012fe4();
        Struct_020134e0::Struct_02018300* var35 = (Struct_020134e0::Struct_02018300*)GetFirstZoneFeatureOfType_0201e838((unsigned char*)&var34->substruct_6c_, 2);
        while (var35) {
            if (!(var35->typeData_2c_.unknown1_0_.unknown_2_4_ & 1) &&
                var35->typeData_2c_.unknown1_0_.unknown_0_ == action->unknown_4_ &&
                var35->typeData_2c_.unknown1_0_.unknown_1_ == action->unknown_6_ &&
                var35->facing_20_ == (short)action->unknown_2_) {
                OpenDoor_02018300(var34, var35, 1, 1, 1);
            }
            var35 = var35->pNext_70_;
        }
        return 1;
    }
    case 0x99: {
        Zone3D* var36 = (Zone3D*)GetZone3D_02012fe4();
        Struct_020134e0::Struct_02018300* var37 = (Struct_020134e0::Struct_02018300*)GetFirstZoneFeatureOfType_0201e838((unsigned char*)&var36->substruct_6c_, 2);
        while (var37) {
            if (!(var37->typeData_2c_.unknown1_0_.unknown_2_4_ & 1) &&
                var37->typeData_2c_.unknown1_0_.unknown_0_ == action->unknown_4_ &&
                var37->typeData_2c_.unknown1_0_.unknown_1_ == action->unknown_6_ &&
                var37->facing_20_ == (short)action->unknown_2_) {
                var37->typeData_2c_.unknown1_0_.unknown_2_4_ |= 0x100;
                OpenDoor_02018300(var36, var37, 0, 1, 1);
            }
            var37 = var37->pNext_70_;
        }
        return 1;
    }
    case 0x6e: {
        GameState *var38 = GameState::GetInstance();
        var38->SetTimeOfDay((TimeOfDay)action->unknown_2_);
        LightingManager *var39 = LightingManager::GetInstance();
        var39->dayNightTimer_ = var38->GetDayTimer();
        var39->timeOfDayIndex_ = var38->GetTimeOfDay();
        void *var40 = func_0202ae18();
        if (IsNotLocalWirelessGuest_0202c508(var40))
            SendDayTimer_ov017_021cdaa0();
        return 1;
    }
    case 0x72:
        action->unknown_4_ = 1;
        DeferTriggerAction_0206445c((int)flagManager, (Struct_02061c04_25 *)action, (Struct_02061c04_26 *)triggerResult);
        return 1;
    case 0x73:
        action->unknown_4_ = 1;
        DeferTriggerAction_0206445c((int)flagManager, (Struct_02061c04_25 *)action, (Struct_02061c04_26 *)triggerResult);
        return 1;
    case 0x74:
        DeferTriggerAction_0206445c((int)flagManager, (Struct_02061c04_25 *)action, (Struct_02061c04_26 *)triggerResult);
        return 1;
    case 0x75:
        DeferTriggerAction_0206445c((int)flagManager, (Struct_02061c04_25 *)action, (Struct_02061c04_26 *)triggerResult);
        return 1;
    case 0x76:
        DeferTriggerAction_0206445c((int)flagManager, (Struct_02061c04_25 *)action, (Struct_02061c04_26 *)triggerResult);
        return 1;
    case 0x77:
        DeferTriggerAction_0206445c((int)flagManager, (Struct_02061c04_25 *)action, (Struct_02061c04_26 *)triggerResult);
        return 1;
    case 0x78:
        DeferTriggerAction_0206445c((int)flagManager, (Struct_02061c04_25 *)action, (Struct_02061c04_26 *)triggerResult);
        return 1;
    case 0x79: case 0x89: case 0xe1:
        DeferTriggerAction_0206445c((int)flagManager, (Struct_02061c04_25 *)action, (Struct_02061c04_26 *)triggerResult);
        return 1;
    case 0x7a:
        DeferTriggerAction_0206445c((int)flagManager, (Struct_02061c04_25 *)action, (Struct_02061c04_26 *)triggerResult);
        return 1;
    case 0x7b:
        DeferTriggerAction_0206445c((int)flagManager, (Struct_02061c04_25 *)action, (Struct_02061c04_26 *)triggerResult);
        return 1;
    case 0x7c:
        DeferTriggerAction_0206445c((int)flagManager, (Struct_02061c04_25 *)action, (Struct_02061c04_26 *)triggerResult);
        return 1;
    case 0x7d: {
        if (func_020961b0(GetQuestManager_02094d6c(), action->unknown_2_) == 0)
            return 0;
        if (!func_0206dfb0((int)flagManager, (unsigned char *)flagManager + 0x8c, 0x119d)) {
            void *var41 = GetGameResources();
            void *var42 = *(void **)((char *)var41 + 0x3000 + REGION_VALUE(0x4ec, 0x6fc));
            SetFlag_0206df6c(flagManager, (unsigned char *)flagManager + 0x8c, 0x119d, 1);
            void *var43 = *(void **)((char *)var41 + 0x3000 + REGION_VALUE(0x9a0, 0xbc0));
            func_020d9ae8((Struct_02061c04_7 *)var43, 1);
            AppendToQueue_020469b4((Queue_0201bdac_2 *)var42, (QueueNode_0201bdac *)var43);
        }
        return 1;
    }
    case 0x7e: {
        int var44 = GetQuestState_0206e120((FlagManager_0205faf4_3*)flagManager, action->unknown_2_) == 2;
        if (!var44)
            return 1;
        void *var45 = GetGameResources();
        void *var46 = *(void **)((char *)var45 + 0x3000 + REGION_VALUE(0x4ec, 0x6fc));
        void *var47 = *(void **)((char *)var45 + 0x3000 + REGION_VALUE(0x99c, 0xbbc));
        func_020d9dec((Struct_02061c04_15*)var47, 0);
        func_020d9fb4((Struct_02061c04_16*)var47, 0);
        *(int *)((char *)var47 + 0x10) = action->unknown_2_;
        if (*((unsigned char *)var47 + 2) == 0)
            AppendToQueue_020469b4((Queue_0201bdac_2 *)var46, (QueueNode_0201bdac *)var47);
        return 1;
    }
    case 0x7f: {
        GetCurrentDate_020cf0fc((int)&var1);
        GetCurrentTime_020cf1a8((int)&var2);
        var17.unknown_24_.unknown_0_0_ = var1.unknown_0_;
        var17.unknown_24_.unknown_0_7_ = var1.unknown_4_;
        var17.unknown_24_.unknown_1_3_ = var1.unknown_8_;
        var17.unknown_24_.unknown_2_0_ = var2.unknown_0_;
        var17.unknown_24_.unknown_2_5_ = var2.unknown_4_;
        void *var48 = GetQuestManager_02094d6c();
        *(unsigned int *)((char *)var48 + action->unknown_2_ * 4 + 0x178) = *(unsigned int *)&var17.unknown_24_;
        func_02095cfc((int)var48, action->unknown_2_);
        return 1;
    }
    case 0x80:
        DeferTriggerAction_0206445c((int)flagManager, (Struct_02061c04_25 *)action, (Struct_02061c04_26 *)triggerResult);
        return 1;
    case 0x81:
        SetQuestState_0206e164(flagManager, action->unknown_2_, 1);
        return 1;
    case 0x82: {
        void *var49 = func_0202ae18();
        if (IsLocalWirelessOn_0202b7d8((int *)var49)) {
            FindAcceptedQuest_02096134((QuestManager_0205faf4_7 *)GetQuestManager_02094d6c(), action->unknown_2_);
            if (!GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4 *)var49)) {
                if (action->unknown_4_ < 0x400)
                    SendFlagManagerChange_ov017_021d0924(0, 0, action->unknown_4_, 1);
                func_0206eb64((unsigned char *)flagManager, action->unknown_4_, 1);
            } else {
                func_0206eb64((unsigned char *)flagManager, action->unknown_4_, 1);
            }
        } else {
            func_0206eb64((unsigned char *)flagManager, action->unknown_4_, 1);
        }
        return 1;
    }
    case 0x83: {
        void *var50 = func_0202ae18();
        if (IsLocalWirelessOn_0202b7d8((int *)var50)) {
            void *var51 = FindAcceptedQuest_02096134((QuestManager_0205faf4_7 *)GetQuestManager_02094d6c(), action->unknown_2_);
            if (!GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4 *)var50)) {
                if (!(var51 != 0 && ((struct Struct_02061c04_32 *)var51)->unknown_1_2_ == 1) &&
                    action->unknown_4_ < 0x400)
                    SendFlagManagerChange_ov017_021d0924(0, 0, action->unknown_4_, 0);
                func_0206eb64((unsigned char *)flagManager, action->unknown_4_, 0);
            } else {
                if (var51 != 0 && ((struct Struct_02061c04_32 *)var51)->unknown_1_2_ == 1)
                    func_0206eb64((unsigned char *)flagManager, action->unknown_4_, 0);
            }
        } else {
            func_0206eb64((unsigned char *)flagManager, action->unknown_4_, 0);
        }
        return 1;
    }
    case 0x84: {
        GameState *var52 = GameState::GetInstance();
        var17.unknown_14_.unknown_a_ = GetStoryChapter_0201079c((char*)var52);
        var17.unknown_14_.unknown_c_ = GetStoryStep_020107d0((char*)var52);
        var17.unknown_14_.unknown_e_ = GetStorySubStep_02010804((char*)var52);
        DeferTriggerAction_0206445c((int)flagManager, (Struct_02061c04_25 *)action, (Struct_02061c04_26 *)triggerResult);
        if (var17.unknown_14_.unknown_a_ != action->unknown_4_)
            ClearStoryChapterFlags_0206e080((char*)flagManager, *((unsigned char *)flagManager + 0x332));
        if (var17.unknown_14_.unknown_c_ != action->unknown_6_)
            ClearStoryStepFlags_0206e0d0((char*)flagManager, *((unsigned char *)flagManager + 0x332));
        return 1;
    }
    case 0x85: case 0x8a: case 0xe2:
        DeferTriggerAction_0206445c((int)flagManager, (Struct_02061c04_25 *)action, (Struct_02061c04_26 *)triggerResult);
        return 1;
    case 0x86: {
        void *var53 = func_0202ae18();
        if (IsLocalWirelessOn_0202b7d8((int *)var53))
            func_ov017_021ce110((unsigned char)action->unknown_4_, 1, action->unknown_2_, 1);
        switch (action->unknown_4_) {
        case 3:
            SetFlag_0206df6c(flagManager, (unsigned char *)flagManager + 0x8c, action->unknown_2_, 1);
            SendFlagManagerChange_ov017_021d0924(0, 0, action->unknown_2_, 1);
            if (IsLocalWirelessGuest_0202c540(var53))
                func_0206e748(flagManager, 0, 0, action->unknown_2_, 1);
            break;
        case 4: {
            SetFlag_0206df6c(flagManager, (unsigned char *)flagManager + *((unsigned char *)flagManager + 0x332) * 0x1c + 3, action->unknown_2_, 1);
            SendFlagManagerChange_ov017_021d0924(3, *((unsigned char *)flagManager + 0x332), action->unknown_2_, 1);
            if (IsLocalWirelessGuest_0202c540(var53)) {
                int var54 = inline_02061c04_3(flagManager);
                func_0206e748(flagManager, 3, var54, action->unknown_2_, 1);
            }
            break;
        }
        case 5: {
            SetFlag_0206df6c(flagManager, (unsigned char *)flagManager + *((unsigned char *)flagManager + 0x332) * 0x1c + 0x10, action->unknown_2_, 1);
            SendFlagManagerChange_ov017_021d0924(5, *((unsigned char *)flagManager + 0x332), action->unknown_2_, 1);
            if (IsLocalWirelessGuest_0202c540(var53)) {
                int var55 = inline_02061c04_3(flagManager);
                func_0206e748(flagManager, 5, var55, action->unknown_2_, 1);
            }
            break;
        }
        default:
            break;
        }
        return 1;
    }
    case 0x87: {
        void *var56 = func_0202ae18();
        if (IsLocalWirelessOn_0202b7d8((int *)var56))
            func_ov017_021ce110((unsigned char)action->unknown_4_, 0, action->unknown_2_, 1);
        switch (action->unknown_4_) {
        case 3:
            SetFlag_0206df6c(flagManager, (unsigned char *)flagManager + 0x8c, action->unknown_2_, 0);
            SendFlagManagerChange_ov017_021d0924(0, 0, action->unknown_2_, 0);
            if (IsLocalWirelessGuest_0202c540(var56))
                func_0206e748(flagManager, 0, 0, action->unknown_2_, 0);
            break;
        case 4: {
            SetFlag_0206df6c(flagManager, (unsigned char *)flagManager + *((unsigned char *)flagManager + 0x332) * 0x1c + 3, action->unknown_2_, 0);
            SendFlagManagerChange_ov017_021d0924(3, *((unsigned char *)flagManager + 0x332), action->unknown_2_, 0);
            if (IsLocalWirelessGuest_0202c540(var56)) {
                int var57 = inline_02061c04_3(flagManager);
                func_0206e748(flagManager, 3, var57, action->unknown_2_, 0);
            }
            break;
        }
        case 5: {
            SetFlag_0206df6c(flagManager, (unsigned char *)flagManager + *((unsigned char *)flagManager + 0x332) * 0x1c + 0x10, action->unknown_2_, 0);
            SendFlagManagerChange_ov017_021d0924(5, *((unsigned char *)flagManager + 0x332), action->unknown_2_, 0);
            if (IsLocalWirelessGuest_0202c540(var56)) {
                int var58 = inline_02061c04_3(flagManager);
                func_0206e748(flagManager, 5, var58, action->unknown_2_, 0);
            }
            break;
        }
        default:
            break;
        }
        return 1;
    }
    case 0x88: {
        void *var59 = GetZone3D_02012fe4();
        void *var60 = GetFirstZoneFeatureOfType_0201e838((unsigned char *)((char *)var59 + REGION_VALUE(0x8c, 0x6c)), 2);
        while (var60) {
            if (*((unsigned char *)var60 + 0x2c) == action->unknown_4_ &&
                *((unsigned char *)var60 + 0x2d) == action->unknown_6_ &&
                *(short *)((char *)var60 + 0x20) == (short)action->unknown_2_) {
                Struct_02061c04_18 *var61 = (Struct_02061c04_18 *)((char *)var60 + 0x2e);
                var61->unknown_0_4_ &= ~4;
            }
            var60 = *(void **)((char *)var60 + 0x70);
        }
        return 1;
    }
    case 0x8b: {
        GameState *var62 = GameState::GetInstance();
        void *var63 = GetParty_02010828((GameState*)var62);
        unsigned int var64 = *(unsigned int *)((char *)var63 + 0xf6c) + *(unsigned int *)((char *)action + 4);
        *(unsigned int *)((char *)var63 + 0xf6c) = var64;
        if (var64 > 9999999)
            *(unsigned int *)((char *)var63 + 0xf6c) = 9999999;
        return 1;
    }
    case 0x8c: {
        GameState *var65 = GameState::GetInstance();
        void *var66 = GetParty_02010828((GameState*)var65);
        unsigned int var67 = *(unsigned int *)((char *)var66 + 0xf6c);
        unsigned int var68 = *(unsigned int *)((char *)action + 4);
        *(unsigned int *)((char *)var66 + 0xf6c) = (var67 < var68) ? 0 : (var67 - var68);
        return 1;
    }
    case 0x8d:
        DeferTriggerAction_0206445c((int)flagManager, (Struct_02061c04_25 *)action, (Struct_02061c04_26 *)triggerResult);
        return 1;
    case 0x8e:
        func_0206e348((unsigned char*)flagManager, action->unknown_2_, 1);
        return 1;
    case 0x8f: {
        if (action->unknown_2_ == 2)
            return 1;
        void *var69 = GetGameResources();
        void *var70 = ((SafeAllocator *)((char *)var69 + 0x164))->Allocate(0x30);
        if (var70) {
            GetZone3D_02012fe4();
            struct Struct_02061c04_9 { short unknown_0_, unknown_2_; int unknown_4_, unknown_8_, unknown_c_, unknown_10_; int *unknown_14_; } *var71 = (struct Struct_02061c04_9 *)action;
            char *var72 = (char *)var70;
            *(short *)(var72 + 0) = (short)var71->unknown_4_;
            *(int *)(var72 + 0x14) = var71->unknown_8_;
            *(int *)(var72 + 0x1c) = var71->unknown_10_;
            *(int *)(var72 + 0x18) = var71->unknown_c_;
            int *var73 = var71->unknown_14_;
            *(int *)(var72 + 0x20) = var73[1];
            *(int *)(var72 + 0x28) = var73[3];
            *(int *)(var72 + 0x24) = var73[2];
            *(short *)(var72 + 2) = (short)(4096.0f * (3.14159274f * (float)var73[4] / 180.0f));
            short var74 = *(short *)(var72 + 2);
            int var75 = 0x6488;
            if (var74 > var75)
                *(short *)(var72 + 2) -= var75;
            else if (var74 < 0)
                *(short *)(var72 + 2) = var74 + 0x6488;

                var15.unknown_0_ = (*(int *)(var72 + 0x14) + *(int *)(var72 + 0x20)) >> 1;
            var15.unknown_4_ = (*(int *)(var72 + 0x18) + *(int *)(var72 + 0x24)) >> 1;
            var15.unknown_8_ = (*(int *)(var72 + 0x1c) + *(int *)(var72 + 0x28)) >> 1;
            *(struct Struct_02061c04_29 *)&var13 = *(struct Struct_02061c04_29 *)&var15;
            *(int *)(var72 + 4) = var13.unknown_0_;
            *(int *)(var72 + 8) = var13.unknown_4_;
            *(int *)(var72 + 0xc) = var13.unknown_8_;

            var16.unknown_0_ = *(int *)(var72 + 0x14) - *(int *)(var72 + 0x20);
            var16.unknown_4_ = *(int *)(var72 + 0x18) - *(int *)(var72 + 0x24);
            var16.unknown_8_ = *(int *)(var72 + 0x1c) - *(int *)(var72 + 0x28);
            *(struct Struct_02061c04_29 *)&var14 = *(struct Struct_02061c04_29 *)&var16;
            *(struct Struct_02061c04_29 *)&var3 = *(struct Struct_02061c04_29 *)&var14;
            int var76 = var3.unknown_0_ / 2;
            int var77 = var3.unknown_4_ / 2;
            int var78 = inline_02061c04_5(var77, var77);
            int var79 = inline_02061c04_5(var76, var76);
            *(int *)(var72 + 0x10) = var79 + var78;
            *(int *)(var72 + 0x2c) = 0;

            AppendTriggerArea_02064af8((FlagManager_02061c04_28*)flagManager, (TriggerArea_02061c04_27*)var70);
        }
        return 1;
    }
    case 0x90: {
        void *var80 = func_0202ae18();
        if (IsLocalWirelessGuest_0202c540(var80))
            return 1;
        int var81 = GetQuestState_0206e120((FlagManager_0205faf4_3*)flagManager, action->unknown_2_) == 2;
        if (!var81)
            return 1;
        unsigned int *var82 = (unsigned int *)((char *)GetQuestManager_02094d6c() + 4);
        while (var82) {
            union Struct_02061c04_31 *var83 = (union Struct_02061c04_31 *)var82;
            if (var83->unknown1_0_.unknown_0_0_ == (unsigned short)action->unknown_2_) {
                var83->unknown1_0_.unknown_1_3_ = action->unknown_4_;
                break;
            }
            var82 = (unsigned int *)((char *)var82 + 0x10);
        }
        return 1;
    }
    case 0x91:
        DeferTriggerAction_0206445c((int)flagManager, (Struct_02061c04_25 *)action, (Struct_02061c04_26 *)triggerResult);
        return 1;
    case 0x92:
        SetFlag_0206df6c(flagManager, (unsigned char *)flagManager + 0x8c, action->unknown_2_ + 0x776, 1);
        return 1;
    case 0x93:
        SetFlag_0206df6c(flagManager, (unsigned char *)flagManager + 0x8c, action->unknown_2_ + 0x776, 0);
        return 1;
    case 0x94: {
        GameState *var84 = GameState::GetInstance();
        var17.unknown_14_.unknown_4_ = GetStoryChapter_0201079c((char*)var84);
        var17.unknown_14_.unknown_6_ = GetStoryStep_020107d0((char*)var84);
        var17.unknown_14_.unknown_8_ = GetStorySubStep_02010804((char*)var84);
        action->unknown_2_ = 5;
        DeferTriggerAction_0206445c((int)flagManager, (Struct_02061c04_25 *)action, (Struct_02061c04_26 *)triggerResult);
        return 1;
    }
    case 0x95: {
        void *var85 = GetZone3D_02012fe4();
        if (!var85)
            return 0;
        void *var86 = FindBMDJEntry_02019508((Zone3D_02019508_3*)var85, action->unknown_2_, action->unknown_4_);
        if (!var86) {
            func_0206ea8c(flagManager, (unsigned char)action->unknown_2_, (short)(action->unknown_4_ + 0x80), 1);
            func_0206ea8c(flagManager, (unsigned char)action->unknown_2_, (short)action->unknown_4_, 0);
            return 1;
        }
        SetBMDJEntryVisible_02013380((BMDJEntry_02013380*)var86, action->unknown_2_, 0);
        return 1;
    }
    case 0x96: {
        void *var87 = GetZone3D_02012fe4();
        if (!var87)
            return 0;
        void *var88 = FindBMDJEntry_02019508((Zone3D_02019508_3*)var87, action->unknown_2_, action->unknown_4_);
        if (!var88) {
            func_0206ea8c(flagManager, (unsigned char)action->unknown_2_, (short)(action->unknown_4_ + 0x80), 0);
            func_0206ea8c(flagManager, (unsigned char)action->unknown_2_, (short)action->unknown_4_, 1);
            return 1;
        }
        SetBMDJEntryVisible_02013380((BMDJEntry_02013380*)var88, action->unknown_2_, 1);
        return 1;
    }
    case 0x97: {
        void *var89 = GetGameResources();
        void *var90 = *(void **)((char *)var89 + 0x3000 + REGION_VALUE(0x4ec, 0x6fc));
        void *var91 = *(void **)((char *)var89 + 0x3000 + REGION_VALUE(0x940, 0xb60));
        ResetWingsAndHaloTask_ov017_021bdbf0((unsigned char*)var91);
        *((unsigned char *)var91 + 0x11) = action->unknown_2_;
        PrependToQueue_020469f8((Queue_020469f8*)var90, (QueueNode_020469f8_2*)var91);
        return 1;
    }
    case 0x9b: {
        var4.unknown_0_ = 0x68;
        var4.unknown_2_ = action->unknown_4_;
        RunTriggerAction_02061c04(flagManager, &var4, triggerResult);
        DeferTriggerAction_0206445c((int)flagManager, (Struct_02061c04_25 *)action, (Struct_02061c04_26 *)triggerResult);
        return 1;
    }
    case 0x9c: {
        var5.unknown_0_ = 0x7f;
        var5.unknown_2_ = action->unknown_2_;
        RunTriggerAction_02061c04(flagManager, &var5, triggerResult);
        DeferTriggerAction_0206445c((int)flagManager, (Struct_02061c04_25 *)action, (Struct_02061c04_26 *)triggerResult);
        return 1;
    }
    case 0x9d: {
        switch ((short)action->unknown_4_) {
        case 0: var6.unknown_0_ = 0x7d; break;
        case 2: var6.unknown_0_ = 0x7f; break;
        case 3: var6.unknown_0_ = 0x81; break;
        default: return 0;
        }
        var6.unknown_2_ = action->unknown_2_;
        RunTriggerAction_02061c04(flagManager, &var6, triggerResult);
        DeferTriggerAction_0206445c((int)flagManager, (Struct_02061c04_25 *)action, (Struct_02061c04_26 *)triggerResult);
        return 1;
    }
    case 0x9e: {
        var7.unknown_0_ = 0x75;
        var7.unknown_2_ = action->unknown_2_;
        var7.unknown_4_ = action->unknown_4_;
        return RunTriggerAction_02061c04(flagManager, &var7, triggerResult);
    }
    case 0x9f: {
        var8.unknown_0_ = 0x74;
        var8.unknown_2_ = action->unknown_2_;
        var8.unknown_4_ = action->unknown_4_;
        return RunTriggerAction_02061c04(flagManager, &var8, triggerResult);
    }
    case 0xa0:
        SetFlag_0206df6c(flagManager, (unsigned char *)flagManager + 0x8c, action->unknown_2_ + 0x113f, 1);
        return 1;
    case 0xa1: {
        var17.unknown_14_.unknown_2_ &= ~1;
        var17.unknown_14_.unknown_0_ = -1;
        var17.unknown_14_.unknown_2_ &= ~2;
        var17.unknown_14_.unknown_2_ &= ~0xfffcu;
        var17.unknown_0_ = action->unknown_2_;
        if (GetAlchemyRecipeStates_020ac2d4(0, &var17.unknown_0_, &var17.unknown_14_.unknown_0_, 1)) {
            var17.unknown_14_.unknown_2_ |= 2;
            SetAlchemyRecipeStates_020ac104(&g_fileScratchSpace, &var17.unknown_14_.unknown_0_, 1);
        }
        return 1;
    }
    case 0xa2:
        if (action->unknown_2_ != 0)
            SetFlag_0206df6c(flagManager, (unsigned char *)flagManager + 0x8c, 0x113b, 0);
        else
            SetFlag_0206df6c(flagManager, (unsigned char *)flagManager + 0x8c, 0x113b, 1);
        return 1;
    case 0xc0: {
        GameState *var92 = GameState::GetInstance();
        void *var93 = GetZone3D_02012fe4();
        func_0202ae18();
        var9.zoneId_0_ = 0;
        var9.eventId_2_ = 0;
        var9.syncEventId_4_ = 0;
        var9.doneFlagOffset_6_ = 0;
        var9.unknown_8_ = 0;
        var9.alternateZoneId_a_ = 0;
        var9.dayTimer_10_ = 0;
        var9.targetPlayerIndex_c_ = -1;
        var9.zoneId_0_ = *(unsigned short *)var93;
        var9.eventId_2_ = action->unknown_2_;
        var9.syncEventId_4_ = 0;
        var9.unknown_8_ = 1;
        var9.doneFlagOffset_6_ = -1;
        var9.dayTimer_10_ = var92->GetDayTimer();
        func_ov017_021cd6d8(&var9);
        return 1;
    }
    case 0xa4: {
        void *var94 = GetGameResources();
        func_ov017_021c1a98(var94, 0);
        return 1;
    }
    case 0xa5: {
        GameState *var95 = GameState::GetInstance();
        void *var96 = var95->GetGameObjectByIndex(0);
        LearnSkillEntry_02083acc((unsigned char*)(*(void **)((char *)var96 + REGION_VALUE(0x144, 0x150))), action->unknown_2_);
        return 1;
    }
    case 0xa6: {
        GameState *var97 = GameState::GetInstance();
        void *var98 = var97->GetGameObjectByIndex(0);
        LearnSpell_02083b60((unsigned char*)(*(void **)((char *)var98 + REGION_VALUE(0x144, 0x150))), action->unknown_2_);
        return 1;
    }
    case 0xa7: {
        unsigned char var99 = ((unsigned char *)action)[2];
        if (var99 == 0)
            func_020ae6e8(((unsigned char *)action)[4]);
        else if (var99 == 6)
            func_020ae730(((unsigned char *)action)[4]);
        return 1;
    }
    case 0xa8:
        return 1;
    case 0xa9:
        if (((unsigned char *)action)[2] == 0)
            func_020ae7d4(((unsigned char *)action)[4]);
        return 1;
    case 0xaa:
        func_020ae880((unsigned char)action->unknown_2_);
        return 1;
    case 0xab:
        return 1;
    case 0xac:
        return 1;
    case 0xad:
        return 1;
    case 0xae:
        return 1;
    case 0xaf:
        SetFlag_0206df6c(flagManager, (unsigned char *)flagManager + 0x8c, action->unknown_2_ + 0x1136, 0);
        return 1;
    case 0xb0: {
        void *var100 = GetQuestManager_02094d6c();
        Struct_02061c04_14 *var101 = (Struct_02061c04_14 *)FindAcceptedQuest_02096134((QuestManager_0205faf4_7 *)var100, action->unknown_2_);
        if (var101)
            var101->unknown_2_1_ = action->unknown_4_;
        return 1;
    }
    case 0xb1: {
        GameState *var102 = GameState::GetInstance();
        var102->SetTimeOfDay((TimeOfDay)action->unknown_4_);
        LightingManager *var103 = LightingManager::GetInstance();
        var103->dayNightTimer_ = var102->GetDayTimer();
        var103->timeOfDayIndex_ = var102->GetTimeOfDay();
        var102->SetDayTimerRunning(action->unknown_2_ == 0);
        return 1;
    }
    case 0xb2: {
        void *var104 = GetGameResources();
        void *var105 = *(void **)((char *)var104 + 0x3000 + REGION_VALUE(0x4ec, 0x6fc));
        void *var106 = *(void **)((char *)var104 + 0x3000 + REGION_VALUE(0x948, 0xb68));
        DisableInputForDuration_020e1154((void *)0xbb8);
        ResetTreasureMapRewardTask_ov017_021a9bc4(var106, ((unsigned char *)action)[2]);
        GenerateTreasureMapReward_ov017_021a9a9c(var106, ((unsigned char *)action)[4], ((unsigned char *)action)[5], action->unknown_6_,
                            ((unsigned char *)action)[8]);
        AppendToQueue_020469b4((Queue_0201bdac_2 *)var105, (QueueNode_0201bdac *)var106);
        return 1;
    }
    case 0xb3: {
        GameState *var107 = GameState::GetInstance();
        void *var108 = GetParty_02010828((GameState*)var107);
        if (action->unknown_2_ != 0) {
            SetFlag_0206df6c(flagManager, (unsigned char *)flagManager + 0x8c, 0x113c, 1);
            *(unsigned int *)((char *)var108 + 0x2c94) = action->unknown_4_;
        } else {
            SetFlag_0206df6c(flagManager, (unsigned char *)flagManager + 0x8c, 0x113c, 0);
            *(unsigned int *)((char *)var108 + 0x2c94) = *(unsigned int *)((char *)var107 + REGION_VALUE(0x7c34, 0x7e74));
            void *var109 = func_0202ae18();
            if (IsLocalWirelessOn_0202b7d8((int *)var109) && !GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4 *)var109))
                SendReturnZone_ov017_021d0d58();
        }
        return 1;
    }
    case 0xb4: {
        void *var110 = GetGameResources();
        void *var111 = *(void **)((char *)var110 + 0x3000 + REGION_VALUE(0x4ec, 0x6fc));
        if (!IsTypeInQueue_02046b60((Queue_02038598_5*)var111, 0xa))
            return 1;
        void *var112 = *(void **)((char *)var110 + 0x3000 + REGION_VALUE(0x508, 0x718));
        void *var113 = func_ov017_021b8478(var112);
        if (!IsScriptedBattle_020a3694((int*)var113))
            return 1;
        *(short *)((char *)var113 + 0x22) = (*(int *)((char *)var113 + 0xc) == action->unknown_2_) ? action->unknown_4_ : 0;
        return 1;
    }
    case 0xb5:
        return 1;
    case 0xb6:
        return 1;
    case 0xb7:
        return 1;
    case 0xb8: {
        void *var114 = GetGameResources();
        void *var115 = *(void **)((char *)var114 + 0x3000 + REGION_VALUE(0x4ec, 0x6fc));
        void *var116 = *(void **)((char *)var114 + 0x3000 + REGION_VALUE(0x968, 0xb88));
        ResetPartyHPToOneTask_ov017_021aa16c((Struct_02061c04_8*)var116);
        PrependToQueue_020469f8((Queue_020469f8*)var115, (QueueNode_020469f8_2*)var116);
        return 1;
    }
    case 0xb9: {
        void *var117 = GetGameResources();
        QueueStarflightBoardingTask_ov017_021a6b9c(var117, 0);
        return 1;
    }
    case 0xba:
        SetFlag_0206df6c(flagManager, (unsigned char *)flagManager + 0x8c, 0x1138, action->unknown_2_);
        return 1;
    case 0xbb:
        *(unsigned short *)((char *)flagManager + 0x2ca) = 0;
        return 1;
    case 0xbc: {
        void *var118 = func_02064904(flagManager, action->unknown_2_, action->unknown_4_);
        if (var118) {
            switch (action->unknown_8_) {
            case 0:
                *(unsigned short *)var118 = action->unknown_6_;
                break;
            case 1: {
                int var119 = *(unsigned short *)var118 + action->unknown_6_;
                if (var119 >= 0xffff)
                    *(unsigned short *)var118 = 0xffff;
                else
                    *(unsigned short *)var118 = var119;
                break;
            }
            case 2: {
                int var120 = *(unsigned short *)var118 - action->unknown_6_;
                if (var120 < 0)
                    *(unsigned short *)var118 = 0;
                else
                    *(unsigned short *)var118 = var120;
                break;
            }
            default:
                break;
            }
        }
        return 1;
    }
    case 0xbd: {
        void *var121 = GetGameResources();
        void *var122 = *(void **)((char *)var121 + 0x3000 + REGION_VALUE(0x4ec, 0x6fc));
        void *var123 = *(void **)((char *)var121 + 0x3000 + REGION_VALUE(0x50c, 0x71c));
        ResetFieldMenuTask_ov017_021a5568(var123);
        func_ov017_021a55a4((unsigned char*)var123, 1, ((unsigned char *)action)[2]);
        *(unsigned char *)((char *)var123 + 0x24) = 0;
        *(int *)((char *)var123 + 0x28) = 0;
        *(int *)((char *)var123 + 0x2c) = -1;
        AppendToQueue_020469b4((Queue_0201bdac_2 *)var122, (QueueNode_0201bdac *)var123);
        return 1;
    }
    case 0xbe: {
        if (!FindAcceptedQuest_02096134((QuestManager_0205faf4_7 *)GetQuestManager_02094d6c(), action->unknown_2_))
            break;
        void *var124 = func_02064904(flagManager, action->unknown_2_, action->unknown_4_);
        if (!var124)
            return 0;
        *(unsigned short *)var124 = NextRandomBetween((Random*)GetBTRandom(), action->unknown_6_, action->unknown_8_);
        return 1;
    }
    case 0xbf: {
        unsigned short var125 = 14;
        int var126 = 14;
        unsigned short *var127 = var10;
        unsigned short *var128 = (unsigned short *)data_020e7de8;
        do {
            *var127 = *var128;
            ++var128;
            ++var127;
        } while (--var126);
        void *var129 = FindAcceptedQuest_02096134((QuestManager_0205faf4_7 *)GetQuestManager_02094d6c(), action->unknown_2_);
        if (!var129)
            break;
        for (int var130 = 0; var130 < 5; var130++) {
            int var131 = NextRandomMax((Random*)GetBTRandom(), var125);
            *(short *)((char *)var129 + var130 * 2 + 4) = var10[var131];
            if (var131 < var125 - 1)
                memmove(&var10[var131], &var10[var131 + 1], var125 - (var131 + 1));
            var125--;
            var10[var125] = 0;
        }
        return 1;
    }
    case 0xc1: {
        GameState *var132 = GameState::GetInstance();
        void *var133 = func_020100bc(var132);
        if (action->unknown_2_ != 0) {
            ShakeCamera_0202ea10((unsigned char*)var133, 0x333, 1);
            func_0202ea3c((unsigned char*)var133);
        } else {
            func_0202ea20((Struct_0202ea20*)var133);
        }
        return 1;
    }
    case 0xc2: {
        void *var134 = func_0208a9b4();
        *(unsigned char *)((char *)var134 + 0xa8) = action->unknown_2_ * 10;
        return 1;
    }
    case 0xc3:
        GetGameResources();
        return 1;
    case 0xc4:
        return 1;
    case 0xc5: {
        GameState *var135 = GameState::GetInstance();
        void *var136 = func_0202ae18();
        int var137 = GetLocalWirelessState_0202ba00((int *)var136);
        int var138 = *((unsigned char *)var136 + 0x1000 + 0xd);
        int var139 = 0;
        if ((var137 == 5 && var138 > 1) || var137 == 6)
            var139 = 1;
        AddElapsedPlayTime_020ac4f8(var139);
        int var140 = GetStoryProgress_0201081c((char*)var135);
        int var141 = action->unknown_2_;
        int var142 = var140;
        if (var140 >= 0xd && var140 <= 0xd) var142 = var140;
        else if (var140 >= 0xe && var140 <= 0xf) var142 = var140;
        else if (var140 >= 0x10 && var140 <= 0x11) var142 = var140;
        else if (var140 >= 0x12 && var140 <= 0x18) var142 = var140;
        else if (var140 >= 0x19 && var140 <= 0x1b) var142 = var140;
        else if (var140 >= 0x1c && var140 <= 0x21) var142 = var140;
        else if (var140 >= 0x22 && var140 <= 0x26) var142 = var140;
        else if (var140 >= 0x28 && var140 <= 0x5c) var142 = var140;
        else if (var140 >= 0x5d && var140 <= 0x5d) var142 = var140;
        else if (var140 >= 0x5e && var140 <= 0x64) var142 = var140;
        else if (var140 >= 0x65 && var140 <= 0x68) var142 = var140;
        else if (var140 >= 0x69 && var140 <= 0x6b) var142 = var140;
        else if (var140 >= 0x6c && var140 <= 0x71) var142 = var140;
        else if (var140 >= 0x7b && var140 <= 0x7c) var142 = var140;
        else if (var140 >= 0x7d && var140 <= 0x80) var142 = var140;
        else if (var140 >= 0x81 && var140 <= 0x85) var142 = var140;
        else if (var140 >= 0x86 && var140 <= 0x89) var142 = var140;
        else if (var140 >= 0x8a && var140 <= 0x8c) var142 = var140;
        else if (var140 >= 0x8d && var140 <= 0x92) var142 = var140;
        else if (var140 >= 0x94 && var140 <= 0x94) var142 = var140;
        int var143 = var141;
        if (var141 >= 0xd && var141 <= 0xd) var143 = var141;
        else if (var141 >= 0xe && var141 <= 0xf) var143 = var141;
        else if (var141 >= 0x10 && var141 <= 0x11) var143 = var141;
        else if (var141 >= 0x12 && var141 <= 0x18) var143 = var141;
        else if (var141 >= 0x19 && var141 <= 0x1b) var143 = var141;
        else if (var141 >= 0x1c && var141 <= 0x21) var143 = var141;
        else if (var141 >= 0x22 && var141 <= 0x26) var143 = var141;
        else if (var141 >= 0x28 && var141 <= 0x5c) var143 = var141;
        else if (var141 >= 0x5d && var141 <= 0x5d) var143 = var141;
        else if (var141 >= 0x5e && var141 <= 0x64) var143 = var141;
        else if (var141 >= 0x65 && var141 <= 0x68) var143 = var141;
        else if (var141 >= 0x69 && var141 <= 0x6b) var143 = var141;
        else if (var141 >= 0x6c && var141 <= 0x71) var143 = var141;
        else if (var141 >= 0x7b && var141 <= 0x7c) var143 = var141;
        else if (var141 >= 0x7d && var141 <= 0x80) var143 = var141;
        else if (var141 >= 0x81 && var141 <= 0x85) var143 = var141;
        else if (var141 >= 0x86 && var141 <= 0x89) var143 = var141;
        else if (var141 >= 0x8a && var141 <= 0x8c) var143 = var141;
        else if (var141 >= 0x8d && var141 <= 0x92) var143 = var141;
        else if (var141 >= 0x94 && var141 <= 0x94) var143 = var141;
        if (var142 != var143) {
            memset(inline_02061c04_2(inline_02061c04(var135)) + 0xa4, 0, 0x28);
        }
        SetStoryProgress_02010810((char*)var135, action->unknown_2_);
        return 1;
    }
    case 0xc6: {
        void *var144 = func_0202ae18();
        UpdateLocalWirelessPlayerCount_0202c288();
        int var145 = *((unsigned char *)var144 + 0x100d);
        if (var145 <= 1)
            return 0;
        void *var146 = GetGameResources();
        void *var147 = *(void **)((char *)var146 + 0x3000 + REGION_VALUE(0x500, 0x710));
        ResetTalkNPCAndReplies_ov017_021b994c((Struct_02061c04_11*)var147);
        *((unsigned char *)var147 + 0x130) = 1;
        GameState *var148 = GameState::GetInstance();
        int var149 = *(int *)((char *)var148 + 0x5000 + REGION_VALUE(0x4c4, 0x724));
        func_ov017_021d079c(4, 0, (unsigned short)var149);
        *(int *)((char *)var147 + 0x12c) = var149;
        return 1;
    }
    case 0xc7:
        func_020ae990(action->unknown_2_ & 0xff);
        return 1;
    case 0xc8:
        return 1;
    case 0xc9: {
        unsigned char var150 = ((unsigned char *)action)[2];
        if (var150 <= 7)
            func_020aea40(var150, ((unsigned char *)action)[4]);
        return 1;
    }
    case 0xca:
        SetFlag_0206df6c(flagManager, (unsigned char *)flagManager + 0x8c, action->unknown_2_ + 0x1198, 1);
        return 1;
    case 0xcb: {
        GameState *var151 = GameState::GetInstance();
        void *var152 = GetGameResources();
        for (int var153 = 0; var153 < 4; var153++) {
            GameObject *var154 = GetPartyMemberBaseByIndex_0200ff1c(var151, var153);
            if (!var154)
                continue;
            if (!IsNPCCompanion_02061bd8((PartyMember_0205faf4_11*)var154))
                continue;
            int var155 = *(unsigned short *)((char *)*(void **)((char *)var154 + 0x130) + 4);
            if (var155 > 0)
                continue;
            if (action->unknown_2_ == 0) {
                unsigned short var156 = *(unsigned short *)((char *)var154->baseStats_ + 0x30);
                RevivePartyMemberFromCoffin_02053fe4(var154, var156, 1);
            } else if (action->unknown_2_ == 1) {
                int var157 = inline_02061c04_4(var154);
                RevivePartyMemberFromCoffin_02053fe4(var154, var157 / 2, 1);
            } else {
                RevivePartyMemberFromCoffin_02053fe4(var154, 1, 1);
            }
            ClearStatusFlags_02048418((unsigned char*)var154, 1);
            RebuildFieldPartyOrder_ov017_02191108(var152, 1, 1, 1, 1);
            SetMotionKeepingAnimation_02033b58((Struct_02033b58*)var154, 0);
            *(short *)((char *)var154 + 0xb2) = 0;
        }
        return 1;
    }
    case 0xcc:
        RemoveNPCCompanions_ov017_02191484(GetGameResources());
        return 1;
    case 0xcd: {
        void *var158 = GetGameResources();
        ClearNPCCompanionTable_020d3c08((char*)var0);
        func_020d3c28((Struct_02061c04_12*)var0);
        void *var159 = func_020d3d78((unsigned char*)var0, action->unknown_2_);
        if (var159) {
            Struct_02061c04_13 *var160 = (Struct_02061c04_13 *)((char *)var159 + REGION_VALUE(0xb, 0x10));
            QueueNPCCompanionLoad_ov017_021913d0(var158, var160->unknown_0_0_);
        }
        return 1;
    }
    case 0xce: {
        SetFlag_0206df6c(flagManager, (unsigned char *)flagManager + 0x8c, 0x79a, 1);
        void *var161 = func_0202ae18();
        if (IsNotLocalWirelessGuest_0202c508(var161)) {
            int var162;
            GameState *var163 = GameState::GetInstance();
            void *var164 = GetGameResources();
            void *var165 = GetActiveZones_02027ca4();
            for (int var166 = 0; var166 < 4; var166++) {
                void *var167 = GetActiveZoneByIndex_02028bac((ActiveZone_02028bac*)var165, var166);
                if (!((struct Struct_02061c04_33 *)((char *)var167 + 2))->unknown_0_2_)
                    continue;
                unsigned short var168 = *(unsigned short *)var167;
                if ((var168 / 100) * 100 != 400)
                    continue;
                var162 = var166 * 0xc + 0x70;
                for (int var169 = 0; var169 < 0xc; var169++) {
                    void *var170 = var163->GetMaybeFieldMonsterByIndex(var169 + var162);
                    if (!var170)
                        continue;
                    unsigned short var171 = *(unsigned short *)((char *)var170 + 0x100 + 0x6a);
                    DespawnFieldMonster_ov017_021a23b0(var164, var171);
                    short var172 = *(short *)((char *)var170 + 2);
                    unsigned short var173 = *(unsigned short *)var167;
                    func_ov017_021c9544(var173, var169, var172, -1);
                }
            }
        }
        return 1;
    }
    case 0xcf: {
        void *var174 = &data_02108844;
        if (var174)
            SetFlag_0206df6c(var174, (unsigned char *)var174 + 0x8c, 0x384, action->unknown_2_);
        void *var175 = GetGameResources();
        for (int var176 = 0; var176 < 4; var176++)
            *(unsigned short *)((char *)var175 + REGION_VALUE(0x4100, 0x4400) + var176 * 2 + REGION_VALUE(0x9a, 0x4a)) =
                *(unsigned short *)((char *)action + var176 * 2 + 4);
        return 1;
    }
    case 0xd0: {
        void *var177 = func_0202ae18();
        if (IsNotLocalWirelessGuest_0202c508(var177)) {
            GameState *var178 = GameState::GetInstance();
            void *var179 = GetParty_02010828((GameState*)var178);
            *(unsigned int *)((char *)var179 + 0x2c94) = action->unknown_2_;
            *(unsigned int *)((char *)var178 + REGION_VALUE(0x7c34, 0x7e74)) = action->unknown_2_;
            SendReturnZone_ov017_021d0d58();
        }
        return 1;
    }
    case 0xd1: {
        void *var180 = GetGameResources();
        void *var181 = func_0202ae18();
        UpdateLocalWirelessPlayerCount_0202c288();
        int var182 = *((unsigned char *)var181 + 0x100d);
        if (var182 <= 1)
            return 1;
        func_ov017_0218b664((char*)var180);
        GameState::GetInstance();
        signed char var183 = *((signed char *)var180 + REGION_VALUE(0x4196, 0x4446));
        func_ov017_021d0860(4, 0, var183);
        *((unsigned char *)var180 + REGION_VALUE(0x4198, 0x4448)) = 1;
        var183 = *((signed char *)var180 + REGION_VALUE(0x4196, 0x4446));
        *((unsigned char *)var180 + REGION_VALUE(0x4197, 0x4447)) = var183;
        return 0;
    }
    case 0xd2: {
        void *var184 = GetGameResources();
        func_ov017_02198f70(var184, *((signed char *)var184 + REGION_VALUE(0x4196, 0x4446)));
        return 1;
    }
    case 0xd3: {

        struct Struct_02061c04_19
        {
              char unknown_0_[0x1840];
            struct Struct_02061c04_20 {
                char unknown_0_[0xb4c];
                unsigned int unknown_b4c_;
            } unknown_1840_;
        };

        struct Struct_02061c04_21 {
            char unknown_0_[0x1000];
            Struct_02061c04_19::Struct_02061c04_20 unknown_1000_;
        };
        unsigned int var185 = 1 << action->unknown_2_;
        ((Struct_02061c04_21 *)((char *)GetZone3D_02012fe4() + REGION_VALUE(0x860, 0x840)))->unknown_1000_.unknown_b4c_ |= var185;
        return 1;
    }
    case 0xd4:
        QueueRealmOfTheMightyMenuTask_ov017_0219c520();
        return 1;
    case 0xd5: {
        var17.unknown_e_ = 0;
        var17.unknown_f_ = 0;
        var17.unknown_10_ = 0;
        var17.unknown_12_ = 0;
        var17.unknown_13_ = 0;
        var17.unknown_e_ = (action->unknown_4_ == 0);
        var17.unknown_f_ = (action->unknown_6_ == 0);
        var17.unknown_10_ = action->unknown_8_;
        var17.unknown_12_ = (action->unknown_a_ == 0);
        void *var186 = GetGameResources();
        func_ov017_0218d7b0((unsigned char*)var186, (char*)&var17.unknown_e_);
        return 1;
    }
    case 0xd6: {
        GameState *var187 = GameState::GetInstance();
        var17.unknown_8_ = GetStoryChapter_0201079c((char*)var187);
        var17.unknown_a_ = GetStoryStep_020107d0((char*)var187);
        var17.unknown_c_ = GetStorySubStep_02010804((char*)var187);
        DeferTriggerAction_0206445c((int)flagManager, (Struct_02061c04_25 *)action, (Struct_02061c04_26 *)triggerResult);
        return 1;
    }
    case 0xd7: {
        void *var188 = GetGameResources();
        func_ov017_021a8614(var188, (short)action->unknown_2_, action->unknown_4_, action->unknown_6_, action->unknown_8_, action->unknown_a_);
        return 1;
    }
    case 0xd8: {
        int var189 = *(short *)((char *)action + 2);
        void *var190 = func_0202ae18();
        if (IsNotLocalWirelessGuest_0202c508(var190)) {
            void *var191 = GetZone3D_02012fe4();
            *(short *)((char *)var191 + 0x2700 + REGION_VALUE(0xf4, 0xb4)) = var189;
            if (IsLocalWirelessOn_0202b7d8((int *)var190)) {
                SetStarflightStop_ov017_021d1c2c(var189, 0);
                SendStarflightDestination_ov017_021d1dc0((unsigned short)var189, 0, (int *)&var11, 0, 0);
            }
        }
        return 1;
    }
    case 0xd9: {
        void *var192 = GetGameResources();
        void *var193 = *(void **)((char *)var192 + 0x3000 + REGION_VALUE(0x4ec, 0x6fc));
        void *var194 = *(void **)((char *)var192 + 0x3000 + REGION_VALUE(0x94c, 0xb6c));
        ResetGrottoPopupTask_ov017_021beba4((char*)var194);
        AppendToQueue_020469b4((Queue_0201bdac_2 *)var193, (QueueNode_0201bdac *)var194);
        return 1;
    }
    case 0xda:
        func_020732cc(action->unknown_2_);
        return 1;
    case 0xdb: {
        var12.ResetAllocatorPointer();
        var12.ResetAllocatorPointer();
        void *var195 = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x1000);
        var12.CreateTypeA(var195, 0x1000);
        var12.Reset();
        GameState *var196 = GameState::GetInstance();
        void *var197 = GetParty_02010828((GameState*)var196);
        void *var198 = func_02086f24(var197, (unsigned char)action->unknown_2_, &var12);
        void *var199 = var12.GetSignedAllocator();
        if (var199) {
            var12.Destroy();
            func_02012da4(&gMainHeap_02114e20, var199);
        }
        return (int)var198;
    }
    case 0xdc:
        func_020aee04(action->unknown_2_, ((unsigned char *)action)[4]);
        return 1;
    case 0xdd: {
        void *var200 = GetGameResources();
        func_ov017_021c1a98(var200, 1);
        return 1;
    }
    case 0xde: {
        void *var201 = GetZone3D_02012fe4();
        *((unsigned char *)var201 + 0x2000 + REGION_VALUE(0x810, 0x7d0)) = 0;
        return 1;
    }
    case 0xdf:
        SetFlag_0206df6c(&data_02108844, (unsigned char *)&data_02108844 + 0x8c, 0x799, action->unknown_2_);
        return 1;
    case 0xe0:
        SetFlag_0206df6c(&data_02108844, (unsigned char *)&data_02108844 + 0x8c, 0x798, action->unknown_2_);
        return 1;
    case 0xe3: {
        void *var202 = GetGameResources();
        (void)var202;
        func_020dac40();
        return 1;
    }
    case 0xe4: {
        struct Struct_01ff91ac {
          char unknown_0_[0xc8];
            unsigned char unknown_c8_0_ : 2;
            unsigned char unknown_c8_2_ : 1;
        };
        gMusicManager_02109bf4.unknown_c8_2_ = !action->unknown_2_;
        return 1;
    }
    case 0xe5: {
        GameState *var203 = GameState::GetInstance();
        unsigned short var204 = *(unsigned short *)((char *)var203 + REGION_VALUE(0x6f00, 0x7100) + REGION_VALUE(0x9c, 0xdc));
        short var205 = *(short *)((char *)var203 + REGION_VALUE(0x6f00, 0x7100) + REGION_VALUE(0x9e, 0xde));
        short var206 = *(short *)((char *)var203 + REGION_VALUE(0x6f00, 0x7100) + REGION_VALUE(0xa0, 0xe0));
        void *var207 = GetParty_02010828((GameState*)var203);
        if (var204 == 0)
            return 1;
        if (var205 >= 0 && var205 <= 3) {
            GameObject *var208 = GetPartyMemberBaseByIndex_0200ff1c(var203, var205);
            if (!var208)
                return 1;
            void *var209 = func_02053c6c((unsigned char*)var208);
            RemoveHeldItemByIndex_0208386c((PartyMemberData_02061c04_22*)var209, (signed char)var206);
        } else {
            RemoveItemFromBag_020a0a08((ItemBag_02061c04_23*)var207, (short)var204, 1);
        }
        return 1;
    }
    case 0xe6:
        SetFlag_0206df6c(flagManager, (unsigned char *)flagManager + 0x8c, action->unknown_2_ + 0xbea, action->unknown_4_);
        return 1;
    case 0xe7: {
        void *var210 = func_0202ae18();
        if (IsLocalWirelessGuest_0202c540(var210))
            return 1;
        SetFlag_0206df6c(flagManager, (unsigned char *)flagManager + 0x8c, 0x796, action->unknown_2_);
        char *var211 = (char*)GameState::GetInstance();
        BattleRecords_02061c04* var212 = (BattleRecords_02061c04*)((char *)&((struct Struct_02061c04_5 *)inline_02061c04(var211))[1] + 0x3c);
        Struct_02061c04_3* var213 = &var212->snapshot_90_;
        if (!var213->unknown_1b_0_) {
            void *var214 = GetParty_02010828((GameState*)var211);
            int var215 = 0;
            void *var216 = ((GameState*)var211)->GetProtagonist();
            if (var216)
                var215 = *(*(unsigned short **)((char *)var216 + 0x134) + 0x18);
            var17.unknown_4_ = 0;
            GetAlchemyCount_020ac0b4((void *)&var17.unknown_4_);
            func_020643e0((Struct_02061c04_24*)&var213->unknown_0_, (Struct_02061c04_24*)&var212->playTimes_0_.playTime_0_);
            func_020643e0((Struct_02061c04_24*)&var213->unknown_4_, (Struct_02061c04_24*)&var212->playTimes_0_.multiplayerTime_4_);
            var213->unknown_8_0_ = var212->battleVictoryCount_8_0_;
            var213->unknown_a_1_ = GetDefeatedMonsterListCompletion_020a0870(var212);
            var213->unknown_b_0_ = GetAlchenomiconCompletion_020a090c(var212);
            var213->unknown_c_0_ = var17.unknown_4_;
            var213->unknown_e_1_ = GetItemListCompletion_020a08a4(var212);
            var213->unknown_f_0_ = GetWardrobeCompletion_020a08d8(var212);
            var213->unknown_10_0_ = var212->accoladeCount_10_0_;
            var213->unknown_11_1_ = var212->completedGrottoCount_d_6_;
            var213->unknown_14_0_ = var212->completedQuestCount_b_0_;
            var213->unknown_15_0_ = var212->canvassedGuestCount_11_1_;
            var213->unknown_16_6_ = var215;
            var213->unknown_18_0_ = var212->unknown_40_0_;
            var213->unknown_1c_ = *(unsigned int *)((char *)var214 + 0xf6c) + *(unsigned int *)((char *)var214 + 0xf68);
            var213->unknown_1b_0_ = 1;
        }
        return 1;
    }
    case 0xe8: {
        void *var217 = GetNPCManager_0203cf4c();
        void *var218 = FindNPCById_0203df78(var217, action->unknown_2_);
        if (!var218)
            return 1;
        void *var219 = GetNPCPlacement_02040538((NPC_0203e0a0*)var218);
        if (!var219)
            return 1;
        unsigned char var220 = *((unsigned char *)var219 + 0xa);
        var220 = (var220 & ~0x38) | (((unsigned char)action->unknown_4_ & 7) << 3);
        *((unsigned char *)var219 + 0xa) = var220;
        return 1;
    }
    case 0xe9:
        func_020ae9f0();
        return 1;
    case 0x6f: case 0x70: case 0x71: case 0x98: case 0x9a: case 0xa3:
        break;
    default:
        break;
    }
    return 0;
}
