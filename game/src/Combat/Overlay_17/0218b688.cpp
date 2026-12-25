#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "World/ZoneLootableRecord.h"
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/OverlayId.h"
#include "Resource/ActionDataTables.h"
#include "World/LootableContainer.h"
#include "Graphics/LightingManager.h"
#include "Input/Input.h"
#include "Resource/Brightness.h"
#include "Graphics/SPRSprite.h"
#include "Graphics/TextureArena.h"
#include "NitroSDK/VRAMAllocation.h"
#include "Resource/GameStrings.h"
#include "NitroSDK/Graphics3D/Graphics3D.h"

#if defined(jpn)
#define func_02032370 func_02031ea8
#endif

#if defined(jpn)
#define func_02013750 func_02013518
#endif

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_020ca458 func_020cbf24
#endif

#if defined(jpn)
#define func_020c555c func_020c7028
#endif

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_0203bd08 func_0203b760
#endif

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

#if defined(jpn)
#define func_02011584 func_020112f4
#endif

#if defined(jpn)
#define func_020c51dc func_020c6ca8
#endif



struct GameResources;
struct AllocatorUnion;

extern "C" unsigned int* func_020d6c00();
extern "C" void SetGlobalFlags_020466e4(unsigned int* globalFlags, unsigned int mask);
struct GlobalFlags_02038598_4;
extern "C" void ClearGlobalFlags_020466f4(GlobalFlags_02038598_4*, unsigned int);
extern "C" int GetTitleState_0201201c(void* gameState);
extern "C" void SetTitleState_02012010(void* gameState, int state);
struct GameState_02000c9c_12;
extern "C" unsigned char GetRequestedMovie_020115a8(GameState_02000c9c_12*);
struct Struct_02000c9c_14;
extern "C" void ClearRequestedMovie_020115c0(Struct_02000c9c_14*);
extern "C" void SetLoadingIndicator_020daf9c(int isShown, int isFadeWaitSkipped, int isScreenBlanked, int isMainScreenForced);
void SetMainBrightness(GameResources*, int, int);
void SetSubBrightness(GameResources*, int, int);
extern "C" void SetResources_0200fb84(int*, int);
extern "C" char* GetZone3D_02012fe4();
extern "C" void* GetZoneEntry_0200fd0c(GameState* gameState);
extern "C" void InitSkillBonusTable_0201133c(char*);
extern "C" void* GetPartyMemberColorPalettes_020a6084();
extern "C" void ClearPartyMemberColorPalettes_020a6180(void* palettes);
extern "C" void LoadPartyMemberColorPalettes_020a6194(void* arg0);
extern "C" void* GetBGVRAMManager_0203b628();
extern "C" void ResetBGVRAMManager_0203b634(char*);
extern "C" void* func_0203bd08();
extern "C" void ResetOAMManager_0203bd24(char*);
extern "C" void* GetNPCManager_0203cf4c();
struct NPCManager_0203cf58;
extern "C" void InitNPCManager_0203cf58(NPCManager_0203cf58*);
extern "C" void* func_0202ae18();
extern "C" void ResetLocalWireless_0202aec0(void* wireless);
extern "C" void* func_0202ae24();
extern "C" void ResetLocalWirelessPacketQueue_0205e22c(void* packetQueue);
extern "C" void* func_02011584(void* arg0);
extern "C" void ClearMapList_02099898(unsigned int*);
extern "C" void ResetPartyMemberModelLoadTask_ov017_021b2f64(unsigned char*);
extern "C" void* GetFieldItemSpots_0208e0a8();
extern "C" void ClearFieldItemSpots_0208e4bc(char*);
extern "C" void* GetWirelessLockTable_020e2ff8();
struct Struct_020e3004;
extern "C" void func_020e3004(Struct_020e3004*);
extern "C" void* GetEventSyncTable_020e3808();
struct EventSyncEntry_020e3814;
extern "C" void ResetEventSyncTable_020e3814(EventSyncEntry_020e3814*);
extern "C" void* GetJoinLock_020e3580();
struct Struct_020e358c;
extern "C" void func_020e358c(Struct_020e358c*);
extern "C" char* func_0205ec34();
extern "C" char* GetQuestManager_02094d6c();
extern "C" unsigned char GetGameMode_0200fb9c(char*);
extern "C" void SetGameMode_0200fb94(char*, unsigned char);
extern "C" void func_0205facc(void* arg0);
extern "C" void ResetQuestManager_02095518(char*);
extern "C" void ClearAlchemyRecipeEntries_020ac0dc();
extern "C" void LoadQuestIdTable_02096524(void* questManager);
extern "C" void* GetColorFade_020704fc();
struct Struct_02108d5c;
extern "C" void ResetColorFade_02070508(Struct_02108d5c*);
extern "C" void SetMusicVolume_0209c2e0(void* manager, int volume, int fadeDuration);
extern "C" void SetSoundEffectVolume_0205e944(void* manager, int volume);
extern "C" void* GetTimedMessageQueue_020d7a50();
struct Struct_0214e34c;
extern "C" void ResetTimedMessageQueue_020d7a5c(Struct_0214e34c*);
void LockStagedTextureVRAMCopying();
void UnlockStagedTextureVRAMCopying();
void UpdateVRAMStagingVRAMBanks();
extern "C" unsigned int DisableTextureImageVRAMBanks();
extern "C" unsigned int DisableTexturePaletteVRAMBanks();
extern "C" unsigned int DisableMainBGVRAMBanks();
extern "C" unsigned int DisableSubBGVRAMBanks();
extern "C" unsigned int DisableMainObjVRAMBanks();
extern "C" unsigned int DisableSubObjVRAMBanks();
extern "C" void InitTextureVRAM_ov017_0218d274(void* arg0);
extern "C" void MapVRAMBanksToTexturePalette(int value);
extern "C" void MapVRAMBanksToMainBG(int v);
extern "C" void MapVRAMBanksToSubBG(int v);
extern "C" void MapVRAMBanksToMainObj(int mode);
extern "C" void MapVRAMBanksToSubObj(int value);
extern "C" void SetMainDisplayAndBGMode_020c391c(int displayMode, int bgMode, int isBG03D);
extern "C" void SetSubBGMode_020c3984(unsigned int bgMode);
extern "C" void func_020c51dc();
extern "C" void ResetMatrixStacksToIdentity_020c537c();
extern "C" void func_0202ac74();
extern "C" void SetPrintMode_02028d68(int mode);
extern "C" void UpdateLocalWirelessPlayerCount_0202c288(void* wireless);
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
extern "C" void SetProtagonistObjectIndex_020100a0(GameState* gameState, int protagonistObjectIndex);
extern "C" unsigned char GetProtagonistObjectIndex_020100a8(GameState* gameState);
struct LocalWireless_0202c1a4;
extern "C" int GetOwnProtagonistObjectIndex_0202c1a4(LocalWireless_0202c1a4*);
extern "C" void func_020c555c(int);
extern "C" void func_ov017_021a02f0(void* arg0);
extern "C" void ClearActionTables_02079870(char*);
extern "C" void ClearActionTables_020798b8(char*);
struct Struct_020995c0;
extern "C" void LoadMapList_020998c4(Struct_020995c0*);
extern "C" void* GetZoneMusicOverrides_0209cb68();
struct Struct_0209cbb8;
extern "C" void ResetZoneMusicOverrides_0209cbb8(Struct_0209cbb8*);
extern "C" void LoadZoneMusicOverrides_0209cbcc(void* overrides);
extern "C" void* GetWeaponPlacements_02099f60();
extern "C" void LoadWeaponPlacements_02099f6c(char*);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion*, unsigned int);
extern "C" void InitZone_02013718(char* zone, int allocator, int textureArena);
extern "C" void InitCamera_0202df68(void* camera);
struct Struct_0204a120_2;
extern "C" void InitKeyControlledCamera_020a2cf0(Struct_0204a120_2*);
extern "C" void InitFollowCamera_020a2010(void* storage);
extern "C" void SetCamera_020100c4(GameState* gameState, int camera);
struct Struct_02046958;
extern "C" void ResetQueue_02046958(Struct_02046958*);
extern "C" void ResetEquipMenuTask_ov017_021a124c(void* task);
extern "C" void CreatePartyMemberObject_ov017_0218f064(void* gameResources, int memberIndex, int kind, int requestModelLoad, int arg4);
extern "C" int GetPartyMemberNPCCompanionKind_02011ff0(void* gameState, int memberIndex);
extern "C" void* GetCompanionByIndex_0200ff58(GameState* gameState, int index);
extern "C" void SetLeaderObjectIndex_020546a0(void* companion, int leaderObjectIndex);
extern "C" char* func_02053c6c(unsigned char*);
extern "C" int LoadSaveData_020aaf84(void* arg0, int arg1, int isQuickSave, int isCheckOnly);
extern "C" int LoadWifiSaveBlock_020ac864(int isSecondCopy);
extern "C" int GetSaveHeaderStatus_020ab9c0(int isSecondCopy);
extern "C" int func_020abca8();
struct Struct_02011544;
extern "C" void RequestErrorScreen_02011544(Struct_02011544*);
struct Struct_02000c9c_9;
extern "C" int IsErrorScreenRequested_02011570(Struct_02000c9c_9*);
extern "C" void* GetFieldItemSpotMarkers_0208e9e8();
extern "C" void InitFieldItemSpots_0208ea10(void* itemSpotMarkers, int arg1);
unsigned long long GetCurrentTimestamp();
extern "C" int GetOwnPartyOrder_02011494(char*, void*);
extern "C" int AddJoiningPattyMembers_020dcd40();
extern "C" void RebuildFieldPartyOrder_ov017_02191108(void* gameResources, int resumeFollowing, int updatePlayerControl, int clearFollowTrails, int recomputeCameraOffset);
extern "C" void SetVocationLevel_020897b4(int memberIndex, int level, int vocation, int isSentToOtherConsoles, int isFullRestore, int levelFileData, int levelFileSize, int spellTableFileData, int spellTableFileSize);
extern "C" void CreateStartingPattyMembers_0201099c(void* gameState);
extern "C" void InitZoneEntry_02070378(char*);
extern "C" void SetStoryChapter_02010774(char*, int);
extern "C" void SetStoryStep_020107a8(char*, int);
extern "C" void SetStorySubStep_020107dc(char*, int);
extern "C" void SetFlag_0206df6c(void* flagManager, unsigned char* flags, int flagIndex, int isSet);
extern "C" void GeneratePlayerId_020120f0(void* gameState);
extern "C" int func_02032370(int arg0);
extern "C" void func_02039768(GameObject* arg0, void* arg1);
extern "C" short GetOwnPartyLeaderObjectIndex_020100b0(GameState* gameState);
extern "C" void SetCameraTargetObjectIndex_020a2770(void* camera, short targetObjectIndex);
extern "C" int rand();
extern "C" void func_0201206c(void* arg0, int arg1);
extern "C" void ClearFlagRange_0206dfe8(void* flagManager, int firstFlag, int flagCount);
extern "C" void* GetEffectManager_02057924();
struct Struct_02057930;
extern "C" void ResetEffectManager_02057930(Struct_02057930*);
extern "C" void ClearEffectManager_02057978(Struct_02057930*);
extern "C" void* GetActiveZones_02027ca4();
#if defined(jpn)
extern "C" void func_02028894(void* arg0, void* arg1);
#else
extern "C" void func_02028894(void* arg0, void* arg1, void* arg2);
#endif
extern "C" void ResetActiveZones_020287b4(void* zones);
extern "C" void* GetBattleNumberPopups_02039e70();
extern "C" void ResetBattleNumberPopups_02039e7c(void* popups);
struct BattleNumberPopups_0203a54c;
extern "C" void ReleaseBattleNumberPopupSprites_0203a54c(BattleNumberPopups_0203a54c*);
extern "C" void* GetMessageWindow_020421a0();
extern "C" void InitMessageWindow_02042c68(void* window);
extern "C" void CloseMessageWindow_02043124(void* window);
extern "C" void SetMessageWindowTextureArena_02042b30(void* window, void* textureArena);
extern "C" void LoadFieldIcons_ov017_0219b624(void* gameResources);
extern "C" void LoadCommonFieldResources_ov017_0219ba0c(void* gameResources, int isIconsOnly);
struct TextureVRAMArea_0203d028;
extern "C" void InitMessageGlyphs_020432c4(void* window);
extern "C" void func_02020554(void* arg0);
extern "C" void* GetNoticeQueue_020936f8();
extern "C" void func_020938f0(void* arg0);
extern "C" void ResetNoticeQueue_020939ac(void* noticeQueue);
extern "C" void func_0206ebf4(char*);
extern "C" void* GetBattleJoinTable_0207d78c();
struct Struct_0207d798;
extern "C" void ResetBattleJoinTable_0207d798(Struct_0207d798*);
extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);
extern "C" void SendPartyToReturnZone_ov017_0219bfb4(int visitType, int zoneId);
extern "C" void ResetZoneLoadTask_ov017_0219e310(unsigned char*, int);
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
extern "C" void AppendToQueue_020469b4(Queue_0201bdac_2*, QueueNode_0201bdac*);
struct Queue_0203d028_4;
extern "C" void UpdateTaskQueue_ov017_021a3498(Queue_0203d028_4*);
extern "C" void ResetEventTask_ov017_021baedc(void* node, int isRestart);
extern "C" void ResetMenuTask_ov017_021b2174(unsigned char*);
struct MenuTask_0206f81c_2;
extern "C" void SetMenuTaskFileName_ov017_021b2ba0(MenuTask_0206f81c_2*, char*);
extern "C" void SetMenuTaskSetupFunction_ov017_021b2bd0(void* menuTask, int setupFunction, int overlayId);
extern "C" int GetMainBGAssignedVRAMSize();
extern "C" void func_020ca458(unsigned int arg0, void* arg1, int arg2);
extern "C" void WaitForVBlank_020c9820();
extern "C" void TurnOnMainDisplay_020c38d4();
struct GameState_0200f3a4_9;
extern "C" void ResetGameSpeedAndDeltaTime_02010124(GameState_0200f3a4_9*);
extern "C" void SetGraphicsDMAChannel_020c3a0c(int dmaChannel);
struct QueueNode_02015438;
extern "C" int GetQueueHeadType_02046b24(QueueNode_02015438**);
extern "C" void RecordEquippedWardrobeItems_0206e424(void* flagManager, int memberIndex);
extern "C" void ResetWingsAndHaloTask_ov017_021bdbf0(unsigned char*);
extern "C" void func_0202ad30();
extern "C" void LoadScreenBufferToMainBG1_0202adf0();
extern "C" void UpdateInput_02012efc();
int IsBrightnessTransitionActive(GameResources*);
extern "C" int IsQueueEmpty_02046b08(void**);
struct Vector3i;
struct Struct_020115d0;
extern "C" int func_020115d0(Struct_020115d0*);
extern "C" int func_020115e8(void* arg0);
extern "C" void func_02011600(void* arg0);
struct Struct_02071488;
extern "C" int LoadEventRecord_02071574(unsigned int, Struct_02071488*);
extern "C" int func_02011610(void* arg0);
extern "C" int func_02011628(void* arg0);
extern "C" void func_02011634(void* arg0);
extern "C" void func_020bc028(int arg0);
extern "C" void func_020d84e0();
extern "C" void StopLocalWireless_0202aff4(void* wireless);
extern "C" void UpdateMessageWindowSpriteLoad_02043368(void* window);
extern "C" void UpdateGameFrame_ov017_0218cbd4(void* gameResources);
extern "C" void UpdateCombatantAppearances_ov017_02191cc0(void* gameResources);
extern "C" void DrawGameFrame_ov017_02195a20(void* gameResources);
extern "C" void SleepOrCycleCurrentContext_020d9834(int milliseconds);
extern "C" void UpdateJingle_0209c840(void* manager);
extern "C" void PlayPendingSound_0203aa08(void* manager);
extern "C" void UpdateSound_020bbd9c();
extern "C" void CleanInvalidateOAMBuffers_0203bd88(void* arg0);
extern "C" void DrawMessageGlyphs_0204359c(void* window, int glyphCount);
extern "C" void FlushNPCSpriteTextures_0203dd94(char*);
extern "C" void func_ov017_0219a188(void* arg0);
extern "C" void func_ov017_021a63cc(void* arg0);
extern "C" void Swap3DBuffers_020d86d0(int keepTranslucentOrder, int useWDepth);
extern "C" void CopyTaskQueueToVRAM_ov017_021a4358(int queue);
struct OAMManager_0203bdb0;
extern "C" void UploadOAMBuffers_0203bdb0(OAMManager_0203bdb0*);
extern "C" int* GetEquipMenu_ov017_021a193c(int*);
extern "C" void UpdateMessageWindowGraphics_020439b0(void* window, int arg1);
struct Struct_020579ec;
extern "C" void LoadPendingEffectResources_020579ec(Struct_020579ec**);
extern "C" void DrawPutMapAwayButton_ov017_021a63d0(void* gameResources);
extern "C" void func_ov017_0219a18c(void* arg0);
extern "C" void UploadBGScreenBuffers_0203ba74(void* bgVRAMManager);
extern "C" void func_02027438(void* arg0);
struct Struct_020275e4;
extern "C" void ScrollMapNamePlate_020275e4(Struct_020275e4*);
struct Struct_0205eac8;
extern "C" int GetLoadedSoundSet_0205eac8(Struct_0205eac8*);
extern "C" void LoadSoundEffectSet_0205ea20(void* arg0, int soundSet);
struct Struct_02109bf4_3;
extern "C" void ResetMusic_0209c20c(Struct_02109bf4_3*);
struct SoundEffectManager_0205e8ec;
extern "C" void ResetSoundEffects_0205e8ec(SoundEffectManager_0205e8ec*);
extern "C" void EndQueuedTasks_ov017_021a3ef0(void* queue);
struct NPCManager_0203cfb4;
extern "C" void ResetNPCManager_0203cfb4(NPCManager_0203cfb4*);
extern "C" void UnloadFieldObjects_ov017_021a316c(void* gameResources);
extern "C" void DestroyMessageWindow_02043000(char*);
extern "C" void RemoveAllPartyMembers_ov017_02190238(void* gameResources);
extern "C" void func_02013750(void* arg0, int arg1);
extern "C" void func_020998ac(int*);
extern "C" void FreeZoneMusicOverrides_0209cd24(Struct_0209cbb8*);
extern "C" void UnloadFieldIcons_ov017_0219b938(void* gameResources);
extern "C" void func_ov017_0219bc50(unsigned char*);
extern "C" void func_02012da4(AllocatorUnion*, void*);
extern "C" void func_ov017_021a0790(char*);
extern "C" void func_ov017_021a0964(char*);
extern "C" void func_ov017_021a0ba8(char*);
extern "C" void func_ov017_021a0f40(char*);
extern "C" void func_ov017_021a1114(char*);
extern "C" void func_ov017_021a0d6c(char*);
extern "C" void func_ov017_021a0470(void* arg0);
extern "C" void ClearGameObjects_0200fd58(GameState* gameState);
extern "C" void ClearSubOverlayStack_020a1edc();
extern "C" void ClearOverlayStack_020a1de4();
extern "C" void SetupTitleMenu_ov004_0216e9cc();
extern "C" void func_ov004_0216f854();

struct Struct_02109bf4_9 {
    char unknown_0_[0xc8];
    unsigned char unknown_c8_;
};

struct Struct_ov017_021d82e0_2 {
    unsigned char unknown_0_;
    char unknown_1_[3];
    int gameResources_4_;
};

extern Struct_02109bf4_9 gMusicManager_02109bf4;
extern char gSoundEffectManager_02108760;
extern char data_ov017_021d615c;
extern char gMainHeap_02114e20;
extern char data_ov017_021d736c;
extern char data_ov017_021d7378;
extern Struct_ov017_021d82e0_2 data_ov017_021d82e0;
extern int data_02114e50;

struct Struct_ov017_0218b688 {
    unsigned short zoneId_0_;
    char unknown_2_[5];
    unsigned char unknown_7_;
    char unknown_8_[8];
    int position_10_[3];
    unsigned short rotationY_1c_;
    char unknown_1e_[2];
    int eventId_20_;
    int unknown_24_;
    int scriptedBattleId_28_;
};

struct Struct_ov017_0218b688_2 {
    char unknown_0_[0x49c];
    unsigned char gender_49c_0_ : 1;
};

struct Struct_ov017_0218b688_3 {
    char unknown_0_[0x24];
    unsigned char unknown_24_;
    char unknown_25_[3];
    int unknown_28_;
    int unknown_2c_;
};

struct Struct_ov017_0218b688_4 {
    char* pEquipMenuUI_0_;
};

struct Struct_01ff91ac_17 {
    char unknown_0_[0x48];
};

struct Struct_ov017_0218b688_5 {
    char unknown_0_[0x28];
    unsigned char allowBrightnessApply_28_;
    char unknown_29_[0x38 - 0x29];
    char allocators_38_[0xc4 - 0x38];
    SafeAllocator unknown_c4_;
    char unknown_d8_[0x150 - 0xd8];
    char unknown_150_[0x27c - 0x150];
#if !defined(jpn)
    char unknown_27c_[0x2cc - 0x27c];
#endif
    char textureArena_2cc_[0x87c - 0x2cc];
    char messageTextureArena_87c_[0xf0c - 0x87c];
#if defined(jpn)
    char unknown_f0c_[0x28f8 - 0xebc];
#else
    char unknown_f0c_[0x2b08 - 0xf0c];
#endif
    int allocatorLayout_2b08_;
    char unknown_2b0c_[0x2b90 - 0x2b0c];
    Struct_02012fa4 sprites_2b90_[0x12];
    char unknown_3520_[0x3634 - 0x3520];
    unsigned char spriteX_3634_[0x12];
    unsigned char spriteY_3646_[0x12];
    unsigned char spriteDragState_3658_[0x12];
    char unknown_366a_[0x36d0 - 0x366a];
    char* pSubScreenDisplay_36d0_;
    char unknown_36d4_[0x36fc - 0x36d4];
    void* pTaskQueue_36fc_;
    void* pModelLoadQueue_3700_;
    void* pTaskQueue_3704_;
    void* pEquipMenuTask_3708_;
    void* pZoneLoadTask_370c_;
    char unknown_3710_[0x371c - 0x3710];
    Struct_ov017_0218b688_3* pFieldMenuTask_371c_;
    char unknown_3720_[0x3734 - 0x3720];
    char* pEventTask_3734_;
    char unknown_3738_[0x373c - 0x3738];
    Struct_01ff91ac_17 modelLoadTasks_373c_[4];
#if defined(jpn)
    char unknown_364c_[0x3b3c - 0x385c];
#else
    char unknown_385c_[0x3b4c - 0x385c];
#endif
    void* pMenuTask_3b4c_;
    char unknown_3b50_[0x3b60 - 0x3b50];
    char* pWingsAndHaloTask_3b60_;
    char unknown_3b64_[0x4324 - 0x3b64];
    int isExitRequested_4324_;
#if defined(jpn)
    char unknown_4108_[0x4434 - 0x4328];
#else
    char unknown_4328_[0x44c4 - 0x4328];
#endif
    void* unknown_44c4_;
};

#if defined(jpn)
enum { Enum_ov017_0218b688_15820 = 0x3d44, Enum_ov017_0218b688_396 = 0x180, Enum_ov017_0218b688_24 = 0x10 };
#else
enum { Enum_ov017_0218b688_15820 = 0x3dcc, Enum_ov017_0218b688_396 = 0x18c, Enum_ov017_0218b688_24 = 0x18 };
#endif
#define IS_OBJ_FLAG2_SET(h) ((h)->pEquipMenuUI_0_ != 0 ? ((*(int*)((h)->pEquipMenuUI_0_ + Enum_ov017_0218b688_15820) & 2) ? 1 : 0) : 0)

// USA: RunGameLoop_ov017_0218b688
extern "C" ARM void RunGameLoop_ov017_0218b688(Struct_ov017_0218b688_5* gameResources) {
    char camera[0x2c8];
    char eventRecord[0x68];
    char var2[8];
    unsigned char ownPartyOrder[4];

    SafeAllocator::GetLiveCount();
    unsigned int* globalFlags = func_020d6c00();
    SetGlobalFlags_020466e4(globalFlags, 0x100);
    GameState* gameState = GameState::GetInstance();
    int titleState = GetTitleState_0201201c(gameState);
    unsigned char requestedMovie = GetRequestedMovie_020115a8((GameState_02000c9c_12*)gameState);
    if (titleState != 5 && requestedMovie != 4 && requestedMovie != 8 && requestedMovie != 0xc) {
        SetLoadingIndicator_020daf9c(1, 0, 1, 0);
    }
    SetMainBrightness((GameResources*)gameResources, -16, 0);
    SetSubBrightness((GameResources*)gameResources, -16, 0);
    SetResources_0200fb84((int*)gameState, (int)gameResources);
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    char* zone = GetZone3D_02012fe4();
    Struct_ov017_0218b688* zoneEntry = (Struct_ov017_0218b688*)GetZoneEntry_0200fd0c(gameState);
    backgroundLoader->MaybeReset();
    InitSkillBonusTable_0201133c((char*)gameState);
    void* palettes = GetPartyMemberColorPalettes_020a6084();
    ClearPartyMemberColorPalettes_020a6180(palettes);
    LoadPartyMemberColorPalettes_020a6194(palettes);
    void* bgVRAMManager = GetBGVRAMManager_0203b628();
    ResetBGVRAMManager_0203b634((char*)bgVRAMManager);
    void* oamManager = func_0203bd08();
    ResetOAMManager_0203bd24((char*)oamManager);
    void* npcManager = GetNPCManager_0203cf4c();
    InitNPCManager_0203cf58((NPCManager_0203cf58*)npcManager);
    void* wireless = func_0202ae18();
    ResetLocalWireless_0202aec0(wireless);
    SetFlags00((GameResources*)gameResources, 2);
    ResetLocalWirelessPacketQueue_0205e22c(func_0202ae24());
    void* mapList = func_02011584(gameState);
    ClearMapList_02099898((unsigned int*)mapList);
    for (int i = 0; i < 4; i++) {
        ResetPartyMemberModelLoadTask_ov017_021b2f64((unsigned char*)&gameResources->modelLoadTasks_373c_[i]);
    }
    LootableContainerManager::GetMainInstance()->Reset();
    ClearFieldItemSpots_0208e4bc((char*)GetFieldItemSpots_0208e0a8());
    func_020e3004((Struct_020e3004*)GetWirelessLockTable_020e2ff8());
    ResetEventSyncTable_020e3814((EventSyncEntry_020e3814*)GetEventSyncTable_020e3808());
    func_020e358c((Struct_020e358c*)GetJoinLock_020e3580());
    char* flagManager = func_0205ec34();
    char* questManager = GetQuestManager_02094d6c();
    if (GetRequestedMovie_020115a8((GameState_02000c9c_12*)gameState) == 0) {
        if (GetTitleState_0201201c(gameState) == 5 || GetGameMode_0200fb9c((char*)gameState) == 4) {
            func_0205facc(flagManager);
            ResetQuestManager_02095518((char*)questManager);
            ClearAlchemyRecipeEntries_020ac0dc();
        }
        LoadQuestIdTable_02096524(questManager);
    }
    *(int*)(flagManager + 0x480) = 0;
    *(int*)(flagManager + 0x47c) = 0;
    ResetColorFade_02070508((Struct_02108d5c*)GetColorFade_020704fc());
    SetMusicVolume_0209c2e0(&gMusicManager_02109bf4, 0x7f, 0);
    SetSoundEffectVolume_0205e944(&gSoundEffectManager_02108760, 0x7f);
    gMusicManager_02109bf4.unknown_c8_ &= ~4;
    ResetTimedMessageQueue_020d7a5c((Struct_0214e34c*)GetTimedMessageQueue_020d7a50());
    if (GetTitleState_0201201c(gameState) == 5 && GetGameMode_0200fb9c((char*)gameState) != 9) {
        SetGameMode_0200fb94((char*)gameState, 6);
    }

    LockStagedTextureVRAMCopying();
    DisableTextureImageVRAMBanks();
    DisableTexturePaletteVRAMBanks();
    DisableMainBGVRAMBanks();
    DisableSubBGVRAMBanks();
    DisableMainObjVRAMBanks();
    DisableSubObjVRAMBanks();
    InitTextureVRAM_ov017_0218d274(gameResources);
    MapVRAMBanksToTexturePalette(0x40);
    MapVRAMBanksToMainBG(0x10);
    *(volatile unsigned int*)0x4000000 &= ~0x7000000;
    *(volatile unsigned int*)0x4000000 &= ~0x38000000;
    *(volatile unsigned short*)0x400000a = (*(volatile unsigned short*)0x400000a & 0x43) | 4;
    *(volatile unsigned int*)0x4000000 = (*(volatile unsigned int*)0x4000000 & ~0x1f00) | 0x1300;
    SetMainDisplayAndBGMode_020c391c(1, 0, 1);
    SetSubBGMode_020c3984(0);
    *(volatile unsigned int*)0x4001000 = (*(volatile unsigned int*)0x4001000 & ~0x1f00) | 0x1300;
    MapVRAMBanksToSubBG(0x80);
    unsigned short* controlRegister = (unsigned short*)0x4001008;
    controlRegister[0] = (controlRegister[0] & 0x43) | 0x4e00;
    controlRegister[1] = (controlRegister[1] & 0x43) | 0xd00;
    MapVRAMBanksToMainObj(0x20);
    *(volatile unsigned int*)0x4000000 = (*(volatile unsigned int*)0x4000000 & 0xffcfffef) | 0x10;
    MapVRAMBanksToSubObj(0x100);
    *(volatile unsigned int*)0x4001000 = (*(volatile unsigned int*)0x4001000 & 0xffcfffef) | 0x10;
    UpdateVRAMStagingVRAMBanks();
    UnlockStagedTextureVRAMCopying();
    *(unsigned short*)0x4000304 &= ~0x8000;
    Nitro3D_FinishRender();
    func_020c51dc();
    ResetMatrixStacksToIdentity_020c537c();
    unsigned short* priorityControlRegister = (unsigned short*)0x4001008;
    *(unsigned short*)0x400000a &= ~3;
    *(unsigned short*)0x4000008 = (*(unsigned short*)0x4000008 & ~3) | 1;
    priorityControlRegister[0] = (priorityControlRegister[0] & ~3) | 1;
    priorityControlRegister[1] = (priorityControlRegister[1] & ~3) | 2;
    priorityControlRegister[2] = (priorityControlRegister[2] & ~3);
    func_0202ac74();
    SetPrintMode_02028d68(3);
    InitializeTextureImageAllocation(4, 1);
    InitializeTexturePaletteVRAMAllocation((unsigned int)((void*)0x4000), 1);

    UpdateLocalWirelessPlayerCount_0202c288(wireless);
    if (IsLocalWirelessOn_0202b7d8((int*)wireless) == 0) {
        SetProtagonistObjectIndex_020100a0(GameState::GetInstance(), 0);
    } else {
        GameState* gameState = GameState::GetInstance();
        SetProtagonistObjectIndex_020100a0(gameState, GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4*)wireless));
    }
    func_020c555c((int)&data_ov017_021d615c);
    func_ov017_021a02f0(gameResources);
    ClearGlobalFlags_020466f4((GlobalFlags_02038598_4*)globalFlags, 0x100);
    ActionTables_02108e10* actionTables = GetActionTables_020797dc();
    ClearActionTables_02079870((char*)actionTables);
    LoadActionTables_02079900(actionTables, (SafeAllocator*)gameResources->unknown_150_);
    LoadMapList_020998c4((Struct_020995c0*)mapList);
    void* overrides = GetZoneMusicOverrides_0209cb68();
    ResetZoneMusicOverrides_0209cbb8((Struct_0209cbb8*)overrides);
    LoadZoneMusicOverrides_0209cbcc(overrides);
    LoadWeaponPlacements_02099f6c((char*)GetWeaponPlacements_02099f60());
    ((SPRSprite*)(&gameResources->sprites_2b90_[11]))->Reset();
    int isAllocatorCreated = 0;
#if !defined(jpn)
    InitializeGameStrings();
    void* stringMemory = AllocateRoundedSize_02012d88((AllocatorUnion*)&gMainHeap_02114e20, 0x1866);
    if (stringMemory != 0) {
        ReserveGameStringMemory((void*)(stringMemory), 0x1866);
    }
    LoadGameStrings();
#endif
    if (GetGameMode_0200fb9c((char*)gameState) == 9) {
        isAllocatorCreated = 1;
        gameResources->unknown_c4_.CreateTypeA(AllocateRoundedSize_02012d88((AllocatorUnion*)&gMainHeap_02114e20, 0x30000), 0x30000);
        ((TextureArena*)(gameResources->unknown_f0c_))->Initialize(0x10, 0x10);
    }
    InitZone_02013718(zone, (int)gameResources->allocators_38_, (int)gameResources->textureArena_2cc_);
    InitCamera_0202df68(camera);
    InitKeyControlledCamera_020a2cf0((Struct_0204a120_2*)camera);
    InitFollowCamera_020a2010(camera);
    SetCamera_020100c4(gameState, (int)camera);
    ResetQueue_02046958((Struct_02046958*)gameResources->pTaskQueue_36fc_);
    ResetQueue_02046958((Struct_02046958*)gameResources->pModelLoadQueue_3700_);
    ResetQueue_02046958((Struct_02046958*)gameResources->pTaskQueue_3704_);
    ResetEquipMenuTask_ov017_021a124c(gameResources->pEquipMenuTask_3708_);
    int isWholePartyCreated;
    int isLoadSucceeded;
    int isLoadedGame = 0;
    Struct_ov017_0218b688_3* fieldMenuTask = gameResources->pFieldMenuTask_371c_;
    fieldMenuTask->unknown_24_ = isLoadedGame;
    fieldMenuTask->unknown_28_ = isLoadedGame;
    fieldMenuTask->unknown_2c_ = isLoadedGame - 1;
    isWholePartyCreated = isLoadedGame;
    int isStartingInPartyZone = isLoadedGame;
    int isWingsAndHaloTaskNeeded = isLoadedGame;

    if (GetGameMode_0200fb9c((char*)gameState) != 6 && GetGameMode_0200fb9c((char*)gameState) != 9) {
        if (GetRequestedMovie_020115a8((GameState_02000c9c_12*)gameState) != 0) {
            isWholePartyCreated = 1;
        } else {
            if (GetGameMode_0200fb9c((char*)gameState) == 0 || GetGameMode_0200fb9c((char*)gameState) == 5) {
                int isQuickSave = GetGameMode_0200fb9c((char*)gameState) == 5;
                isWholePartyCreated = isLoadedGame = 1;
                isStartingInPartyZone = !isQuickSave;
                if (GetTitleState_0201201c(gameState) == 6) {
                    isLoadSucceeded = 0;
                    if (LoadSaveData_020aaf84(var2, 0, isQuickSave, 0) != 0) {
                        if (LoadWifiSaveBlock_020ac864(isStartingInPartyZone == 0) != 0) {
                            isLoadSucceeded = 1;
                            if (isQuickSave != 0 && GetSaveHeaderStatus_020ab9c0(0) == 0 &&
                                func_020abca8() == 0) {
                                RequestErrorScreen_02011544((Struct_02011544*)gameState);
                                isLoadSucceeded = 0;
                            }
                        } else {
                            RequestErrorScreen_02011544((Struct_02011544*)gameState);
                        }
                    }
                    if (isLoadSucceeded == 0) {
                        isLoadedGame = 0;
                        isWholePartyCreated = isLoadedGame;
                        isStartingInPartyZone = isLoadedGame;
                    }
                }
            }
            if (GetGameMode_0200fb9c((char*)gameState) != 5) {
                InitFieldItemSpots_0208ea10(GetFieldItemSpotMarkers_0208e9e8(), 1);
            }
            gameState->mainTimestamp_ = GetCurrentTimestamp();
            gameState->altTimestamp_ = GetCurrentTimestamp();
        }

        if (isWholePartyCreated != 0) {
            char* party = (char*)GetParty_02010828(gameState);
            int orderCount = GetOwnPartyOrder_02011494((char*)gameState, ownPartyOrder);
            unsigned char* order;
            if (GetRequestedMovie_020115a8((GameState_02000c9c_12*)gameState) != 0) {
                order = ownPartyOrder;
            } else {
                order = (unsigned char*)(party + 0xf78);
                orderCount = *(unsigned char*)(party + 0xf7c);
            }
            for (int i = 0; i < orderCount; i++, order++) {
                int memberIndex = *order;
                if (memberIndex == GetProtagonistObjectIndex_020100a8(gameState)) {
                    CreatePartyMemberObject_ov017_0218f064(gameResources, memberIndex, 0x200, 1, 0);
                } else {
                    if (GetPartyMemberNPCCompanionKind_02011ff0(gameState, memberIndex) > 0) {
                        CreatePartyMemberObject_ov017_0218f064(gameResources, memberIndex, 4, 1, GetPartyMemberNPCCompanionKind_02011ff0(gameState, memberIndex));
                    } else {
                        CreatePartyMemberObject_ov017_0218f064(gameResources, memberIndex, 0x1000, 1, 0);
                    }
                    void* companion = GetCompanionByIndex_0200ff58(gameState, memberIndex);
                    if (companion != 0) {
                        SetLeaderObjectIndex_020546a0(companion, GetProtagonistObjectIndex_020100a8(gameState));
                    }
                }
                char* member = (char*)GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
                if (member != 0) {
                    char* memberData = func_02053c6c((unsigned char*)member);
                    if (memberData != 0 && (*(int*)(memberData + 0x18) & 1)) {
                        *(int*)(member + Enum_ov017_0218b688_396) |= 1;
                    }
                }
            }
            if (AddJoiningPattyMembers_020dcd40() != 0) {
                RebuildFieldPartyOrder_ov017_02191108(gameResources, 1, 1, 1, 1);
            }
        } else {
            CreatePartyMemberObject_ov017_0218f064(gameResources, 0, 0x200, 1, 0);
            if (isLoadedGame == 0) {
                SetVocationLevel_020897b4(0, 1, 6, 1, 1, 0, 0, 0, 0);
                CreateStartingPattyMembers_0201099c(gameState);
                g_keyManager.RefreshKeys();
                if (GetGameMode_0200fb9c((char*)gameState) == 0) {
                    InitZoneEntry_02070378((char*)zoneEntry);
                    zoneEntry->zoneId_0_ = 100;
                    SetStoryChapter_02010774((char*)gameState, 3);
                    SetStoryStep_020107a8((char*)gameState, 1);
                    SetStorySubStep_020107dc((char*)gameState, 1);
                    SetFlag_0206df6c(flagManager, (unsigned char*)(flagManager + 0x8c), 0xaed, 1);
                    GeneratePlayerId_020120f0(gameState);
                    GameObject* protagonist = gameState->GetProtagonist();
                    if (protagonist != 0) {
                        Struct_ov017_0218b688_2* memberData = (Struct_ov017_0218b688_2*)func_02053c6c((unsigned char*)protagonist);
                        if (memberData != 0) {
                            if (g_keyManager.TestKeysHeld(0x100)) {
                                memberData->gender_49c_0_ = 0;
                            } else if (g_keyManager.TestKeysHeld(0x200)) {
                                memberData->gender_49c_0_ = 1;
                            } else {
                                memberData->gender_49c_0_ = (unsigned char)func_02032370(2);
                            }
                        }
                    }
                } else if (GetGameMode_0200fb9c((char*)gameState) == 2) {
                    InitZoneEntry_02070378((char*)zoneEntry);
                    zoneEntry->zoneId_0_ = 0x1905;
                    zoneEntry->eventId_20_ = 0x53fc;
                    SetStoryChapter_02010774((char*)gameState, 1);
                    SetStoryStep_020107a8((char*)gameState, 1);
                    SetStorySubStep_020107dc((char*)gameState, 1);
                    GeneratePlayerId_020120f0(gameState);
                    char* member = (char*)GetPartyMemberBaseByIndex_0200ff1c(gameState, 0);
                    if (member != 0) {
                        char* memberData = func_02053c6c((unsigned char*)member);
                        if (memberData != 0) {
                            *(unsigned short*)(memberData + 0x496) = 0x4e24;
                        }
                    }
                    isWingsAndHaloTaskNeeded = 1;
                } else {
                    InitZoneEntry_02070378((char*)zoneEntry);
                    zoneEntry->zoneId_0_ = 1;
                    zoneEntry->unknown_7_ = 1;
                    zoneEntry->rotationY_1c_ = 0;
                    zoneEntry->position_10_[0] = 0;
                    zoneEntry->position_10_[1] = 0;
                    zoneEntry->position_10_[2] = 0;
                    SetStoryChapter_02010774((char*)gameState, 1);
                    SetStoryStep_020107a8((char*)gameState, 1);
                    SetStorySubStep_020107dc((char*)gameState, 1);
                    GeneratePlayerId_020120f0(gameState);
                }
            }
            if (isLoadedGame != 0) {
                char* party = (char*)GetParty_02010828(gameState);
                GameObject* protagonist = gameState->GetProtagonist();
                if (protagonist != 0) {
                    func_02039768(protagonist, party + 0x2c8d);
                }
            }
        }
        RebuildFieldPartyOrder_ov017_02191108(gameResources, 1, 1, 1, 1);
    }

    SetCameraTargetObjectIndex_020a2770(camera, GetOwnPartyLeaderObjectIndex_020100b0(gameState));
    if (GetRequestedMovie_020115a8((GameState_02000c9c_12*)gameState) == 0) {
        func_0201206c(gameState, rand());
        if (GetGameMode_0200fb9c((char*)gameState) != 5) {
            ClearFlagRange_0206dfe8(flagManager, 0x79e, 0x2bc);
        }
    }
    void* effectManager = GetEffectManager_02057924();
    ResetEffectManager_02057930((Struct_02057930*)effectManager);
    void* zones = GetActiveZones_02027ca4();
#if defined(jpn)
    func_02028894(zones, gameResources->unknown_d8_);
#else
    func_02028894(zones, gameResources->unknown_d8_, gameResources->unknown_27c_);
#endif
    void* popups = GetBattleNumberPopups_02039e70();
    ResetBattleNumberPopups_02039e7c(popups);
    void* messageWindow = GetMessageWindow_020421a0();
    InitMessageWindow_02042c68(messageWindow);
    CloseMessageWindow_02043124(messageWindow);
    SetMessageWindowTextureArena_02042b30(messageWindow, gameResources->messageTextureArena_87c_);
    LoadFieldIcons_ov017_0219b624(gameResources);
    LoadCommonFieldResources_ov017_0219ba0c(gameResources, 0);
    ((TextureArena*)((TextureVRAMArea_0203d028*)gameResources->messageTextureArena_87c_))->Reset();
    ((TextureArena*)((char*)gameResources->messageTextureArena_87c_))->Restore();
    InitMessageGlyphs_020432c4(messageWindow);
    ((TextureArena*)((char*)gameResources->messageTextureArena_87c_))->Save();
    if (GetGameMode_0200fb9c((char*)gameState) != 6 && GetGameMode_0200fb9c((char*)gameState) != 9) {
        gameResources->spriteX_3634_[0] = 0xd4;
        gameResources->spriteY_3646_[0] = 8;
        gameResources->spriteDragState_3658_[0] = 0;
        gameResources->spriteX_3634_[1] = 0xc0;
        gameResources->spriteY_3646_[1] = 8;
        gameResources->spriteDragState_3658_[1] = 0;
    }
    func_02020554(gameResources->pSubScreenDisplay_36d0_);
    *(int*)(gameResources->pSubScreenDisplay_36d0_ + 0x5a4) |= 1;
    void* noticeQueue = GetNoticeQueue_020936f8();
    func_020938f0(noticeQueue);
    func_0206ebf4((char*)gameResources->unknown_44c4_);
    void* battleJoinTable = GetBattleJoinTable_0207d78c();
    ResetBattleJoinTable_0207d798((Struct_0207d798*)battleJoinTable);
    char* lightingManager = (char*)LightingManager::GetInstance();
    *(float*)(lightingManager + 0x94) = gameState->GetDayTimer();
    *(int*)(lightingManager + 0x98) = gameState->GetTimeOfDay();
    if (GetGameMode_0200fb9c((char*)gameState) != 6 && GetGameMode_0200fb9c((char*)gameState) != 9) {
        char* flagManager = func_0205ec34();
        if (func_0206dfb0((int)flagManager, (unsigned char*)(flagManager + 0x8c), 0x1142) != 0) {
            isStartingInPartyZone = 0;
        }
        if (isStartingInPartyZone == 1) {
            SendPartyToReturnZone_ov017_0219bfb4(1, 0);
        } else {
            ResetZoneLoadTask_ov017_0219e310((unsigned char*)gameResources->pZoneLoadTask_370c_, 0);
            AppendToQueue_020469b4((Queue_0201bdac_2*)gameResources->pTaskQueue_36fc_, (QueueNode_0201bdac*)gameResources->pZoneLoadTask_370c_);
            UpdateTaskQueue_ov017_021a3498((Queue_0203d028_4*)gameResources->pTaskQueue_36fc_);
            if (func_0206dfb0((int)flagManager, (unsigned char*)(flagManager + 0x8c), 0x1142) != 0) {
                ResetEventTask_ov017_021baedc(gameResources->pEventTask_3734_, 1);
                *(unsigned short*)(gameResources->pEventTask_3734_ + 8) = 0x730a;
                AppendToQueue_020469b4((Queue_0201bdac_2*)gameResources->pTaskQueue_36fc_, (QueueNode_0201bdac*)gameResources->pEventTask_3734_);
            }
        }
    }
    if (GetGameMode_0200fb9c((char*)gameState) == 6 || GetGameMode_0200fb9c((char*)gameState) == 9) {
        void* menuTask = gameResources->pMenuTask_3b4c_;
        ResetMenuTask_ov017_021b2174((unsigned char*)menuTask);
        if (GetGameMode_0200fb9c((char*)gameState) == 6) {
            SetMenuTaskFileName_ov017_021b2ba0((MenuTask_0206f81c_2*)menuTask, (char*)&data_ov017_021d736c);
            SetMenuTaskSetupFunction_ov017_021b2bd0(menuTask, (int)SetupTitleMenu_ov004_0216e9cc, OVERLAY_ID(4));
        } else if (GetGameMode_0200fb9c((char*)gameState) == 9) {
            SetMenuTaskFileName_ov017_021b2ba0((MenuTask_0206f81c_2*)menuTask, (char*)&data_ov017_021d7378);
            SetMenuTaskSetupFunction_ov017_021b2bd0(menuTask, (int)func_ov004_0216f854, OVERLAY_ID(4));
        }
        AppendToQueue_020469b4((Queue_0201bdac_2*)gameResources->pTaskQueue_36fc_, (QueueNode_0201bdac*)menuTask);
    }
    func_020ca458(0, (void*)0x6000000, GetMainBGAssignedVRAMSize());
    WaitForVBlank_020c9820();
    TurnOnMainDisplay_020c38d4();
    *(volatile unsigned int*)0x4001000 |= 0x10000;
    ResetGameSpeedAndDeltaTime_02010124((GameState_0200f3a4_9*)gameState);
    SetGraphicsDMAChannel_020c3a0c(0);
    unsigned long long previousTimestamp = GetCurrentTimestamp();
    void* modelLoadQueue = gameResources->pModelLoadQueue_3700_;
    while (GetQueueHeadType_02046b24((QueueNode_02015438**)modelLoadQueue) == 0x13) {
        backgroundLoader->RemoveAllLocks();
        UpdateTaskQueue_ov017_021a3498((Queue_0203d028_4*)modelLoadQueue);
    }
    RecordEquippedWardrobeItems_0206e424(flagManager, 0);
    if (isWingsAndHaloTaskNeeded != 0) {
        ResetWingsAndHaloTask_ov017_021bdbf0((unsigned char*)gameResources->pWingsAndHaloTask_3b60_);
        gameResources->pWingsAndHaloTask_3b60_[0x11] = 2;
        AppendToQueue_020469b4((Queue_0201bdac_2*)gameResources->pTaskQueue_36fc_, (QueueNode_0201bdac*)gameResources->pWingsAndHaloTask_3b60_);
    }
    if (GetRequestedMovie_020115a8((GameState_02000c9c_12*)gameState) != 0) {
        ClearRequestedMovie_020115c0((Struct_02000c9c_14*)gameState);
    }
    FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
    func_0202ad30();
    LoadScreenBufferToMainBG1_0202adf0();

    for (;;) {
        int hasExtraSleeps = 0;
        if (TestFlags00((GameResources*)gameResources, 0x4000) != 0) {
            hasExtraSleeps = 1;
        }
        UpdateInput_02012efc();
        GameState::GetInstance();
        func_0205ec34();
        UpdateFontLoad_02094b4c(fontLoader);
        int isExiting = 0;
        if (gameResources->isExitRequested_4324_ == 1) {
            gameResources->isExitRequested_4324_ = 0;
            isExiting = 1;
        }
        if (IsErrorScreenRequested_02011570((Struct_02000c9c_9*)gameState) != 0) {
            if (IsBrightnessTransitionActive((GameResources*)gameResources) == 0) {
                isExiting = 1;
            }
        }
        if (GetRequestedMovie_020115a8((GameState_02000c9c_12*)gameState) != 0 && IsQueueEmpty_02046b08((void**)gameResources->pTaskQueue_36fc_) != 0) {
            isExiting = 1;
            InitZoneEntry_02070378((char*)zoneEntry);
            zoneEntry->zoneId_0_ = *(unsigned short*)zone;
            zoneEntry->unknown_7_ = isExiting;
            GameObject* currentLeader = gameState->GetUnknownGameObject();
            if (currentLeader != 0) {
                *(Vector3i*)zoneEntry->position_10_ = *(Vector3i const*)((char*)currentLeader + 0x44);
                zoneEntry->rotationY_1c_ = currentLeader->obj3D_.rotation_.y;
            }
            if (func_020115d0((Struct_020115d0*)gameState) != 0) {
                zoneEntry->eventId_20_ = func_020115e8(gameState);
                func_02011600(gameState);
                if (LoadEventRecord_02071574((unsigned short)zoneEntry->eventId_20_, (Struct_02071488*)eventRecord) != 0) {
                    zoneEntry->zoneId_0_ = *(unsigned short*)(eventRecord + 0xe);
                    zoneEntry->unknown_7_ = 0;
                }
            }
            if (func_02011610(gameState) != 0) {
                zoneEntry->scriptedBattleId_28_ = func_02011628(gameState);
                func_02011634(gameState);
            }
        }
        if (isExiting != 0) {
            if (GetGameMode_0200fb9c((char*)gameState) != 2) {
                func_020bc028(0);
            }
            func_020d84e0();
            StopLocalWireless_0202aff4(wireless);
            SetMainBrightness((GameResources*)gameResources, -16, 0);
            SetSubBrightness((GameResources*)gameResources, -16, 0);
            if (GetGameMode_0200fb9c((char*)gameState) == 8) {
                SetMainBrightness((GameResources*)gameResources, 16, 0);
                SetSubBrightness((GameResources*)gameResources, 16, 0);
            }
            break;
        }
        UpdateMessageWindowSpriteLoad_02043368(messageWindow);
        UpdateGameFrame_ov017_0218cbd4(gameResources);
        UpdateCombatantAppearances_ov017_02191cc0(gameResources);
        if (data_ov017_021d82e0.unknown_0_ == 0 && TestFlags04((GameResources*)gameResources, 1) == 0) {
            DrawGameFrame_ov017_02195a20(gameResources);
        }
        if (hasExtraSleeps != 0) {
            SleepOrCycleCurrentContext_020d9834(1);
        }
        UpdateJingle_0209c840(&gMusicManager_02109bf4);
        PlayPendingSound_0203aa08(&gSoundEffectManager_02108760);
        UpdateSound_020bbd9c();
        CleanInvalidateOAMBuffers_0203bd88(oamManager);
        DrawMessageGlyphs_0204359c(messageWindow, Enum_ov017_0218b688_24);
        if (hasExtraSleeps != 0) {
            SleepOrCycleCurrentContext_020d9834(1);
        } else {
            SleepOrCycleCurrentContext_020d9834(0);
        }
        backgroundLoader->RemoveAllLocks();
        FlushNPCSpriteTextures_0203dd94((char*)npcManager);
        func_ov017_0219a188(gameResources);
        func_ov017_021a63cc(gameResources);
        if (data_ov017_021d82e0.unknown_0_ == 0) {
            int currentNumTicks = gameState->currentNumTicks_;
            for (int i = 1; i < 2 - currentNumTicks; i++) {
                WaitForVBlank_020c9820();
            }
            Swap3DBuffers_020d86d0(1, 0);
            gameResources->allowBrightnessApply_28_ = 1;
            WaitForVBlank_020c9820();
        }
        if (data_ov017_021d82e0.unknown_0_ != 0) {
            gameState->CalculateDeltaTime(0);
        } else {
            unsigned long long now = GetCurrentTimestamp();
            gameState->CalculateDeltaTime(((now - previousTimestamp) * 64000) / 33514);
        }
        previousTimestamp = GetCurrentTimestamp();
        data_02114e50++;
        CopyTaskQueueToVRAM_ov017_021a4358((int)gameResources->pTaskQueue_36fc_);
        UploadOAMBuffers_0203bdb0((OAMManager_0203bdb0*)oamManager);
        int var66 = 1;
        if (GetQueueHeadType_02046b24((QueueNode_02015438**)gameResources->pTaskQueue_36fc_) == 2) {
            Struct_ov017_0218b688_4* equipMenu = (Struct_ov017_0218b688_4*)GetEquipMenu_ov017_021a193c((int*)gameResources->pEquipMenuTask_3708_);
            if (equipMenu != 0 && IS_OBJ_FLAG2_SET(equipMenu)) {
                var66 = 0;
            }
        }
        UpdateMessageWindowGraphics_020439b0(messageWindow, var66);
        LoadPendingEffectResources_020579ec((Struct_020579ec**)effectManager);
        DrawPutMapAwayButton_ov017_021a63d0(gameResources);
        func_ov017_0219a18c(gameResources);
        UploadBGScreenBuffers_0203ba74(bgVRAMManager);
        func_02027438(gameResources->pSubScreenDisplay_36d0_);
#if !defined(jpn)
        ScrollMapNamePlate_020275e4((Struct_020275e4*)gameResources->pSubScreenDisplay_36d0_);
#endif
        if (hasExtraSleeps != 0) {
            SleepOrCycleCurrentContext_020d9834(1);
        }
    }

    if (IsErrorScreenRequested_02011570((Struct_02000c9c_9*)gameState) != 0) {
        SetMainBrightness((GameResources*)gameResources, -16, 0);
        SetSubBrightness((GameResources*)gameResources, -16, 0);
    }
    if (GetGameMode_0200fb9c((char*)gameState) != 2) {
        if (GetLoadedSoundSet_0205eac8((Struct_0205eac8*)&gSoundEffectManager_02108760) != 100) {
            LoadSoundEffectSet_0205ea20(&gSoundEffectManager_02108760, 100);
        }
        ResetMusic_0209c20c((Struct_02109bf4_3*)&gMusicManager_02109bf4);
        ResetSoundEffects_0205e8ec((SoundEffectManager_0205e8ec*)&gSoundEffectManager_02108760);
        UpdateSound_020bbd9c();
    }
    gMusicManager_02109bf4.unknown_c8_ &= ~4;
    EndQueuedTasks_ov017_021a3ef0(gameResources->pTaskQueue_36fc_);
    ResetNPCManager_0203cfb4((NPCManager_0203cfb4*)npcManager);
    UnloadFieldObjects_ov017_021a316c(gameResources);
    for (int i = 0; i < 0x12; i++) {
        ((SPRSprite*)(&gameResources->sprites_2b90_[i]))->Release();
    }
    ClearActionTables_020798b8((char*)actionTables);
    DestroyMessageWindow_02043000((char*)messageWindow);
    ResetNoticeQueue_020939ac(noticeQueue);
    ReleaseBattleNumberPopupSprites_0203a54c((BattleNumberPopups_0203a54c*)popups);
    ClearEffectManager_02057978((Struct_02057930*)effectManager);
    ResetActiveZones_020287b4(zones);
    RemoveAllPartyMembers_ov017_02190238(gameResources);
    func_02013750(zone, 1);
    func_020998ac((int*)mapList);
    FreeZoneMusicOverrides_0209cd24((Struct_0209cbb8*)overrides);
    ResetBattleJoinTable_0207d798((Struct_0207d798*)battleJoinTable);
    UnloadFieldIcons_ov017_0219b938(gameResources);
    func_ov017_0219bc50((unsigned char*)gameResources);
    if (GetGameMode_0200fb9c((char*)gameState) == 9 && isAllocatorCreated == 1) {
        void* block = gameResources->unknown_c4_.GetSignedAllocator();
        if (block != 0) {
            gameResources->unknown_c4_.Destroy();
            func_02012da4((AllocatorUnion*)&gMainHeap_02114e20, block);
        }
        SetGameMode_0200fb94((char*)gameState, 6);
        SetTitleState_02012010(gameState, 2);
    }
    int allocatorLayout = gameResources->allocatorLayout_2b08_;
    if (allocatorLayout == 0) {
        func_ov017_021a0790((char*)gameResources);
    } else if (allocatorLayout == 1) {
        func_ov017_021a0964((char*)gameResources);
    } else if (allocatorLayout == 2) {
        func_ov017_021a0ba8((char*)gameResources);
    } else if (allocatorLayout == 3) {
        func_ov017_021a0f40((char*)gameResources);
    } else if (allocatorLayout == 4) {
        func_ov017_021a1114((char*)gameResources);
    } else if (allocatorLayout == 5) {
        func_ov017_021a0d6c((char*)gameResources);
    }
    func_ov017_021a0470(gameResources);
    ClearGameObjects_0200fd58(gameState);
    ClearSubOverlayStack_020a1edc();
    ClearOverlayStack_020a1de4();
    *(volatile unsigned int*)0x4000000 &= ~0xe000;
    data_ov017_021d82e0.gameResources_4_ = 0;
#if !defined(jpn)
    DestroyGameStrings();
#endif
    SafeAllocator::GetLiveCount();
    SetResources_0200fb84((int*)gameState, 0);
    InitFollowCamera_020a2010(camera);
    InitKeyControlledCamera_020a2cf0((Struct_0204a120_2*)camera);
    InitCamera_0202df68(camera);
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
