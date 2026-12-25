#include <globaldefs.h>
#include <Resource/IndexedResourceEntry.h>
#include "Resource/FontBankLoader.h"
#include "std_library_functions.h"
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/GPC.h"
#include "GameState/GameState.h"
#include "Graphics/LightingManager.h"
#include "Graphics/VRAMStaging.h"
#include "NitroSDK/Graphics3D/RenderConfig.h"
#include "NitroSDK/VRAM.h"
#include "NitroSDK/Matrix.h"
#include "Resource/Brightness.h"
#include "Graphics/TextureArena.h"
#include "NitroSDK/VRAMAllocation.h"
#include "Filesystem/FileIO.h"

#if defined(jpn)
#define func_ov017_021901ac func_ov017_02190d90
#endif

#if defined(jpn)
#define func_ov000_02160fd4 func_ov000_02162740
#endif

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_0203bd08 func_0203b760
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif
struct GameObject_02032e58;

#if defined(jpn)
enum {
    Enum_ov000_021688dc_668 = 0x218,
    Enum_ov000_021688dc_672 = 0x21c,
    Enum_ov000_021688dc_676 = 0x220,
    Enum_ov000_021688dc_14076 = 0x34ec,
    Enum_ov000_021688dc_14132 = 0x3524,
    Enum_ov000_021688dc_6590 = 0x17ee,
    Enum_ov000_021688dc_30674 = 0x79c2,
    Enum_ov000_021688dc_336 = 0x144,
    Enum_ov000_021688dc_22800 = 0x5b00,
    Enum_ov000_021688dc_22784 = 0x5b00,
    Enum_ov000_021688dc_434 = 0x1a6,
    Enum_ov000_021688dc_348 = 0x150,
    Enum_ov000_021688dc_396 = 0x180,
    Enum_ov000_021688dc_340 = 0x148,
    Enum_ov000_021688dc_452 = 0x1b8,
    Enum_ov000_021688dc_29172 = 0x6fb4,
    Enum_ov000_021688dc_29156 = 0x6fa4,
    Enum_ov000_021688dc_29168 = 0x6fb0,
    Enum_ov000_021688dc_21912 = 0x5788,
    Enum_ov000_021688dc_21944 = 0x57a8,
    Enum_ov000_021688dc_14092 = 0x34fc,
    Enum_ov000_021688dc_28196 = 0x7014,
    Enum_ov000_021688dc_28202 = 0x701a,
    Enum_ov000_021688dc_28203 = 0x701b,
    Enum_ov000_021688dc_28204 = 0x701c,
    Enum_ov000_021688dc_28216 = 0x7028,
    Enum_ov000_021688dc_28 = 0xc,
    Enum_ov000_021688dc_27 = 0x2b,
    Enum_ov000_021688dc_17 = 0xc,
};
#else
enum {
    Enum_ov000_021688dc_668 = 0x29c,
    Enum_ov000_021688dc_672 = 0x2a0,
    Enum_ov000_021688dc_676 = 0x2a4,
    Enum_ov000_021688dc_14076 = 0x36fc,
    Enum_ov000_021688dc_14132 = 0x3734,
    Enum_ov000_021688dc_6590 = 0x19be,
    Enum_ov000_021688dc_30674 = 0x77d2,
    Enum_ov000_021688dc_336 = 0x150,
    Enum_ov000_021688dc_22800 = 0x5910,
    Enum_ov000_021688dc_22784 = 0x5900,
    Enum_ov000_021688dc_434 = 0x1b2,
    Enum_ov000_021688dc_348 = 0x15c,
    Enum_ov000_021688dc_396 = 0x18c,
    Enum_ov000_021688dc_340 = 0x154,
    Enum_ov000_021688dc_452 = 0x1c4,
    Enum_ov000_021688dc_29172 = 0x71f4,
    Enum_ov000_021688dc_29156 = 0x71e4,
    Enum_ov000_021688dc_29168 = 0x71f0,
    Enum_ov000_021688dc_21912 = 0x5598,
    Enum_ov000_021688dc_21944 = 0x55b8,
    Enum_ov000_021688dc_14092 = 0x370c,
    Enum_ov000_021688dc_28196 = 0x6e24,
    Enum_ov000_021688dc_28202 = 0x6e2a,
    Enum_ov000_021688dc_28203 = 0x6e2b,
    Enum_ov000_021688dc_28204 = 0x6e2c,
    Enum_ov000_021688dc_28216 = 0x6e38,
    Enum_ov000_021688dc_28 = 0x1c,
    Enum_ov000_021688dc_27 = 0x1b,
    Enum_ov000_021688dc_17 = 0x11,
};
#endif

struct Struct_ov000_02183218 { unsigned char unknown_0_[4]; };

extern "C" void* func_0202ae18(void);
extern "C" unsigned short* GetZone3D_02012fe4(void);
extern "C" void* func_0203bd08(void);
extern "C" void InitPartyMemberData_02082828(int memberData);
extern "C" void InitPartyMemberSlotAllocators_020542b4(void* slot, void* sourceAllocator, void* textureArena);
extern "C" void func_02048b0c(void* arg0, int arg1);
extern "C" void SetCombatantBattleState_02049c88(void* combatant, void* battleState);
extern "C" void RemoveFromQueue_02046a8c(void* queue, void* node);
extern "C" void InitFieldMonster_02076a8c(void* monster);
extern "C" int IsMapBossKeptAfterDefeat_ov000_02163c80(void* battleScene, int isBattleMembersOnly);
extern "C" void RemovePartyMemberAnimationLoadTasks_ov000_02168284(void* battleScene);
extern "C" void RevivePartyMember_02048150(void* gameObject, int hp, int isPartyOrderRebuildAllowed);
extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);
extern "C" void AttachPartyMemberWeapon_ov017_021917f0(int memberIndex, int isHeld);
extern "C" void RebuildPartyOrders_ov017_02191234(int gameResources);
extern "C" void ResetEventTask_ov017_021baedc(void* node, int isRestart);
extern "C" void RebuildFieldPartyOrder_ov017_02191108(int gameResources, int resumeFollowing, int updatePlayerControl, int clearFollowTrails, int recomputeCameraOffset);
extern "C" void SetCombatantAppearanceFlags_ov017_02191aac(int gameResources, int isSet, int combatantIndex, int flags);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(int memberIndex, int updateDeathState, int recalculateStats, int redrawPanels);
extern "C" void QueueZoneReload_ov017_0219bd1c(int isPrepended, int loadFlags, int isInsertedAfterHead, int isQuestersRestLevelApplied);
extern "C" void SetObjectsVisibleBySelector_ov000_021626a0(void* battleScene, int selector, int isVisible);

extern "C" void InitTextureVRAM_ov017_0218d274(void* arg0);
extern "C" void func_ov017_021901ac(int arg0);

extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void* GetZoneEntry_0200fd0c(GameState* gameState);
extern "C" void ClearGameObjectByIndex_0200fd48(GameState* gameState, int index);
extern "C" void SetCamera_020100c4(GameState* gameState, int camera);

struct Struct_02010088;
extern "C" int IsDead_02010088(struct Struct_02010088* object);
extern "C" void ReviveWithHP_0208902c(unsigned char* stats, int hp);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char* battleSetup, unsigned char partyMemberIndex);
extern "C" int CollectBattleMemberIndices_020a3634(unsigned char* battleSetup, short* battleMemberIndices);

struct Party_02048150 {
    char unknown_0_[0xf78];
    unsigned char memberObjectIndices_f78_[4];
    unsigned char memberCount_f7c_;
};
extern "C" int IsInParty_02086ef0(struct Party_02048150* party, int objectIndex);

struct BattleJoinRecord_0207d7f4;
extern "C" void RemoveBattleJoinRecord_0207da7c(struct BattleJoinRecord_0207d7f4* battleJoinTable, unsigned short battleId);
extern "C" int func_ov000_02160fd4(void* arg0, int arg1);
extern "C" void SetBattleSceneFlags_ov000_02160fa8(void* battleScene, int flags);
extern "C" int func_02053c6c(unsigned char* arg0);

struct ActiveZone_020fdd44;
extern "C" struct ActiveZone_020fdd44* FindCurrentActiveZone_02027cb0(void);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void* GetBattleJoinTable_0207d78c(void);
extern "C" void* func_020d6c00(void);

extern "C" void EnablePlayerControl_020397c0(void* object);

struct PartyMember_02053f7c_3;
extern "C" void SetPartyMemberBattleId_02053f7c(PartyMember_02053f7c_3* member, unsigned short battleId, int isForced);
struct Combatant_02049f50;
extern "C" void FadeCombatantAlpha_02049f50(struct Combatant_02049f50* combatant, int alpha, int duration);
extern "C" int HasLearnedSkillEntry_02083b00(unsigned char* memberData, int skillEntryId);
extern "C" void ResumeAnimation_0203400c(GameObject_02032e58* object);
extern "C" void SetFadeInOnMove_02039d48(unsigned char* object);
extern "C" void ClearFadeInOnMove_02039d58(unsigned char* object);
extern "C" void func_020398a4(unsigned char* arg0);
struct Struct_02033834;
extern "C" void SetFacingInstantly_02033874(struct Struct_02033834* object, int angle);
extern "C" int TintPartyMemberPalettes_ov017_0218fcf8(int gameResources, int memberIndex, int color);
extern "C" void ResetFollowTrail_02039d24(unsigned char* object);
extern "C" void func_02039758(void* arg0, int arg1);

struct LocalWireless_0202b2f0;
struct LocalWireless_0202c1a4;
extern "C" int GetOwnProtagonistObjectIndex_0202c1a4(struct LocalWireless_0202c1a4* wireless);
extern "C" int IsLocalWirelessPlayerJoined_0202c1c0(struct LocalWireless_0202b2f0* wireless, int protagonistObjectIndex);
extern "C" void func_ov017_021cc4b8(int arg0, int arg1, int arg2);
extern "C" void SetPartyMemberFieldAbsence_02053ec8(void* member, int fieldAbsence);

struct Struct_02010604;
extern "C" int SetMotion_02033b88(struct Struct_02010604* object, int motion);
extern "C" GameObject* FindFieldMonsterById_ov017_021a278c(void* gameResources, int fieldMonsterId);

struct TextureVRAMArea_0203d028;
extern "C" void FormatPartyMemberAnimationNames_02072d58(int memberIndex, char* animationName, char* extraAnimationName);
struct PartyMember_0205faf4_11;
extern "C" int IsNPCCompanion_02061bd8(struct PartyMember_0205faf4_11* partyMember);

struct ObjectArchiveLoadInfo_0203d028_11;
extern "C" void ClearObjectArchiveLoadInfo_0203dafc(struct ObjectArchiveLoadInfo_0203d028_11* loadInfo);

extern "C" void LoadSoundEffectSet_0205ea20(void* arg0, int soundSet);

struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
extern "C" void AppendToQueue_020469b4(struct Queue_0201bdac_2* queue, struct QueueNode_0201bdac* node);

extern "C" void func_0201bf38(unsigned char* arg0, int arg1, int arg2, int arg3, unsigned short arg4);
extern "C" void func_0201bf70(unsigned char* arg0, int arg1);
extern "C" void DisableInputForDuration_020e1154(void* durationMs);
extern "C" void func_ov017_02195530(unsigned char* arg0);
struct GlobalFlags_02038598_4;
extern "C" void ClearGlobalFlags_020466f4(struct GlobalFlags_02038598_4* globalFlags, unsigned int mask);
extern "C" int GetUnwinnableBattleKind_ov000_0215fc60(char* battle);
extern "C" void LinkPartyFollowers_ov017_021907dc(int gameResources, int leaderIndex, int resumeFollowing, int updatePlayerControl, int clearFollowTrails);

extern "C" void* GetJoinLock_020e3580(void);
extern "C" int func_020e37e8(unsigned char* arg0);
extern "C" void func_020e3798(unsigned char* arg0);

extern "C" void func_ov017_021c8c04(int, int, int);
extern "C" void _ZN8Object3D10SetField06Et(void* arg0, int arg1);

struct Struct_ov000_021688dc { unsigned char unknown_0_0_ : 2; unsigned char unknown_0_2_ : 6; };

extern Struct_ov000_02183218 data_ov000_02183218;
extern int data_ov000_02183b0c;
extern unsigned char g_fileScratchSpace[0x30000] __attribute__((aligned(4)));
void* LoadFileIntoMemory(const char* path, void* buffer, unsigned int* outLength);
extern const char gCharacterAnimationArchivePath_ov000_02183b20[];
extern const char gCompanionModelPathFormat_ov000_02183b3b[];
extern const char gCharacterAnimationFileNameFormat_ov000_02183b55[];
extern int gSoundEffectManager_02108760;

extern "C" void SetPartyOrder_020114c0(char* gameState, int count, void* partyOrder);
struct Struct_ov000_02164fac_2 { char unknown_0_[0x70]; };
static inline SafeAllocator* inline_ov000_02164fac(GameResources* arg0, int arg1) { return &arg0->allocator_array_38[arg1]; }
static inline Struct_ov000_02164fac_2* inline_ov000_021688dc(GameResources* arg0, int arg1) { return &((Struct_ov000_02164fac_2*)arg0->unknown_2cc_)[arg1]; }

static inline short inline_ov000_021688dc_2(GameObject* arg0) { return arg0->obj3D_.unknown_4_; }

static inline int inline_ov000_021688dc_3(GameObject* arg0) {
    return (**(int**)((char*)arg0 + 0x130) & 1) != 0;
}

// USA: RestoreFieldAfterBattle_ov000_021688dc
extern "C" ARM void RestoreFieldAfterBattle_ov000_021688dc(unsigned char* battleScene) {
    if (((BackgroundLoader*)((void*)(int)BackgroundLoader::GetInstance()))->GetNumQueuedTasks() > 0) {
        return;
    }

    GPCReadPair reader;
    char animationName[0xa];
    char extraAnimationName[0xa];
    char filename[0x28];
    ObjectArchiveLoadInfo loadInfo;
    ObjectArchiveLoadInfo extraLoadInfo;
    Struct_ov000_02183218 partyOrder;
    short battleMemberIndices[4];
    unsigned int length;

    GameState* gameState = GameState::GetInstance();
    int gameResources = (int)GetGameResources();
    struct LocalWireless_0202b2f0* wireless = (struct LocalWireless_0202b2f0*)func_0202ae18();
    unsigned short* zone = GetZone3D_02012fe4();
    func_0203bd08();

    void* battle = *(void**)(battleScene + Enum_ov000_021688dc_668);
    struct Party_02048150* party = (struct Party_02048150*)GetParty_02010828(gameState);
    GameObject* protagonist = gameState->GetProtagonist();
    struct ActiveZone_020fdd44* activeZone = FindCurrentActiveZone_02027cb0();
    int messageWindow = GetMessageWindow_020421a0();
    void* battleJoinTable = GetBattleJoinTable_0207d78c();
    void* queue = *(void**)(gameResources + Enum_ov000_021688dc_14076);
    unsigned char* eventTask = *(unsigned char**)(gameResources + Enum_ov000_021688dc_14132);
    func_020d6c00();

    if (*((unsigned char*)battle + 0x8e97) != 0) {
        GameObject* protagonist = gameState->GetPartyMemberByIndex(GetProtagonistObjectIndex_020100a8(gameState));
        if (protagonist != NULL && IsDead_02010088((struct Struct_02010088*)protagonist)) {
            ReviveWithHP_0208902c(*(unsigned char**)((char*)protagonist + 0x138), 1);
            RebuildFieldPartyOrder_ov017_02191108(gameResources, 1, 1, 1, 1);
        }
    }

    GameObject* currentLeader = gameState->GetUnknownGameObject();

    if (IsLocalWirelessOn_0202b7d8((int*)wireless)) {
        int isPartyDead = 1;
        int i;
        for (i = 0; i < 4; i++) {
            if (IsPartyMemberInBattle_020a35e0(*(unsigned char**)(battleScene + Enum_ov000_021688dc_672), i)) {
                GameObject* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, i);
                if (partyMemberBase != NULL) {
                    if (!IsDead_02010088((struct Struct_02010088*)partyMemberBase)) {
                        isPartyDead = 0;
                        break;
                    }
                }
            }
        }
        if (isPartyDead) {
            *(*(unsigned char**)(battleScene + Enum_ov000_021688dc_668) + 0x8e14) = 2;
        }
    }

    InitTextureVRAM_ov017_0218d274((void*)gameResources);
    ClearFlags04((GameResources*)gameResources, 0x200000);
    RemoveBattleJoinRecord_0207da7c((struct BattleJoinRecord_0207d7f4*)battleJoinTable, *(unsigned short*)(*(unsigned char**)(battleScene + Enum_ov000_021688dc_672) + 8));
    *(unsigned char*)(messageWindow + Enum_ov000_021688dc_6590) = 0;

    if (func_ov000_02160fd4(battleScene, 0x400000)) {
        GameObject* removedMemberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, 1);
        if (removedMemberBase != NULL) {
            int memberData = func_02053c6c((unsigned char*)removedMemberBase);
            if (memberData != 0) {
                InitPartyMemberData_02082828(memberData);
            }
        }
        party->memberCount_f7c_ -= 1;
        ClearGameObjectByIndex_0200fd48(gameState, 1);
        gameState->SetTimeOfDay((TimeOfDay)2);

        int count = 1;
        partyOrder = data_ov000_02183218;
        SetPartyOrder_020114c0((char*)gameState, count, &partyOrder);

        SafeAllocator* sourceAllocator = inline_ov000_02164fac((GameResources*)gameResources, 3);
        Struct_ov000_02164fac_2* textureArena = inline_ov000_021688dc((GameResources*)gameResources, 3);
        InitPartyMemberSlotAllocators_020542b4(func_ov017_021a11f4((GameResources*)gameResources, 2), sourceAllocator, textureArena);
        *(int*)((char*)LightingManager::GetInstance() + 0x98) = 2;
    }

    int battleMemberCount = CollectBattleMemberIndices_020a3634(*(unsigned char**)(battleScene + Enum_ov000_021688dc_672), battleMemberIndices);

    if (currentLeader != NULL) {
        EnablePlayerControl_020397c0(currentLeader);
        *((unsigned char*)currentLeader + 0xc3) = 0xf;
    }

    short leaderObjectIndex = protagonist->obj3D_.unknown_4_;
    if (IsInParty_02086ef0(party, 0)) {
        for (int i = 0; i < party->memberCount_f7c_; i++) {
            GameObject* partyMember = gameState->GetPartyMemberByIndex(party->memberObjectIndices_f78_[i]);
            if (partyMember != NULL && !IsDead_02010088((struct Struct_02010088*)partyMember)) {
                if (!inline_ov000_021688dc_3(partyMember)) {
                    leaderObjectIndex = partyMember->obj3D_.unknown_4_;
                    break;
                }
            }
        }
    } else {
        leaderObjectIndex = currentLeader->obj3D_.unknown_4_;
    }

    for (int i = 0; i < 4; i++) {
        if (IsPartyMemberInBattle_020a35e0(*(unsigned char**)(battleScene + Enum_ov000_021688dc_672), i)) {
            GameObject* partyMember = gameState->GetPartyMemberByIndex(i);
            if (partyMember != NULL) {
                partyMember->obj3D_.MakeVisible();
                SetPartyMemberBattleId_02053f7c((struct PartyMember_02053f7c_3*)partyMember, 0, 0);
                FadeCombatantAlpha_02049f50((struct Combatant_02049f50*)partyMember, 0x1f, 0);
                SetCombatantAppearanceFlags_ov017_02191aac(gameResources, 0, i, 2);
                SetCombatantAppearanceFlags_ov017_02191aac(gameResources, 0, i, 4);

                if (func_ov000_02160fd4(battleScene, 1) && battleScene[Enum_ov000_021688dc_30674] != 0) {
                    func_02048b0c(partyMember, HasLearnedSkillEntry_02083b00(*(unsigned char**)((char*)partyMember + Enum_ov000_021688dc_336), 0x99) ? 1 : 0);
                    ResumeAnimation_0203400c((GameObject_02032e58*)partyMember);
                }

                if (IsInParty_02086ef0(party, inline_ov000_021688dc_2(partyMember))) {
                    if (leaderObjectIndex != partyMember->obj3D_.unknown_4_) {
                        SetFadeInOnMove_02039d48((unsigned char*)partyMember);
                    }
                    if (func_ov000_02160fd4(battleScene, 1)) {
                        partyMember->obj3D_.position_ = *(Vector3i*)(battleScene + Enum_ov000_021688dc_22800 + leaderObjectIndex * 16);
                        SetFacingInstantly_02033874((struct Struct_02033834*)partyMember, *(short*)(battleScene + leaderObjectIndex * 16 + Enum_ov000_021688dc_22784 + Enum_ov000_021688dc_28));
                    }
                } else {
                    if (func_ov000_02160fd4(battleScene, 1)) {
                        partyMember->obj3D_.position_ = *(Vector3i*)(battleScene + Enum_ov000_021688dc_22800 + i * 16);
                        SetFacingInstantly_02033874((struct Struct_02033834*)partyMember, *(short*)(battleScene + i * 16 + Enum_ov000_021688dc_22784 + Enum_ov000_021688dc_28));
                    }
                    if (*(unsigned short*)((char*)partyMember + Enum_ov000_021688dc_434) != 0) {
                        ClearFadeInOnMove_02039d58((unsigned char*)partyMember);
                    }
                }

                partyMember->obj3D_.unknown_9c_ = 0;
                partyMember->obj3D_.SetField9e(0);
                TintPartyMemberPalettes_ov017_0218fcf8(gameResources, i, 0);
                ResetFollowTrail_02039d24((unsigned char*)partyMember);
                func_020398a4((unsigned char*)partyMember);
                func_02039758(partyMember, 0);

                if (IsLocalWirelessOn_0202b7d8((int*)wireless)) {
                    int protagonistObjectIndex = GetOwnProtagonistObjectIndex_0202c1a4((struct LocalWireless_0202c1a4*)wireless);
                    if (protagonistObjectIndex == i) {
                        continue;
                    }
                    if (!IsLocalWirelessPlayerJoined_0202c1c0(wireless, i)) {
                        func_ov017_021cc4b8(i, 0, 8);
                        continue;
                    }
                    func_ov017_021cc4b8(i, i, 8);
                }
                *((unsigned char*)partyMember + 0xe0) |= 0x20;
            }
        }
    }

    for (int i = 0; i < party->memberCount_f7c_; i++) {
        GameObject* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, party->memberObjectIndices_f78_[i]);
        if (partyMemberBase != NULL) {
            SetPartyMemberFieldAbsence_02053ec8(partyMemberBase, 0);
            QueuePartyMemberStatusPacket_ov017_021c9e00(party->memberObjectIndices_f78_[i], 1, 0, 1);
        }
    }

    if (*(int*)(battleScene + Enum_ov000_021688dc_676) != 0) {
        SetCamera_020100c4(gameState, *(int*)(battleScene + Enum_ov000_021688dc_676));
    }

    int isFieldMonsterKept = 0;
    if (!IsLocalWirelessOn_0202b7d8((int*)wireless) ||
        GetOwnProtagonistObjectIndex_0202c1a4((struct LocalWireless_0202c1a4*)wireless) == 0) {
        GameObject* monster = FindFieldMonsterById_ov017_021a278c((void*)gameResources,
            *(unsigned short*)(*(unsigned char**)(battleScene + Enum_ov000_021688dc_672) + 8));
        if (monster != NULL) {
            if (IsMapBossKeptAfterDefeat_ov000_02163c80(battleScene, 0) != 0) {
                isFieldMonsterKept = 1;
            } else {
                InitFieldMonster_02076a8c(monster);
                monster->obj3D_.MakeHidden();
            }
        }
        if (activeZone != NULL) {
            *(int*)((char*)activeZone + 8) = 0;
        }
    }
    for (int i = 0; i < 8; i++) {
        ClearGameObjectByIndex_0200fd48(gameState, i + 0xc0);
    }

    ClearFlags04((GameResources*)gameResources, 0x80);
    ClearFlags04((GameResources*)gameResources, 4);
    ClearFlags04((GameResources*)gameResources, 0x10);
    ClearFlags04((GameResources*)gameResources, 0x40);
    ClearFlags04((GameResources*)gameResources, 2);
    ClearFlags00((GameResources*)gameResources, 0x20);
    ClearFlags00((GameResources*)gameResources, 0x10);
    SetObjectsVisibleBySelector_ov000_021626a0(battleScene, 0x26, 1);
    *(volatile unsigned short*)0x04000304 &= ~0x8000;
    LockStagedTextureVRAMCopying();
    MapVRAMBanksToTextureImage(0xf);
    InitializeTextureImageAllocation(4, 1);
    DisableSubBGVRAMBanks();
    MapVRAMBanksToSubBG(0x80);
    MapVRAMBanksToSubObj(0x100);
    *(volatile unsigned int*)0x04001000 = (*(volatile unsigned int*)0x04001000 & 0xffcfffef) | 0x10;
    UpdateVRAMStagingVRAMBanks();
    UnlockStagedTextureVRAMCopying();
    Nitro3DRenderConfig::SetDiffuseAmbientColors(zone[Enum_ov000_021688dc_27], 0, 0);
    func_ov017_021901ac(gameResources);

    for (int i = 0; i < battleMemberCount; i++) {
        GameObject* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, battleMemberIndices[i]);
        if (partyMemberBase != NULL) {
            ((Struct_ov000_021688dc*)((char*)partyMemberBase + 0xc1))->unknown_0_0_ &= ~3;
            _ZN8Object3D10SetField06Et(partyMemberBase, *(int*)((char*)partyMemberBase + Enum_ov000_021688dc_348));
            *(int*)((char*)partyMemberBase + Enum_ov000_021688dc_348) = data_ov000_02183b0c;
            if (*(int**)((char*)partyMemberBase + 0x13c) != NULL) {
                **(int**)((char*)partyMemberBase + 0x13c) = 0;
            }
            SetCombatantBattleState_02049c88(partyMemberBase, NULL);
            *((unsigned char*)partyMemberBase + 0xc2) &= ~0x20;
            AttachPartyMemberWeapon_ov017_021917f0(battleMemberIndices[i], 0);
        }
    }

    if (!IsLocalWirelessOn_0202b7d8((int*)wireless)) {
        if (*(signed char*)(*(unsigned char**)(battleScene + Enum_ov000_021688dc_668) + 0x8e14) != 2) {
            for (int i = 0; i < battleMemberCount; i++) {
                GameObject* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, battleMemberIndices[i]);
                if (partyMemberBase != NULL && inline_ov000_021688dc_3(partyMemberBase)) {
                    *(int*)((char*)partyMemberBase + Enum_ov000_021688dc_396) |= 1;
                    SetMotion_02033b88((struct Struct_02010604*)partyMemberBase, 0);
                }
            }
        }
    } else {
        for (int i = 0; i < battleMemberCount; i++) {
            GameObject* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, battleMemberIndices[i]);
            if (partyMemberBase != NULL && inline_ov000_021688dc_3(partyMemberBase)) {
                *(int*)((char*)partyMemberBase + Enum_ov000_021688dc_396) |= 1;
                SetMotion_02033b88((struct Struct_02010604*)partyMemberBase, 0);
            }
        }
    }

    BackgroundLoader::AddLockGlobal();
    BackgroundLoader::FreeAllocationsGlobal();

    GPCReadPair* pair = &reader;
    unsigned char* outputBuffer = g_fileScratchSpace;
    unsigned int outputCapacity = 0x30000;
    ZeroInitGPCPointer(&pair->pGPCFile);
    pair->ZeroInitializeMachine();

    if (LoadAndDecompressGPCHeaderAndInnerFileInfo(&reader.pGPCFile, &reader.machine, gCharacterAnimationArchivePath_ov000_02183b20, outputBuffer, &length, outputCapacity, false, NULL)) {
        outputBuffer += length;
        outputCapacity -= length;

        for (int i = 0; i < 4; i++) {
            if (IsPartyMemberInBattle_020a35e0(*(unsigned char**)(battleScene + Enum_ov000_021688dc_672), i)) {
                GameObject* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, i);
                if (partyMemberBase != NULL) {
                    partyMemberBase->obj3D_.MakeVisible();
                    *((unsigned char*)partyMemberBase + 0xc1) &= ~0xf0;
                    unsigned char* modelMemory = *(unsigned char**)((char*)partyMemberBase + Enum_ov000_021688dc_340);
                    if (modelMemory != NULL) {
                        SafeAllocator* allocator;

                        partyMemberBase->obj3D_.RemoveAllAnimationPackages();
                        ((SafeAllocator*)(modelMemory + 0x52c))->Reset();
                        ((SafeAllocator*)(modelMemory + 0x540))->Reset();
                        FormatPartyMemberAnimationNames_02072d58(i, animationName, extraAnimationName);

                        if (IsNPCCompanion_02061bd8((struct PartyMember_0205faf4_11*)partyMemberBase)) {
                            partyMemberBase->obj3D_.Destroy();
                            unsigned char* npcCompanionRecord = *(unsigned char**)((char*)partyMemberBase + Enum_ov000_021688dc_452);
                            if (npcCompanionRecord != NULL) {
                                sprintf(filename, gCompanionModelPathFormat_ov000_02183b3b, npcCompanionRecord[Enum_ov000_021688dc_17]);
                            }
                            allocator = (SafeAllocator*)(modelMemory + 4);
                            allocator->Reset();
                            ((TextureArena*)((struct TextureVRAMArea_0203d028*)(modelMemory + 0xcc)))->Reset();
                            ((TextureArena*)((char*)(modelMemory + 0xcc)))->Restore();
                            LoadFileIntoMemory(filename, g_fileScratchSpace, &length);
                            outputBuffer = g_fileScratchSpace;
                        } else {
                            sprintf(filename, gCharacterAnimationFileNameFormat_ov000_02183b55, animationName);
                            allocator = (SafeAllocator*)(modelMemory + 0x52c);
                            DecompressFileFromGPCByName(&reader.pGPCFile, &reader.machine, outputBuffer, &length, outputCapacity, filename);
                        }

                        if (length != 0) {
                            ClearObjectArchiveLoadInfo_0203dafc((struct ObjectArchiveLoadInfo_0203d028_11*)&loadInfo);
                            loadInfo.allocator = allocator;
                            loadInfo.unk_10 = 1;
                            loadInfo.packageID = 0;
                            loadInfo.unk_8 = length;
                            loadInfo.fileData = outputBuffer;
                            partyMemberBase->obj3D_.LoadFromCCHROrCMOTArchive(&loadInfo, NULL);
                        }

                        if (IsNPCCompanion_02061bd8((struct PartyMember_0205faf4_11*)partyMemberBase)) {
                            ((TextureArena*)((char*)(modelMemory + 0xcc)))->Save();
                        } else {
                            sprintf(filename, gCharacterAnimationFileNameFormat_ov000_02183b55, extraAnimationName);
                            if (DecompressFileFromGPCByName(&reader.pGPCFile, &reader.machine, outputBuffer, &length, outputCapacity, filename)) {
                                ClearObjectArchiveLoadInfo_0203dafc((struct ObjectArchiveLoadInfo_0203d028_11*)&extraLoadInfo);
                                extraLoadInfo.allocator = (SafeAllocator*)(modelMemory + 0x540);
                                extraLoadInfo.unk_8 = length;
                                extraLoadInfo.unk_10 = 1;
                                extraLoadInfo.packageID = 1;
                                extraLoadInfo.fileData = outputBuffer;
                                partyMemberBase->obj3D_.LoadFromCCHROrCMOTArchive(&extraLoadInfo, NULL);
                            }
                        }

                        SetMotion_02033b88((struct Struct_02010604*)partyMemberBase, 0);
                    }
                }
            }
        }

        reader.Reset();
    }

    if (IsLocalWirelessOn_0202b7d8((int*)wireless)) {
        func_ov017_021c8c04(*(unsigned short*)(*(unsigned char**)(battleScene + Enum_ov000_021688dc_672) + 8), isFieldMonsterKept, *zone);
    }

    RemovePartyMemberAnimationLoadTasks_ov000_02168284(battleScene);

    LightingManager* lightingManager = LightingManager::GetInstance();
    lightingManager->SetZone((Zone3D*)zone);
    lightingManager->BeginFade(0x1000, 0);

    FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
    ClearLoadedFontSets_02094b40(fontLoader);
    CancelFontLoad_02094ab0(fontLoader);

    gameState->SetGameSpeed(0x1000);
    SetBattleSceneFlags_ov000_02160fa8(battleScene, 0x400);
    LoadSoundEffectSet_0205ea20(&gSoundEffectManager_02108760, 0x64);

    unsigned char i;
    *(int*)((char*)gameState + Enum_ov000_021688dc_29172) = 0;
    for (i = 0; i < *(short*)(battleScene + Enum_ov000_021688dc_21944); i++) {
        if (eventTask[3] != 0 || eventTask[2] != 0) {
            break;
        }
        ResetEventTask_ov017_021baedc(eventTask, 1);
        *(unsigned short*)(eventTask + 8) = *(int*)(battleScene + i * 4 + Enum_ov000_021688dc_21912);
        unsigned short* zone = GetZone3D_02012fe4();
        GameObject* protagonist = gameState->GetProtagonist();
        *(int*)((char*)gameState + Enum_ov000_021688dc_29172) = *zone;
        int rotationY = protagonist->obj3D_.rotation_.y;
        Vector3i position = protagonist->obj3D_.position_;
        *(Vector3i*)((char*)gameState + Enum_ov000_021688dc_29156) = position;
        *(int*)((char*)gameState + Enum_ov000_021688dc_29168) = rotationY;
        AppendToQueue_020469b4((struct Queue_0201bdac_2*)queue, (struct QueueNode_0201bdac*)eventTask);
        i = 1;
        break;
    }

    if (i == 0) {
        if (!func_ov000_02160fd4(battleScene, 1)) {
            QueueZoneReload_ov017_0219bd1c(0, 4, 0, 0);
        }
    } else {
        unsigned char* zoneLoadTask = *(unsigned char**)(gameResources + Enum_ov000_021688dc_14092);
        if (zoneLoadTask[2] != 0) {
            RemoveFromQueue_02046a8c(queue, zoneLoadTask);
        }
    }

    ClearFlags00((GameResources*)gameResources, 4);

    if (*(int*)(battleScene + Enum_ov000_021688dc_28196) != 0) {
        func_0201bf38((unsigned char*)zone, 1, battleScene[Enum_ov000_021688dc_28202], battleScene[Enum_ov000_021688dc_28203], *(unsigned short*)(battleScene + Enum_ov000_021688dc_28204));
    }
    if (*(int*)(battleScene + Enum_ov000_021688dc_28216) != 0) {
        func_0201bf70((unsigned char*)zone, 1);
    }
    if (*(int*)(battleScene + Enum_ov000_021688dc_28196) != 0 || *(int*)(battleScene + Enum_ov000_021688dc_28216) != 0) {
        DisableInputForDuration_020e1154((void*)0xfa0);
    }
    func_ov017_02195530((unsigned char*)gameResources);

    struct GlobalFlags_02038598_4* globalFlags = (struct GlobalFlags_02038598_4*)func_020d6c00();
    ClearGlobalFlags_020466f4(globalFlags, 2);
    ClearGlobalFlags_020466f4(globalFlags, 0x200);
    ClearGlobalFlags_020466f4(globalFlags, 0x2000);
    ClearFlags08((GameResources*)gameResources, 4);
    ClearGlobalFlags_020466f4(globalFlags, 0x40000);

    if (GetUnwinnableBattleKind_ov000_0215fc60((char*)battle)) {
        GameObject* firstMemberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, 0);
        if (firstMemberBase != NULL && *(unsigned short*)(*(unsigned char**)((char*)firstMemberBase + 0x130) + 4) == 0) {
            RevivePartyMember_02048150(firstMemberBase, 1, 1);
            *(int*)((char*)firstMemberBase + Enum_ov000_021688dc_396) &= ~1;
        }
        *(*(unsigned char**)(battleScene + Enum_ov000_021688dc_668) + 0x8e14) = 1;
    }
    ClearFlags04((GameResources*)gameResources, 0x400);

    if (IsLocalWirelessGuest_0202c540(wireless)) {
        LinkPartyFollowers_ov017_021907dc(gameResources, 0, 1, 1, 1);
        RebuildPartyOrders_ov017_02191234(gameResources);
    }
    *(unsigned short*)((char*)GetZoneEntry_0200fd0c(gameState) + 0x1e) = *(int*)(*(unsigned char**)(battleScene + Enum_ov000_021688dc_672) + 0xc);

    if (IsLocalWirelessOn_0202b7d8((int*)wireless)) {
        unsigned char* var67 = (unsigned char*)GetJoinLock_020e3580();
        if (func_020e37e8(var67)) {
            func_020e3798(var67);
        }
    }

    BackgroundLoader::RemoveLockGlobal();
    reader.Reset();
    ZeroDestroyGPCPointer(&reader.pGPCFile);
}
