#include <globaldefs.h>
extern unsigned char g_fileScratchSpace[0x30000];
#include "Resource/FontBankLoader.h"
#include "World/ZoneChest.h"
#include "Combat/ActorAction.h"
#include "GameState/Overlay17DayCycle.h"
#include "Filesystem/BackgroundLoader.h"
#include "World/LootableContainer.h"
#include "GameState/GameState.h"
#include "Resource/Brightness.h"
#include "NitroSDK/Memory.h"
#include "Filesystem/FileIO.h"

#if defined(jpn)
#define func_ov017_021901ac func_ov017_02190d90
#endif

#if defined(jpn)
#define func_02099950 func_0209b684
#endif

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define func_02011584 func_020112f4
#endif


#if defined(jpn)
#define func_020daf90 func_020dc998
#endif


#if defined(jpn)
enum { Enum_ov017_0219e384_9196 = 0x240c, Enum_ov017_0219e384_2112 = 0x860, Enum_ov017_0219e384_17582 = 0x41fe, Enum_ov017_0219e384_17580 = 0x41fc, Enum_ov017_0219e384_17129 = 0x40c9, Enum_ov017_0219e384_14080 = 0x34f0, Enum_ov017_0219e384_14084 = 0x34f4, Enum_ov017_0219e384_14072 = 0x34e8, Enum_ov017_0219e384_15004 = 0x388c, Enum_ov017_0219e384_10271 = 0x285f, Enum_ov017_0219e384_14132 = 0x3524, Enum_ov017_0219e384_9144 = 0x23d8, Enum_ov017_0219e384_6240 = 0x1860, Enum_ov017_0219e384_14076 = 0x34ec, Enum_ov017_0219e384_23724 = 0x5a4c, Enum_ov017_0219e384_14104 = 0x3508, Enum_ov017_0219e384_14032 = 0x34c0, Enum_ov017_0219e384_32608 = 0x7c8c, Enum_ov017_0219e384_10118 = 0x27c6, Enum_ov017_0219e384_10116 = 0x27c4, Enum_ov017_0219e384_10120 = 0x27c8, Enum_ov017_0219e384_10100 = 0x27b4, Enum_ov017_0219e384_10112 = 0x27c0, Enum_ov017_0219e384_17586 = 0x4202, Enum_ov017_0219e384_174 = 0xfe, Enum_ov017_0219e384_17408 = 0x4100 };
#else
enum { Enum_ov017_0219e384_9196 = 0x23ec, Enum_ov017_0219e384_2112 = 0x840, Enum_ov017_0219e384_17582 = 0x44ae, Enum_ov017_0219e384_17580 = 0x44ac, Enum_ov017_0219e384_17129 = 0x42e9, Enum_ov017_0219e384_14080 = 0x3700, Enum_ov017_0219e384_14084 = 0x3704, Enum_ov017_0219e384_14072 = 0x36f8, Enum_ov017_0219e384_15004 = 0x3a9c, Enum_ov017_0219e384_10271 = 0x281f, Enum_ov017_0219e384_14132 = 0x3734, Enum_ov017_0219e384_9144 = 0x23b8, Enum_ov017_0219e384_6208 = 0x1840, Enum_ov017_0219e384_14076 = 0x36fc, Enum_ov017_0219e384_23724 = 0x5cac, Enum_ov017_0219e384_14104 = 0x3718, Enum_ov017_0219e384_14032 = 0x36d0, Enum_ov017_0219e384_32608 = 0x7f60, Enum_ov017_0219e384_10118 = 0x2786, Enum_ov017_0219e384_10116 = 0x2784, Enum_ov017_0219e384_10120 = 0x2788, Enum_ov017_0219e384_10100 = 0x2774, Enum_ov017_0219e384_10112 = 0x2780, Enum_ov017_0219e384_17586 = 0x44b2, Enum_ov017_0219e384_174 = 0xae, Enum_ov017_0219e384_17408 = 0x4400 };
#endif

#if defined(jpn)
enum { Enum_ov017_0219e384_52 = 0x54, Enum_ov017_0219e384_728 = 0x228 };
#else
enum { Enum_ov017_0219e384_52 = 0x34, Enum_ov017_0219e384_728 = 0x2d8 };
#endif

struct Struct_ov009_0218aa28 { int unknown_0_[3]; };

struct Struct_ov017_0219e384_2 {
	unsigned char unknown_0_;
	unsigned char isFinished_1_;
	unsigned char unknown_2_[6];
	unsigned char state_8_;
	unsigned char unknown_9_;
	unsigned char isMusicRestarted_a_;
	unsigned char isWaitOver_b_;
	unsigned char unknown_c_[2];
	unsigned short brokenPotOrBarrelMask_e_;
	unsigned short openDoorMask_10_;
	short unknown_12_;
	short unknown_14_;
	short unknown_16_;
	short unknown_18_;
	short unknown_1a_;
	short unknown_1c_;
	unsigned char unknown_1e_;
	unsigned char unknown_1f_;
	unsigned char unknown_20_;
	unsigned char unknown_21_;
	unsigned short unknown_22_;
	unsigned short arrivalEventId_24_;
	unsigned char unknown_26_[2];
	int replyWaitTime_28_;
};

struct Struct_ov017_0219e384 {
	int inline_ov017_0219e384() const { SDK_NULL_ASSERT(this); return arrivalEventId_24_; }

	unsigned short zoneId_0_;
	unsigned char unknown_2_[8];
	unsigned char isSetupSkipped_a_;
	unsigned char unknown_b_;
	unsigned char hasEntrySound_c_;
	unsigned char unknown_d_;
	unsigned char unknown_e_;
	unsigned char unknown_f_;
	int position_10_[3];
	short rotationY_1c_;
	short lastScriptedBattleId_1e_;
	int eventId_20_;
	int arrivalEventId_24_;
	int scriptedBattleId_28_;
	int battleZoneId_2c_;
	unsigned char unknown_30_[0x33];
	unsigned char unknown_63_;
	unsigned char unknown_64_;
	unsigned char unknown_65_[2];
	unsigned char unknown_67_;
	unsigned char unknown_68_;
	unsigned char unknown_69_;
	unsigned char unknown_6a_[2];
	short unknown_6c_;
	unsigned char loadFlags_6e_;
};

struct Struct_ov017_0219e384_3 {
	short inline_ov017_0219e384_2() const { SDK_NULL_ASSERT(this); return objectIndex_4_; }

	unsigned char unknown_0_[4];
	short objectIndex_4_;
	unsigned char unknown_6_[0x3e];
	int position_44_[3];
	unsigned char unknown_50_[4];
	int rotationY_54_;
	unsigned char unknown_58_[0x60];
	unsigned short nodeIndex_b8_;
	unsigned char unknown_ba_[4];
	unsigned char motion_be_;
	unsigned char unknown_bf_[3];
	unsigned char flags_c2_;
	unsigned char unknown_c3_[0x6d];
	unsigned int* pStatus_130_;
	unsigned char unknown_134_[0x2c];
	unsigned char unknown_160_[6];
	unsigned short unknown_166_;
	unsigned char unknown_168_[2];
	unsigned short unknown_16a_;
#if defined(jpn)
	unsigned char unknown_16c_[0x3a];
#else
	unsigned char unknown1_16c_[0x46];
#endif
	unsigned short battleId_1b2_;
};

struct Struct_ov017_0219e384_4 {
	unsigned char unknown_0_[0xbe];
	unsigned char motion_be_;
	unsigned char unknown_bf_[0x71];
	int unknown_130_;
	unsigned char unknown_134_[0x32];
	unsigned short targetObjectIndex_166_;
	unsigned char unknown_168_[2];
	unsigned short id_16a_;
};

static inline int inline_ov017_0219e384_3(struct Struct_ov017_0219e384_4* arg0) {
	return *(int*)((char*)arg0 + 0x130);
}

struct Struct_ov017_0219e384_5 {
	unsigned char isZoomDisabled_0_0_ : 1;
	unsigned char unknown_0_1_ : 7;
};

struct Struct_ov017_0219dc90_5 {
	unsigned char unknown_0_[2];
	unsigned char isQueued_2_;
	unsigned char unknown_3_[5];
	void* pActiveZone_8_;
	unsigned char unknown_c_[5];
	unsigned char mapType_11_;
	unsigned short bossMonsterId_12_;
#if !defined(jpn)
	unsigned char unknown_14_[4];
#endif
};

struct Struct_ov017_0219dc90_2 {
	unsigned char unknown_0_[2];
	unsigned short slotIndex_2_0_ : 2;
	unsigned short unknown_2_2_ : 2;
	unsigned short unknown_2_4_ : 12;
	unsigned short openDoorMask_4_;
	unsigned char unknown_6_[7];
	unsigned char unknown_d_;
#if defined(jpn)
	unsigned char unknown_e_[6];
#else
	unsigned char unknown1_e_[0xa];
#endif
	int nodeGraph_18_[3];
	unsigned char unknown_24_[0x10];
	int unknown_34_;
};

struct Struct_ov017_0219e384_6 {
	unsigned char unknown_0_[0xf78];
	unsigned char memberObjectIndices_f78_[4];
	unsigned char memberCount_f7c_;
	unsigned char npcCompanionKind_f7d_;
};

struct Struct_ov017_0219e384_7 {
	unsigned char unknown_0_;
	unsigned char protagonistObjectIndex_1_;
	unsigned short monsterIndex_2_;
	unsigned short battleId_4_;
	unsigned short unknown_6_;
	int scriptedBattleId_8_;
	unsigned char unknown_c_;
	unsigned char unknown_d_;
	unsigned char unknown_e_;
	unsigned char unknown_f_;
	unsigned char unknown_10_;
	unsigned char unknown_11_;
	unsigned char timeOfDayIndex_12_;
	unsigned char unknown_13_;
	int unknown_14_;
};

struct Struct_ov017_0219e384_8 {
	unsigned char unknown_0_[0xc];
	int zoneId_c_;
	unsigned char unknown_10_[0x24];
};

struct Struct_ov017_0219e384_9 {
	unsigned int inEventDataLength_0_;
	unsigned int archiveLength_4_;
	void* pTreasureArchive_8_;
	struct Struct_ov017_0219e384_7 monsterBattleRequest_c_;
	struct Struct_ov017_0219e384_7 battleRequest_24_;
	Struct_02014900 unknown_3c_;
	Struct_02014900 followerPosition_48_;
	Struct_02014900 orbitTarget_54_;
	Struct_02014900 leaderOffset_60_;
};

struct Struct_ov017_0219e384_10 {
	Struct_02014900 leaderPosition_0_;
	signed char zoneEntryEventId_c_;
	unsigned char unknown_d_[0x2b];
	struct Struct_ov017_0219e384_8 enterTriggerResult_38_;
	struct Struct_ov017_0219e384_7 battleRequest_6c_;
	Struct_02014900 newLeaderPosition_84_;
	Struct_02014900 oldLeaderPosition_90_;
	char zoneName_9c_[0x10];
	struct Struct_ov017_0219e384_8 leaveTriggerResult_ac_;
};

struct Struct_ov017_0219e384_11 {
	unsigned char unknown_0_[2];
	unsigned char isQueued_2_;
	unsigned char unknown_3_[5];
	unsigned short eventId_8_;
#if defined(jpn)
	unsigned char unknown_a_[0x8d];
#else
	unsigned char unknown1_a_[0x91];
#endif
	unsigned char unknown_9b_;
	unsigned char unknown_9c_;
};

struct Struct_ov017_0219e384_12 { unsigned char unknown_0_[0x28]; };
struct Struct_01ff91ac_19;
struct LocalWireless_0202b2f0;
struct BackgroundLoader;
struct Struct_01ff91ac_20 { unsigned short unknown_0_; unsigned short unknown_2_; };

extern "C" struct Struct_ov017_0219e384* GetZoneEntry_0200fd0c(GameState*);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" void* func_02011584(void* arg0);
extern "C" struct Struct_ov017_0219dc90_2* GetActiveZones_02027ca4(void);
extern "C" void* func_0205ec34(void);
extern "C" struct LocalWireless_0202b2f0* func_0202ae18(void);
extern "C" void* func_020d6c00(void);
extern "C" int IsOnLadder_02039d7c(char* object);
struct Vector3i;
extern "C" void ApplyQuestersRestLevelToZoneEntry_02097cac(void* questersRest);
struct Struct_0208f944;
extern "C" void func_0208f944(Struct_0208f944*);
extern "C" void func_020a696c(void* arg0, int arg1, int arg2);
struct Struct_02095924_2;
extern "C" void* func_02099950(Struct_02095924_2*, int);
extern "C" int GetZoneMusicIndex_0209cd50(int zoneId);
struct Struct_0209cae8;
extern "C" int GetMusicIndex_0209cae8(Struct_0209cae8*);
struct MusicManager_02109bf4_4;
extern "C" void StopMusic_0209c678(MusicManager_02109bf4_4*, int);
extern "C" int func_0203adfc(void* arg0, void* arg1);
extern "C" void StopStream_0203ad88(void* manager, void* handle, int fadeDuration);
struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*, int, int);
struct Struct_02018300_3;
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3*, int);
extern "C" void func_ov017_021c4664(int arg0, struct Struct_ov009_0218aa28 arg1, int arg2);
extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);
extern "C" int GetOwnPartyLeaderObjectIndex_020100b0(GameState*);
extern "C" void func_ov017_021d035c(unsigned char arg0, unsigned char arg1, unsigned char arg2);
extern "C" void func_ov017_021d257c(unsigned char arg0, int arg1);
extern "C" int RunTrigger_020649b0(void* flagManager, int triggerType, void* triggerResult);
extern "C" void RunDeferredTriggerActions_0206f81c(void* triggerResult);
int IsBrightnessTransitionActive(GameResources*);
extern "C" int IsPerformingGesture_020535c8(signed char* gameObject);
extern "C" void StopGesture_020531f0(void* gameObject);
extern "C" int IsQueueEmpty_02046b08(void** queue);
extern "C" void* func_020daf90(void);
struct Queue_02038598_5;
extern "C" int IsTypeInQueue_02046b60(Queue_02038598_5*, int);
extern "C" int func_020db2d4(void* arg0);
extern "C" void SetLoadingIndicator_020daf9c(int isShown, int isFadeWaitSkipped, int isScreenBlanked, int isMainScreenForced);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
struct LocalWireless_0202c1a4;
extern "C" void* GetOwnProtagonistObjectIndex_0202c1a4(LocalWireless_0202c1a4*);
extern "C" void SetLocalWirelessPlayerDisconnected_0202c5bc(struct LocalWireless_0202b2f0* wireless, int protagonistObjectIndex);
extern "C" void SetGlobalFlags_020466e4(unsigned int*, unsigned int);
extern "C" void SwitchFieldZone_ov017_0219d250(void* gameResources, unsigned char arg1);
extern "C" int func_020bc0f8(int arg0, int arg1);
extern "C" void PlacePartyOnZoneEntry_ov017_0219c598(int requestedPosition, int requestedFacing, int isForced);
extern "C" int ActivateZone_02028a54(struct Struct_ov017_0219dc90_2* activeZones, int zoneId);
struct ActiveZone_020fdd44;
extern "C" struct Struct_ov017_0219dc90_2* FindActiveZone_02028bd0(ActiveZone_020fdd44*, int);
extern "C" int func_0201b588(int arg0);
struct Struct_ov017_0219dc90_3;
extern "C" void ResetZoneMonsterLoadTask_ov017_021b46d8(Struct_ov017_0219dc90_3*);
extern "C" int func_0201b5d8(int arg0);
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
extern "C" void AppendToQueue_020469b4(Queue_0201bdac_2*, QueueNode_0201bdac*);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" void func_ov017_021c4854(Zone3D* arg0, int arg1, int arg2, int* arg3, int arg4, int arg5);
extern "C" int TestPartyMemberFlags_02039790(void* partyMember, int flagMask);
extern "C" void func_ov017_021bd4d0(void* arg0, unsigned char arg1, int arg2, int arg3);
extern "C" void SendNPCCompanion_ov017_021ce400(unsigned char npcCompanionKind, int zoneId);
extern "C" void* GetFieldItemSpots_0208e0a8(void);
extern "C" void LoadFieldItemSpots_0208e520(void* itemSpots, void* mapShortName);
extern "C" int sprintf(char* arg0, const char* arg1, ...);
extern "C" char* strcpy(char* arg0, const char* arg1);
extern "C" int IsQuestersRestZone_020981e4(int, int);
extern "C" int IsQuestersRestLobbyZone_02098210(int, int);
extern "C" void* GetFieldItemSpotMarkers_0208e9e8(void);
extern "C" signed char* GetFollowCamera_020100f8(char*);
struct Struct_0209c3b4_2;
extern "C" void PlayMusic_0209c3b4(Struct_0209c3b4_2*, int);
struct Struct_0201bdac_4;
extern "C" int IsPartyDead_02086b98(Struct_0201bdac_4*);
struct Struct_0209caa0;
extern "C" void SetMusicVolumeHalved_0209caa0(Struct_0209caa0*, int);
extern "C" void RestoreStoryProgressForZone_02064b98(unsigned char*, int);
struct GlobalFlags_02038598_4;
extern "C" void ClearGlobalFlags_020466f4(GlobalFlags_02038598_4*, unsigned int);
struct Struct_0208f3a8;
extern "C" void func_0208f3a8(Struct_0208f3a8*);
extern "C" void LoadZoneTriggers_0206461c(void* flagManager, void* currentMap);
extern "C" void* GetQuestManager_02094d6c(void);
extern "C" void func_02095b30(void* arg0, int arg1);
extern "C" void SetUpQuestersRestZone_02097ec8(void* questersRest);
extern "C" void ReloadFieldObjects_ov017_021a2fa0(void* gameResources);
extern "C" void func_ov017_0219e180(void* arg0, int arg1);
extern "C" void BuildFieldItemSpotMarkers_0208f168(void* itemSpotMarkers, void* allocator);
extern "C" void _ZN8Object3D10SetField06Et(void* arg0, int arg1);
extern "C" void QueueGrottoEntryTask_0208fc30(void* activeGrotto);
struct Struct_020733c8;
extern "C" void ResetFieldMonsterSpawnTimer_020733c8(Struct_020733c8*);
extern "C" int FindNearestNodeGraphNodeIndex_02028460(int* graph, int* position);
extern "C" void func_ov017_021901ac(void* arg0);
extern "C" void PlaceShipOnZoneEntry_020a6aac(void* gameResources, int zoneId, int previousZoneId);
extern "C" void PlaceStarflightOnZoneEntry_020acecc(void* gameResources, int zoneId, int previousZoneId);
extern "C" int func_ov017_021a01f4(void* arg0, int arg1, int arg2, void* arg3, int* arg4);
extern "C" void StartZoneEntryEvent_ov017_0219fc88(void* task, int eventId);
extern "C" void ResetBattleManager_ov017_021b6f18(void* battleManager);
extern "C" void func_ov017_02196c08(unsigned char*);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState*);
extern "C" void SetTreasureMapBossFlags_ov017_021b6e70(struct Struct_ov017_0219e384_7* request, int monsterIndex);
extern "C" void ApplyBattleRequest_ov017_021b7104(void* battleManager, struct Struct_ov017_0219e384_7* request);
extern "C" int RunZoneEnterTrigger_020649f4(void* flagManager, void* triggerResult);
struct Struct_02013fb4;
extern "C" int FindZoneEntryEvent_0208dc00(Struct_02013fb4*, int, int);
extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);
extern "C" void func_ov017_021bba08(struct Struct_ov017_0219e384_11* arg0, void* arg1);
extern "C" void SetFlag_0206df6c(void* flagManager, unsigned char* flags, int flagIndex, int isSet);
extern "C" void func_ov017_021d23bc(unsigned short arg0);
extern "C" void SetFollowCameraHomeAngle_020a2788(void* camera, short homeAngle);
struct Struct_020a27cc;
extern "C" void func_020a27cc(Struct_020a27cc*);
struct Struct_020a2800;
extern "C" void SetDefaultFollowCameraView_020a2800(Struct_020a2800*);
extern "C" void func_020a2830(void* arg0);
struct Struct_020a2868;
extern "C" void func_020a2868(Struct_020a2868*);
struct Struct_0204a170;
extern "C" int GetKeyControlledCameraMode_020a3570(Struct_0204a170*);
extern "C" void SetCameraOrbitTarget_0202ec5c(char*, int*);
extern "C" void ApplyZoneCameraFeature_ov017_021982ac(void* gameResources);
extern "C" void ResetFollowCameraAngle_020a2718(char*);
extern "C" void RestartMapDisplay_020dc2d0(int modeOverride);
struct FollowCamera_020a2cbc;
extern "C" void SetFollowCameraZoomAllowed_020a2cbc(FollowCamera_020a2cbc*, int);
extern "C" void ApplyEventFlagsToMap_020ae53c(int isSendAllowed);
extern "C" void func_020a8740(void);
extern "C" void InvalidatePartyMapIcons_02026b7c(unsigned char*);
extern "C" void func_ov017_021a3338(void* arg0);
extern "C" void QueueArrivalEffectTask_ov017_021a65c4(void* gameResources, unsigned char arrivalKind, int isBattleManagerKept);
extern "C" void SendDayTimer_ov017_021cdaa0(void);
extern "C" void EnablePlayerControl_020397c0(void* object);
extern "C" void SendPartyMemberPosition_ov017_021d2ad0(short, int, int, int, unsigned char);
extern "C" void* GetMessageWindow_020421a0(void);
extern "C" void func_ov017_021a7a74(void* arg0, struct Struct_ov017_0219e384_7* arg1);
extern "C" int SetFieldMonsterState_02076ccc(void* monster, int state);
extern "C" void UpdateShipPlacement_020a72ac(void* zone, unsigned char arg1);
extern "C" void* GetNoticeQueue_020936f8(void);
extern "C" void QueueNotice_02094030(void* noticeQueue, int noticeId, int arg2, int memberIndex);

extern int gMusicManager_02109bf4;
extern int gSoundEffectManager_02108760;
extern const char data_ov017_021d75fc[];
extern const char data_ov017_021d7619[];
extern const char data_ov017_021d761e[];

// USA: UpdateZoneLoadTask_ov017_0219e384
extern "C" ARM void UpdateZoneLoadTask_ov017_0219e384(struct Struct_ov017_0219e384_2* task, void* queue) {
	GameState* gameState = GameState::GetInstance();
	char* gameResources = (char*)GetGameResources();
	void* protagonist = gameState->GetProtagonist();
	struct Struct_ov017_0219e384_3* currentLeader = (struct Struct_ov017_0219e384_3*)gameState->GetUnknownGameObject();
	struct Struct_ov017_0219e384* zoneEntry = GetZoneEntry_0200fd0c(gameState);
	struct BackgroundLoader* loader = BackgroundLoader::GetInstance();
	Zone3D* zone = (Zone3D*)GetZone3D_02012fe4();
	char* activeGrotto = (char*)zone + Enum_ov017_0219e384_9196;
	int questersRest = (int)zone + Enum_ov017_0219e384_2112;
	void* zoneList = func_02011584(gameState);
	struct Struct_ov017_0219dc90_2* zones = GetActiveZones_02027ca4();
	void* flagManager = func_0205ec34();
	struct Struct_ov017_0219e384_6* party = (struct Struct_ov017_0219e384_6*)GetParty_02010828(gameState);
	struct LocalWireless_0202b2f0* wireless = func_0202ae18();
	char* lootableContainerManager = (char*)LootableContainerManager::GetMainInstance();
	void* globalFlags = func_020d6c00();
	int* lightingManager = (int*)LightingManager::GetInstance();
	struct Struct_ov017_0219e384_10 var17;
	struct Struct_ov017_0219e384_9 var18;

	if (task->state_8_ == 0) {
		LadderAction_02037d10* leaderAction = GetLadderAction_020399a8(currentLeader);
		if (IsOnLadder_02039d7c((char*)currentLeader) != 0 && leaderAction->phase_1_ != 2 && zoneEntry->unknown_6c_ != 9999) {
			if (zoneEntry->unknown_67_ != 0) {
				*(Vector3i*)zoneEntry->position_10_ = *(Vector3i const*)currentLeader->position_44_;
			}
			return;
		}
		{
			int brightness;
			int isFading;
			int duration;
			void* flagManager;
			int currentZoneId;
			int currHP;
			unsigned short* var26;
			void* zoneMap;
			unsigned char* currentMap;

			ApplyQuestersRestLevelToZoneEntry_02097cac((void*)questersRest);
			func_0208f944((Struct_0208f944*)activeGrotto);
			currentZoneId = zone->currentZoneID_;
			func_020a696c(gameResources, zoneEntry->zoneId_0_, currentZoneId);
			zoneMap = func_02099950((Struct_02095924_2*)zoneList, zoneEntry->zoneId_0_);
			currentMap = (unsigned char*)zone->pUnknownStruct_8_;
			task->isMusicRestarted_a_ = 1;
			if (zoneMap != 0 && currentMap != 0) {
				if (GetZoneMusicIndex_0209cd50(zoneEntry->zoneId_0_) == GetMusicIndex_0209cae8((Struct_0209cae8*)&gMusicManager_02109bf4)) {
					task->isMusicRestarted_a_ = 0;
				}
			}
			if (zoneEntry->eventId_20_ > 0) {
				task->isMusicRestarted_a_ = 0;
			}
			if (task->isMusicRestarted_a_ != 0) {
				StopMusic_0209c678((MusicManager_02109bf4_4*)&gMusicManager_02109bf4, 0);
			}
			if (func_0203adfc(&gSoundEffectManager_02108760, 0) != 0) {
				StopStream_0203ad88(&gMusicManager_02109bf4, 0, 0);
				task->isMusicRestarted_a_ = 1;
			}
			currHP = *(unsigned short*)((char*)currentLeader->pStatus_130_ + 4);
			duration = 15;
			if (currHP <= 0) {
				duration = 60;
			}
			brightness = -16;
			isFading = 1;
			if (IsBrightnessZero((GameResources*)gameResources, false) == 0 &&
			    IsBrightnessZero((GameResources*)gameResources, true) == 0 &&
			    GetBrightnessTransitionStates((GameResources*)gameResources) != 0x101) {
				isFading = 0;
				if (GetBrightness((GameResources*)gameResources, isFading) > 0) {
					brightness = 16;
				}
				duration = 0;
			}
			if ((zoneEntry->loadFlags_6e_ & 0x10) == 0) {
				if ((zoneEntry->loadFlags_6e_ & 1) != 0) {
					SetMainBrightness((GameResources*)gameResources, brightness, duration);
				} else {
					SetBrightness((GameResources*)gameResources, brightness, duration);
				}
			}
			if (zoneEntry->hasEntrySound_c_ == 1) {
				PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 15, 0);
			}
			DisablePlayerControl_020397cc((Struct_02018300_3*)currentLeader, 1);
			currentLeader->flags_c2_ &= ~0x40;
			var26 = (unsigned short*)(gameResources + Enum_ov017_0219e384_174);
			var26 = (unsigned short*)((char*)var26 + Enum_ov017_0219e384_17408);
			*(unsigned short*)(gameResources + Enum_ov017_0219e384_17582) = 0;
			var26[1] = 0;
			func_ov017_021c4664(zoneEntry->zoneId_0_, *(struct Struct_ov009_0218aa28*)zoneEntry->position_10_, zoneEntry->rotationY_1c_);
			if (IsLocalWirelessGuest_0202c540(wireless) != 0 && zoneEntry->unknown_67_ != 0 && *(unsigned short*)(gameResources + Enum_ov017_0219e384_17580) != 0) {
				*(unsigned short*)(gameResources + Enum_ov017_0219e384_17580) = 0;
			}
			if (zoneEntry->unknown_e_ != 0) {
				func_ov017_021d035c(0, GetOwnPartyLeaderObjectIndex_020100b0(gameState), 1);
			}
			currentZoneId = zone->currentZoneID_;
			if (zoneEntry->zoneId_0_ != currentZoneId) {
				struct Struct_ov017_0219e384_6* party = (struct Struct_ov017_0219e384_6*)GetParty_02010828(gameState);
				int i;
				for (i = 0; i < party->memberCount_f7c_; i++) {
					func_ov017_021d257c(party->memberObjectIndices_f78_[i], 0);
				}
			}
			if (*(unsigned char*)(gameResources + Enum_ov017_0219e384_17129) != 0) {
				zoneEntry->isSetupSkipped_a_ = 0;
			}
			flagManager = func_0205ec34();
			var17.leaveTriggerResult_ac_.zoneId_c_ = zone->currentZoneID_;
			if (zoneEntry->isSetupSkipped_a_ == 0 && RunTrigger_020649b0(flagManager, 0x1e, &var17.leaveTriggerResult_ac_) != 0) {
				RunDeferredTriggerActions_0206f81c(&var17.leaveTriggerResult_ac_);
			}
			if (isFading == 0) {
				task->state_8_ = 2;
				return;
			}
			task->state_8_ = 1;
		}
		return;
	}
	if (task->state_8_ == 1) {
		if (IsBrightnessTransitionActive((GameResources*)gameResources) == 0) {
			task->state_8_ = 2;
		}
		return;
	}
	if (task->state_8_ == 2) {
		void* loadingIndicator;
		void** queue;
		if (currentLeader != 0 && IsPerformingGesture_020535c8((signed char*)currentLeader) != 0) {
			StopGesture_020531f0(currentLeader);
		}
		if (loader->GetNumQueuedTasks() > 0) {
			return;
		}
		if (IsQueueEmpty_02046b08(*(void***)(gameResources + Enum_ov017_0219e384_14080)) == 0) {
			return;
		}
		loadingIndicator = func_020daf90();
		queue = *(void***)(gameResources + Enum_ov017_0219e384_14084);
		if (IsQueueEmpty_02046b08(queue) == 0) {
			if (IsTypeInQueue_02046b60((Queue_02038598_5*)queue, 0x4c) == 0) {
				return;
			}
			if (func_020db2d4(loadingIndicator) != 0) {
				return;
			}
			SetLoadingIndicator_020daf9c(1, 0, 1, 0);
			SetBrightness((GameResources*)gameResources, -16, 0);
			return;
		}
		if (IsLocalWirelessOn_0202b7d8((int*)wireless) != 0 &&
		    GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4*)wireless) != 0 &&
		    TestFlags00((GameResources*)gameResources, 2) == 0) {
#if !defined(jpn)
			task->replyWaitTime_28_ = task->replyWaitTime_28_ + gameState->GetEffectiveDeltaTime();
			if (task->replyWaitTime_28_ > 15000) {
				task->isWaitOver_b_ = 1;
				SetLocalWirelessPlayerDisconnected_0202c5bc(wireless, 0);
			}
#endif
			if (task->isWaitOver_b_ == 0) {
				return;
			}
#if !defined(jpn)
			task->replyWaitTime_28_ = 0;
#endif
		}
		if (zoneEntry->loadFlags_6e_ != 1) {
			SetFlags04((GameResources*)gameResources, 1);
			SetGlobalFlags_020466e4((unsigned int*)globalFlags, 1);
		}
		SetFlags00((GameResources*)gameResources, 0x10);
		SwitchFieldZone_ov017_0219d250(gameResources, task->unknown_9_);
		task->unknown_9_ = 0;
		task->state_8_ = 3;
		return;
	}
	if (task->state_8_ == 3) {
		struct Struct_ov017_0219dc90_2* zones;
		int isZoneActivated;
		struct Struct_ov017_0219dc90_2* activeZone;
		signed char* grotto;
		unsigned char mapType;
		unsigned short bossMonsterId;
		char* activeGrotto;
		int var40;

		if (func_020bc0f8(0x64, 15) > 0) {
			return;
		}
		if (zone->unknown_424_ != 0) {
			return;
		}
		if (loader->GetNumQueuedTasks() > 0) {
			return;
		}
		PlacePartyOnZoneEntry_ov017_0219c598(0, 0, 0);
		zones = GetActiveZones_02027ca4();
		isZoneActivated = ActivateZone_02028a54(zones, zone->currentZoneID_);
		activeZone = FindActiveZone_02028bd0((ActiveZone_020fdd44*)zones, zone->currentZoneID_);
		*(struct Struct_ov017_0219dc90_2**)(gameResources + Enum_ov017_0219e384_14072) = activeZone;
		grotto = (signed char*)gameState->GetGrottoStruct();
		if (func_0201b588(zone->currentZoneID_) != 0) {
			activeZone->unknown_d_ = grotto[8];
		}
		mapType = 0;
		bossMonsterId = 0;
		activeGrotto = &((char*)zone)[Enum_ov017_0219e384_9196];
		if (isZoneActivated != 0 && activeZone != 0) {
			void* queue = *(void**)(gameResources + Enum_ov017_0219e384_14084);
			int taskOffset = activeZone->slotIndex_2_0_;
			taskOffset *= sizeof(struct Struct_ov017_0219dc90_5);
			struct Struct_ov017_0219dc90_5* activeZoneTask = (struct Struct_ov017_0219dc90_5*)(gameResources + Enum_ov017_0219e384_15004 + taskOffset);
			if (activeZoneTask->isQueued_2_ == 0) {
				ResetZoneMonsterLoadTask_ov017_021b46d8((Struct_ov017_0219dc90_3*)activeZoneTask);
				activeZoneTask->pActiveZone_8_ = activeZone;
				if (func_0201b5d8(zone->currentZoneID_) != 0 && ((unsigned char*)grotto)[3] == 0) {
					unsigned char* detailedData = (unsigned char*)((ActiveGrottoClass*)activeGrotto)->GetDetailedData();
					if (detailedData != 0) {
						unsigned char detailedMapType = detailedData[1];
						if (detailedMapType == 1) {
							activeZoneTask->mapType_11_ = detailedMapType;
							activeZoneTask->bossMonsterId_12_ = *(unsigned short*)(detailedData + 0x54);
						} else if (detailedMapType == 2) {
							activeZoneTask->mapType_11_ = detailedMapType;
							activeZoneTask->bossMonsterId_12_ = ((DetailedTreasureMapData::LegacyBossMapData*)(detailedData + 0x4c))->MaybeGetCurrentAlternateID();
						}
						mapType = activeZoneTask->mapType_11_;
						bossMonsterId = activeZoneTask->bossMonsterId_12_;
					}
				}
				AppendToQueue_020469b4((Queue_0201bdac_2*)queue, (QueueNode_0201bdac*)activeZoneTask);
			}
			task->state_8_ = 4;
		} else {
			if (func_0201b5d8(zone->currentZoneID_) != 0 && ((unsigned char*)grotto)[3] == 0) {
				unsigned char* detailedData = (unsigned char*)((ActiveGrottoClass*)activeGrotto)->GetDetailedData();
				if (detailedData != 0) {
					unsigned char detailedMapType = detailedData[1];
					if (detailedMapType == 1) {
						mapType = detailedMapType;
						bossMonsterId = *(unsigned short*)(detailedData + 0x54);
					} else if (detailedMapType == 2) {
						mapType = detailedMapType;
						bossMonsterId = ((DetailedTreasureMapData::LegacyBossMapData*)(detailedData + 0x4c))->MaybeGetCurrentAlternateID();
					}
				}
			}
			task->state_8_ = 5;
		}
		var40 = 0;
		if (IsNotLocalWirelessGuest_0202c508(wireless) != 0 && *(unsigned char*)((char*)zone + Enum_ov017_0219e384_10271) != 0) {
			var40 = 1;
		}
		*(unsigned char*)((char*)zone + Enum_ov017_0219e384_10271) = 0;
		if (zoneEntry->eventId_20_ > 0 || zoneEntry->arrivalEventId_24_ > 0) {
			func_ov017_021d035c(1, currentLeader->objectIndex_4_, 1);
		}
		func_ov017_021c4854(zone, mapType, bossMonsterId, currentLeader->position_44_, (short)currentLeader->rotationY_54_, var40);
		{
			void* eventTask = *(void**)(gameResources + Enum_ov017_0219e384_14132);
			if (IsLocalWirelessOn_0202b7d8((int*)wireless) != 0) {
				int i;
				for (i = 0; i < 4; i++) {
					void* member = gameState->GetPartyMemberByIndex(i);
					if (member != 0 && TestPartyMemberFlags_02039790(member, 0x20) != 0) {
						func_ov017_021bd4d0(eventTask, i, 0, 1);
					}
				}
			}
		}
		if (IsNotLocalWirelessGuest_0202c508(wireless) != 0 && party->npcCompanionKind_f7d_ != 0) {
			SendNPCCompanion_ov017_021ce400(party->npcCompanionKind_f7d_, zone->currentZoneID_);
		}
		return;
	}
	if (task->state_8_ == 4) {
		if (IsQueueEmpty_02046b08(*(void***)(gameResources + Enum_ov017_0219e384_14084)) != 0) {
			task->state_8_ = 5;
		}
		return;
	}
	if (task->state_8_ == 5) {
		LoadFieldItemSpots_0208e520(GetFieldItemSpots_0208e0a8(), zone->pUnknownStruct_8_->mapShortName_);
		((SafeAllocator*)(gameResources + 0x18c))->Reset();
		((LootableContainerManager*)lootableContainerManager)->Reset();
		data_ov017_021d75b8.treasureLoadTaskId_4_ = loader->QueueLoadFile(data_ov017_021d75fc, 0);
		task->state_8_ = 6;
		return;
	}
	if (task->state_8_ == 6) {
		if (loader->GetTaskStatus(data_ov017_021d75b8.treasureLoadTaskId_4_) == 0) {
			return;
		}
		if (loader->GetDetailedTaskStatus(data_ov017_021d75b8.treasureLoadTaskId_4_) == 2) {
			loader->GetLoadedFileByID(data_ov017_021d75b8.treasureLoadTaskId_4_, &var18.pTreasureArchive_8_, &var18.archiveLength_4_);
			if (var18.pTreasureArchive_8_ != 0) {
				unsigned char* currentMap = (unsigned char*)zone->pUnknownStruct_8_;
				if (*(unsigned char*)((char*)zone + Enum_ov017_0219e384_9144) != 0) {
					PlaceGrottoChests_0201afd0(zone, var18.pTreasureArchive_8_, var18.archiveLength_4_, 0);
				} else {
					unsigned short zoneId = *(unsigned short*)currentMap;
					if (zoneId >= 0xc546 && zoneId <= 0xc546 + 0x15) {
						sprintf(var17.zoneName_9c_, data_ov017_021d7619, (char*)currentMap + 5, zoneId + (0x61 - 0xc546));
					} else {
						strcpy(var17.zoneName_9c_, (char*)currentMap + 5);
					}
					((LootableContainerManager*)lootableContainerManager)->LoadZoneContainers(var18.pTreasureArchive_8_, var18.archiveLength_4_, var17.zoneName_9c_, (SafeAllocator*)0);
					SetUpZoneLootContainers_0201647c(zone);
				}
			}
		}
		loader->RemoveTask(data_ov017_021d75b8.treasureLoadTaskId_4_);
		{
			unsigned short currentZoneId = zone->currentZoneID_;
			data_ov017_021d75b8.treasureLoadTaskId_4_ = -1;
			if (IsQuestersRestZone_020981e4((int)questersRest, currentZoneId) != 0 &&
			    IsQuestersRestLobbyZone_02098210((int)questersRest, currentZoneId) == 0 &&
			    IsLocalWirelessGuest_0202c540(wireless) != 0) {
				unsigned char* var54 = (unsigned char*)questersRest;
				if (var54[0x1b62] == 0) {
					SetLoadingIndicator_020daf9c(1, 0, 1, 0);
					SetBrightness((GameResources*)gameResources, -16, 0);
					task->state_8_ = 7;
					return;
				}
			}
		}
		task->state_8_ = 8;
		return;
	}
	if (task->state_8_ == 7) {
		unsigned char* var55 = (unsigned char*)questersRest;
		if (var55[0x1b62] != 0) {
			task->state_8_ = 8;
		}
		return;
	}
	if (task->state_8_ == 8) {
		void* queue;
		void* itemSpotMarkers;
		int currentZoneId;
		int previousZoneId;
		unsigned char* currentMap;
		char* var61;
		struct Struct_ov017_0219dc90_2* activeZone;
		signed char* camera;
		int hasEventId;
		struct Struct_ov017_0219e384_11* eventTask;

		if (loader->GetNumQueuedTasks() > 0) {
			return;
		}
		if (IsLocalWirelessGuest_0202c540(wireless) != 0 && zoneEntry->unknown_67_ != 0 && task->unknown_20_ == 0 && zoneEntry->arrivalEventId_24_ <= 0) {
			if (task->arrivalEventId_24_ != 0xffff) {
				if (task->arrivalEventId_24_ != 0) {
					zoneEntry->arrivalEventId_24_ = task->arrivalEventId_24_;
					zoneEntry->unknown_d_ = 1;
				} else if (*(unsigned short*)(gameResources + Enum_ov017_0219e384_17580) != 0) {
					zoneEntry->arrivalEventId_24_ = *(unsigned short*)(gameResources + Enum_ov017_0219e384_17580);
					*(unsigned short*)(gameResources + Enum_ov017_0219e384_17580) = 0;
				} else {
					task->unknown_22_ = task->unknown_22_ + gameState->GetEffectiveDeltaTime();
					if (task->unknown_22_ < 1000) {
						return;
					}
				}
			}
		}
		queue = *(void**)(gameResources + Enum_ov017_0219e384_14076);
		itemSpotMarkers = GetFieldItemSpotMarkers_0208e9e8();
		currentZoneId = zone->currentZoneID_;
		previousZoneId = zone->previousZoneID_;
		currentMap = (unsigned char*)zone->pUnknownStruct_8_;
		var61 = (char*)zone + 0xc;
		activeZone = FindActiveZone_02028bd0((ActiveZone_020fdd44*)zones, currentZoneId);
		camera = GetFollowCamera_020100f8((char*)gameState);
		var17.oldLeaderPosition_90_ = *(Struct_02014900*)currentLeader->position_44_;
		hasEventId = (zoneEntry->eventId_20_ > 0) ? 1 : 0;
		if (hasEventId != 0) {
			task->isMusicRestarted_a_ = 0;
		}
		eventTask = *(struct Struct_ov017_0219e384_11**)(gameResources + Enum_ov017_0219e384_14132);
		if (eventTask->isQueued_2_ != 0 && eventTask->unknown_9b_ != 0) {
			task->isMusicRestarted_a_ = 0;
			eventTask->unknown_9b_ = 0;
		} else if (zoneEntry->inline_ov017_0219e384() >= 0) {
			int isLeaderDead = ((*currentLeader->pStatus_130_ & 1) != 0);
			if (isLeaderDead != 0) {
				if (zoneEntry->arrivalEventId_24_ < 21000 || zoneEntry->arrivalEventId_24_ >= 40000) {
					task->isMusicRestarted_a_ = 1;
				}
			}
		}
		if (task->isMusicRestarted_a_ != 0) {
			PlayMusic_0209c3b4((Struct_0209c3b4_2*)&gMusicManager_02109bf4, GetZoneMusicIndex_0209cd50(currentZoneId));
			if (IsLocalWirelessOn_0202b7d8((int*)wireless) != 0 && IsPartyDead_02086b98((Struct_0201bdac_4*)party) != 0) {
				StopMusic_0209c678((MusicManager_02109bf4_4*)&gMusicManager_02109bf4, 0);
			}
		}
		SetMusicVolumeHalved_0209caa0((Struct_0209caa0*)&gMusicManager_02109bf4, ((unsigned int)currentMap[0xd] << 24) >> 31);
		RestoreStoryProgressForZone_02064b98((unsigned char*)flagManager, *(unsigned short*)currentMap);
		ClearGlobalFlags_020466f4((GlobalFlags_02038598_4*)globalFlags, 0x200000);
		if (zoneEntry->isSetupSkipped_a_ == 0) {
			func_0208f3a8((Struct_0208f3a8*)itemSpotMarkers);
			LoadZoneTriggers_0206461c(flagManager, (unsigned char*)zone->pUnknownStruct_8_);
			func_02095b30(GetQuestManager_02094d6c(), 0);
		}
		if (IsNotLocalWirelessGuest_0202c508(wireless) != 0) {
			struct Struct_ov017_0219dc90_2* activeZone = FindActiveZone_02028bd0((ActiveZone_020fdd44*)zones, zone->currentZoneID_);
			if (activeZone != 0) {
				func_02013cb0(zone, activeZone->unknown_2_4_);
				OpenDoorsByMask_02018c74(zone, activeZone->openDoorMask_4_);
			}
		} else if (hasEventId == 0 && *(unsigned char*)((char*)gameState + Enum_ov017_0219e384_23724) == 0) {
			func_02013cb0(zone, task->brokenPotOrBarrelMask_e_);
			OpenDoorsByMask_02018c74(zone, task->openDoorMask_10_);
		}
		SetUpQuestersRestZone_02097ec8((char*)zone + Enum_ov017_0219e384_2112);
		if ((zoneEntry->loadFlags_6e_ & 2) == 0) {
			ReloadFieldObjects_ov017_021a2fa0(gameResources);
		}
		func_ov017_0219e180(gameResources, currentZoneId);
		if (zoneEntry->isSetupSkipped_a_ == 0) {
			struct Struct_ov017_0219e384_12* allocator = (struct Struct_ov017_0219e384_12*)(gameResources + 0x18c) + 1;
			((SafeAllocator*)allocator)->Reset();
			BuildFieldItemSpotMarkers_0208f168(itemSpotMarkers, allocator);
		}
		_ZN8Object3D10SetField06Et(protagonist, currentZoneId);
		QueueGrottoEntryTask_0208fc30(activeGrotto);
		if (activeZone != 0) {
			ResetFieldMonsterSpawnTimer_020733c8((Struct_020733c8*)activeZone);
			if (activeZone->unknown_34_ != 0) {
				currentLeader->nodeIndex_b8_ = FindNearestNodeGraphNodeIndex_02028460(activeZone->nodeGraph_18_, currentLeader->position_44_);
				currentLeader->flags_c2_ |= 0x40;
			}
		}
		ClearFlags04((GameResources*)gameResources, 1);
		ClearFlags00((GameResources*)gameResources, 0x10);
		func_ov017_021901ac(gameResources);
		PlaceShipOnZoneEntry_020a6aac(gameResources, currentZoneId, previousZoneId);
		PlaceStarflightOnZoneEntry_020acecc(gameResources, currentZoneId, previousZoneId);
		if ((zoneEntry->loadFlags_6e_ & 2) == 0 && IsLocalWirelessGuest_0202c540(wireless) != 0 && currentLeader != 0) {
			if (func_ov017_021a01f4(gameResources, currentZoneId, gameState->GetTimeOfDay(), currentLeader, (int*)&var17.newLeaderPosition_84_) != 0 && currentLeader != 0) {
				*(Vector3i*)currentLeader->position_44_ = *(Vector3i const*)((int*)&var17.newLeaderPosition_84_);
			}
		}
		if (hasEventId != 0) {
			StartZoneEntryEvent_ov017_0219fc88(task, zoneEntry->eventId_20_);
		} else if (zoneEntry->scriptedBattleId_28_ >= 0 && zoneEntry->battleZoneId_2c_ == zone->currentZoneID_ && zoneEntry->lastScriptedBattleId_1e_ != zoneEntry->scriptedBattleId_28_) {
			if (func_0201b5d8(zone->currentZoneID_) == 0) {
			void* battleManager = *(void**)(gameResources + Enum_ov017_0219e384_14104);
			ResetBattleManager_ov017_021b6f18(battleManager);
			func_ov017_02196c08((unsigned char*)&var17.battleRequest_6c_);
			var17.battleRequest_6c_.unknown_0_ = 1;
			var17.battleRequest_6c_.protagonistObjectIndex_1_ = GetProtagonistObjectIndex_020100a8(gameState);
			var17.battleRequest_6c_.battleId_4_ = zoneEntry->scriptedBattleId_28_ + 5 + 0x8000;
			var17.battleRequest_6c_.monsterIndex_2_ = 0xffff;
			var17.battleRequest_6c_.scriptedBattleId_8_ = zoneEntry->scriptedBattleId_28_;
			var17.battleRequest_6c_.timeOfDayIndex_12_ = lightingManager[0x26];
			SetTreasureMapBossFlags_ov017_021b6e70(&var17.battleRequest_6c_, var17.battleRequest_6c_.monsterIndex_2_);
			ApplyBattleRequest_ov017_021b7104(battleManager, &var17.battleRequest_6c_);
			AppendToQueue_020469b4((Queue_0201bdac_2*)queue, (QueueNode_0201bdac*)battleManager);
			zoneEntry->scriptedBattleId_28_ = -1;
			zoneEntry->loadFlags_6e_ |= 1;
			ClearFlags00((GameResources*)gameResources, 0x800);
			}
		} else if (zoneEntry->arrivalEventId_24_ >= 0) {
			StartZoneEntryEvent_ov017_0219fc88(task, zoneEntry->arrivalEventId_24_);
		} else {
			void* flagManager = func_0205ec34();
			int isEventTaskQueued;
			var17.enterTriggerResult_38_.zoneId_c_ = currentZoneId;
			if (zoneEntry->isSetupSkipped_a_ == 0 && RunZoneEnterTrigger_020649f4(flagManager, &var17.enterTriggerResult_38_) != 0) {
				RunDeferredTriggerActions_0206f81c(&var17.enterTriggerResult_38_);
			}
			isEventTaskQueued = IsTypeInQueue_02046b60((Queue_02038598_5*)queue, 4);
			if (IsLocalWirelessOn_0202b7d8((int*)wireless) == 0 || IsNotLocalWirelessGuest_0202c508(wireless) != 0) {
				BackgroundLoader::AddLockGlobal();
				if (LoadFileIntoMemory(data_ov017_021d761e, g_fileScratchSpace, &var18.inEventDataLength_0_) != 0 &&
				    FindZoneEntryEvent_0208dc00((Struct_02013fb4*)g_fileScratchSpace, var18.inEventDataLength_0_, (int)&var17.zoneEntryEventId_c_) != 0 &&
				    func_0206dfb0((int)flagManager, (unsigned char*)flagManager + 0x8c, var17.zoneEntryEventId_c_ + 0xea + 0xb00) == 0) {
					if (isEventTaskQueued == 0) {
						struct Struct_ov017_0219e384_11* eventTask = *(struct Struct_ov017_0219e384_11**)(gameResources + Enum_ov017_0219e384_14132);
						func_ov017_021bba08(eventTask, (unsigned char*)zone->pUnknownStruct_8_);
						eventTask->eventId_8_ = zoneEntry->eventId_20_;
						AppendToQueue_020469b4((Queue_0201bdac_2*)queue, (QueueNode_0201bdac*)eventTask);
						zoneEntry->eventId_20_ = -1;
					} else {
						SetFlag_0206df6c(flagManager, (unsigned char*)flagManager + 0x8c, var17.zoneEntryEventId_c_ + 0xea + 0xb00, 1);
					}
				}
				BackgroundLoader::RemoveLockGlobal();
			}
		}
		zoneEntry->lastScriptedBattleId_1e_ = -1;
		eventTask = *(struct Struct_ov017_0219e384_11**)(gameResources + Enum_ov017_0219e384_14132);
		if (eventTask->isQueued_2_ == 0 || eventTask->unknown_9c_ != 0 || eventTask->eventId_8_ == 0) {
			func_ov017_021d23bc(0xffff);
		}
		if (zoneEntry->isSetupSkipped_a_ == 0) {
			if (var61 != 0) {
				SetFollowCameraHomeAngle_020a2788(camera, *(short*)(var61 + Enum_ov017_0219e384_52));
			}
			switch (((unsigned int)currentMap[0xc] << 25) >> 30) {
			case 0:
				func_020a27cc((Struct_020a27cc*)camera);
				break;
			case 1:
				SetDefaultFollowCameraView_020a2800((Struct_020a2800*)camera);
				break;
			case 2:
				func_020a2830(camera);
				break;
			case 3:
				func_020a2868((Struct_020a2868*)camera);
				break;
			default:
				SetDefaultFollowCameraView_020a2800((Struct_020a2800*)camera);
				break;
			}
			if (GetKeyControlledCameraMode_020a3570((Struct_0204a170*)camera) != 0) {
				var17.leaderPosition_0_ = *(Struct_02014900*)currentLeader->position_44_;
				var18.orbitTarget_54_ = *(Struct_02014900*)(camera + 0x10);
				Vector3fix_Subtract(&var17.leaderPosition_0_.unknown1_0_, &var17.oldLeaderPosition_90_.unknown1_0_, &var18.leaderOffset_60_.unknown1_0_);
				Vector3fix_Add(&var18.orbitTarget_54_.unknown1_0_, &var18.leaderOffset_60_.unknown1_0_, &var18.orbitTarget_54_.unknown1_0_);
				SetCameraOrbitTarget_0202ec5c((char*)camera, (int*)&var18.orbitTarget_54_);
			}
			ApplyZoneCameraFeature_ov017_021982ac(gameResources);
			ResetFollowCameraAngle_020a2718((char*)camera);
		}
		if ((zoneEntry->loadFlags_6e_ & 0x40) != 0) {
			ResetFollowCameraAngle_020a2718((char*)camera);
		}
		if ((zoneEntry->loadFlags_6e_ & 1) == 0) {
			ClearGlobalFlags_020466f4((GlobalFlags_02038598_4*)globalFlags, 1);
			RestartMapDisplay_020dc2d0(0);
		}
		SetFollowCameraZoomAllowed_020a2cbc((FollowCamera_020a2cbc*)camera, ((struct Struct_ov017_0219e384_5*)(currentMap + 4))->isZoomDisabled_0_0_ == 0 ? 1 : 0);
		ApplyEventFlagsToMap_020ae53c(1);
		func_020a8740();
		InvalidatePartyMapIcons_02026b7c((unsigned char*)(*(void**)(gameResources + Enum_ov017_0219e384_14032)));
		func_ov017_021a3338(gameResources);
		if ((zoneEntry->loadFlags_6e_ & 8) != 0) {
			task->state_8_ = 9;
			return;
		}
		{
			FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
			CancelFontLoad_02094ab0(fontLoader);
			RequestFontLoad_02094b34(fontLoader, 0x6f, 5000, 1, 1);
		}
		task->state_8_ = 10;
		return;
	}
	if (task->state_8_ == 10) {
		if (UpdateFontLoad_02094b4c(GetFontLoader_02094a00()) != 0) {
			task->state_8_ = 9;
		}
		return;
	}
	if (task->state_8_ == 9) {
		int isMainScreenFadedIn;
		int isPlayerControlEnabled;
		int i;

		if (zoneEntry->unknown_69_ != 0 && IsTypeInQueue_02046b60((Queue_02038598_5*)queue, 0x3d) == 0) {
			QueueArrivalEffectTask_ov017_021a65c4(gameResources, 1, 0);
		}
		isMainScreenFadedIn = 1;
		isPlayerControlEnabled = 1;
		if (IsTypeInQueue_02046b60((Queue_02038598_5*)queue, 4) != 0 ||
		    IsTypeInQueue_02046b60((Queue_02038598_5*)queue, 0xa) != 0 ||
		    IsTypeInQueue_02046b60((Queue_02038598_5*)queue, 0x3d) != 0) {
			isMainScreenFadedIn = 0;
			isPlayerControlEnabled = 0;
		}
		if (IsTypeInQueue_02046b60((Queue_02038598_5*)queue, 0x2a) != 0 ||
		    IsTypeInQueue_02046b60((Queue_02038598_5*)queue, 0xf) != 0) {
			isPlayerControlEnabled = 0;
		}
		if (IsTypeInQueue_02046b60((Queue_02038598_5*)queue, 0x2d) != 0) {
			isMainScreenFadedIn = 0;
		}
		if (IsNotLocalWirelessGuest_0202c508(wireless) != 0) {
			SendDayTimer_ov017_021cdaa0();
		}
		if (isMainScreenFadedIn != 0) {
			SetMainBrightness((GameResources*)gameResources, 0, 15);
		}
		if (isPlayerControlEnabled != 0) {
			EnablePlayerControl_020397c0(currentLeader);
		}
		for (i = 0; i < party->memberCount_f7c_; i++) {
			struct Struct_ov017_0219e384_3* member = (struct Struct_ov017_0219e384_3*)gameState->GetPartyMemberByIndex(party->memberObjectIndices_f78_[i]);
			if (member != 0 && IsOnLadder_02039d7c((char*)member) != 0) {
				continue;
			}
			if (member != 0) {
				((Object3D*)member)->EnableFlag(0x4000000);
			}
			if (i > 0 && zoneEntry != 0 && zoneEntry->isSetupSkipped_a_ == 0) {
				var18.followerPosition_48_ = *(Struct_02014900*)currentLeader->position_44_;
				*(Vector3i*)member->position_44_ = *(Vector3i const*)((int*)&var18.followerPosition_48_);
				if (zoneEntry->zoneId_0_ == 10000) {
					var18.followerPosition_48_.unknown_0_[0] = 0xff000;
					var18.followerPosition_48_.unknown_0_[1] = 0;
					var18.followerPosition_48_.unknown_0_[2] = 0xff000;
				}
				SendPartyMemberPosition_ov017_021d2ad0(member->inline_ov017_0219e384_2(), var18.followerPosition_48_.unknown_0_[0], var18.followerPosition_48_.unknown_0_[1], var18.followerPosition_48_.unknown_0_[2], 0);
			}
		}
		if (IsNotLocalWirelessGuest_0202c508(wireless) != 0 && zoneEntry != 0 && zoneEntry->isSetupSkipped_a_ == 0) {
			void* var78;
			*(Vector3i*)((int*)((char*)gameState + Enum_ov017_0219e384_32608)) = *(Vector3i const*)currentLeader->position_44_;
			var78 = gameState->GetPartyMemberByIndex(0xce);
			if (var78 != 0) {
				int* position = (int*)((char*)gameState + Enum_ov017_0219e384_32608);
				int z = position[2];
				int y = position[1];
				int x = *(int*)((char*)gameState + Enum_ov017_0219e384_32608);
				((struct Struct_ov017_0219e384_3*)var78)->position_44_[0] = x;
				((struct Struct_ov017_0219e384_3*)var78)->position_44_[1] = y;
				((struct Struct_ov017_0219e384_3*)var78)->position_44_[2] = z;
			}
		}
		if (IsNotLocalWirelessGuest_0202c508(wireless) != 0) {
			int* position = (int*)((char*)gameState + Enum_ov017_0219e384_32608);
			SendPartyMemberPosition_ov017_021d2ad0(0xce, *(int*)((char*)gameState + Enum_ov017_0219e384_32608), position[1], position[2], 0);
		}
		if (zoneEntry != 0 && (zoneEntry->loadFlags_6e_ & 0x20) != 0) {
			PlacePartyOnZoneEntry_ov017_0219c598(0, 0, 1);
		}
		*(int*)((char*)GetMessageWindow_020421a0() + Enum_ov017_0219e384_728) = 0;
		if (zoneEntry->unknown_64_ != 0) {
			GameState* var84 = GameState::GetInstance();
			int* lightingManager = (int*)LightingManager::GetInstance();
			char* gameResources = (char*)GetGameResources();
			struct Struct_ov017_0219e384_3* member;
			ResetBattleManager_ov017_021b6f18(*(void**)(gameResources + Enum_ov017_0219e384_14104));
			member = (struct Struct_ov017_0219e384_3*)var84->GetPartyMemberByIndex(0);
			func_ov017_02196c08((unsigned char*)&var18.battleRequest_24_);
			var18.battleRequest_24_.unknown_0_ = 1;
			var18.battleRequest_24_.protagonistObjectIndex_1_ = 0;
			var18.battleRequest_24_.battleId_4_ = member->battleId_1b2_;
			var18.battleRequest_24_.monsterIndex_2_ = -1;
			var18.battleRequest_24_.unknown_e_ = 1;
			var18.battleRequest_24_.unknown_14_ = 1;
			var18.battleRequest_24_.timeOfDayIndex_12_ = lightingManager[0x26];
			SetTreasureMapBossFlags_ov017_021b6e70(&var18.battleRequest_24_, -1);
			func_ov017_021a7a74(gameResources, &var18.battleRequest_24_);
		} else if (zoneEntry->unknown_63_ != 0) {
			int i;
			int monsterIndex;
			unsigned short battleId;
			struct Struct_ov017_0219dc90_2* activeZone;
			unsigned short id;
			int zoneId;
			int* lightingManager;
			GameState* gameState;
			char* gameResources;
			struct Struct_ov017_0219e384_3* partyMemberBase;
			gameState = GameState::GetInstance();
			lightingManager = (int*)LightingManager::GetInstance();
			gameResources = (char*)GetGameResources();
			partyMemberBase = (struct Struct_ov017_0219e384_3*)GetPartyMemberBaseByIndex_0200ff1c(gameState, 0);
			if (partyMemberBase != 0 && partyMemberBase->motion_be_ == 2) {
				battleId = partyMemberBase->battleId_1b2_;
				if (battleId != 0 && battleId >= 1 && battleId <= 0x7fff) {
					activeZone = *(struct Struct_ov017_0219dc90_2**)(gameResources + Enum_ov017_0219e384_14072);
					if (activeZone != 0) {
						zoneId = *(unsigned short*)activeZone;
						monsterIndex = 0x7fff - 0x8000;
						for (i = 0; i < 12; i++) {
							struct Struct_ov017_0219e384_4* monster;
							monsterIndex = i + (activeZone->slotIndex_2_0_ * 12 + 0x70);
							monster = (struct Struct_ov017_0219e384_4*)gameState->GetMaybeFieldMonsterByIndex(monsterIndex);
							if (monster == 0) {
								continue;
							}
							id = monster->id_16a_;
							if (id != battleId || monster->motion_be_ != 2) {
								continue;
							}
							if (monster->motion_be_ == 6) {
								continue;
							}
							if (((Object3D*)monster)->IsVisible() == 0) {
								continue;
							}
							if (zoneId != ((Object3D*)monster)->GetField06()) {
								continue;
							}
							if (inline_ov017_0219e384_3(monster) != 8 && inline_ov017_0219e384_3(monster) != 9 && inline_ov017_0219e384_3(monster) != 0) {
								monster->targetObjectIndex_166_ = GetProtagonistObjectIndex_020100a8(gameState);
								SetFieldMonsterState_02076ccc(monster, 8);
							}
							battleId = id;
							break;
						}
						if (monsterIndex >= 0) {
							ResetBattleManager_ov017_021b6f18(*(void**)(gameResources + Enum_ov017_0219e384_14104));
							func_ov017_02196c08((unsigned char*)&var18.monsterBattleRequest_c_);
							var18.monsterBattleRequest_c_.unknown_0_ = 1;
							var18.monsterBattleRequest_c_.protagonistObjectIndex_1_ = GetProtagonistObjectIndex_020100a8(gameState);
							var18.monsterBattleRequest_c_.battleId_4_ = battleId;
							var18.monsterBattleRequest_c_.monsterIndex_2_ = monsterIndex;
							SetTreasureMapBossFlags_ov017_021b6e70(&var18.monsterBattleRequest_c_, monsterIndex);
							var18.monsterBattleRequest_c_.timeOfDayIndex_12_ = lightingManager[0x26];
							func_ov017_021a7a74(gameResources, &var18.monsterBattleRequest_c_);
						}
					}
				}
			}
		}
		if (task->unknown_12_ != 0) {
			Zone3D* zone = (Zone3D*)GetZone3D_02012fe4();
			*(unsigned short*)((char*)zone + Enum_ov017_0219e384_10118) = task->unknown_12_;
			if (((task->unknown_14_ << 18) >> 18) != -1) {
				*(unsigned short*)((char*)zone + Enum_ov017_0219e384_10116) = (task->unknown_14_ << 18) >> 18;
			}
			*(unsigned char*)((char*)zone + Enum_ov017_0219e384_10120) = (task->unknown_14_ << 16) >> 30;
			var18.unknown_3c_.unknown_0_[0] = task->unknown_16_ << 7;
			var18.unknown_3c_.unknown_0_[1] = task->unknown_18_ << 7;
			var18.unknown_3c_.unknown_0_[2] = task->unknown_1a_ << 7;
			*(Vector3i*)((int*)((char*)zone + Enum_ov017_0219e384_10100)) = *(Vector3i const*)((int*)&var18.unknown_3c_);
			*(int*)((char*)zone + Enum_ov017_0219e384_10112) = task->unknown_1c_;
			UpdateShipPlacement_020a72ac(zone, task->unknown_1e_);
			VectorizedMemset(&task->unknown_12_, 0, 0xe);
		}
		if (*(short*)(gameResources + Enum_ov017_0219e384_17586) >= 0) {
			void* noticeQueue = GetNoticeQueue_020936f8();
			QueueNotice_02094030(noticeQueue, *(short*)(gameResources + Enum_ov017_0219e384_17586), -1, 0);
			*(short*)(gameResources + Enum_ov017_0219e384_17586) = -1;
		}
		task->isFinished_1_ = 1;
	}
}
