#include <globaldefs.h>
#include "Combat/BufferedScriptResult.h"
#include "GameState/GameState.h"
#include "Graphics/LightingManager.h"
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_02033fa0 func_02033ad8
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define func_02011584 func_020112f4
#endif

struct Struct_01ff91ac_22;

struct Struct_01ff91ac_23 {
    unsigned char unknown_0_;
    unsigned char unknown_1_;
    unsigned short unknown_2_;
};

struct Struct_ov017_021b7284_9 {
    unsigned char unknown_0_[0x8];
    SafeAllocator allocator_8_;
    unsigned char unknown_1c_[0x1c - 0x8 - sizeof(SafeAllocator)];
    Struct_01ff91ac_23 battleSetup_1c_;
    unsigned char unknown_20_;
    unsigned char timeOfDayIndex_21_;
    unsigned short unknown_22_;
    unsigned short battleId_24_;
    unsigned char unknown_26_[2];
    int scriptedBattleId_28_;
    Struct_02074060 scriptedBattle_2c_;
    unsigned char unknown_40_[2];
    unsigned char isShipEncounter_42_;
    unsigned char unknown_43_;
    short encounterGroupId_44_;
    unsigned char unknown_46_[2];
    int unknown_48_;
    int unknown_4c_;
    unsigned char unknown_50_;
    unsigned char unknown_51_;
    unsigned char unknown_52_[0x6ac - 0x52];
    void* pBattleScene_6ac_;
    Struct_01ff91ac_22* pBattle_6b0_;
    unsigned short state_6b4_;
    unsigned short battleFlags_6b6_;
};

union Struct_ov017_021b7284 {
    struct {
        unsigned short unknown_0_[3];
        unsigned short unknown_6_;
        unsigned char monsterCounts_8_[3];
    };
    unsigned short unknown1_0_[6];
};

struct Struct_ov017_021b7284_2 {
    short unknown_0_[3];
    short unknown_6_[3];
};

struct Struct_ov017_021b7284_3 {
    Struct_01ff91ac_23* pBattleSetup_0_;
    unsigned short monsterIds_4_[3];
    unsigned short leadMonsterId_a_;
    unsigned char monsterCounts_c_[3];
};

struct Struct_ov000_021605d0 {
    Struct_01ff91ac_22* unknown_0_;
    Struct_01ff91ac_23* unknown_4_;
    SafeAllocator* unknown_8_;
};

struct Struct_ov017_021b7284_4 {
#if defined(jpn)
    unsigned char unknown_0_[0x125];
#else
    unsigned char unknown1_0_[0x105];
#endif
    unsigned char unknown_105_;
};

struct Struct_0209afd4_5;
struct Struct_0209bdc8;
struct GroundAttributes_0204bd7c;
struct Struct_02099a68;
struct Struct_0205859c;

struct Struct_ov017_021b7284_5 {
    unsigned short groupId_0_;
};

struct Struct_ov017_021b7284_6 {
#if defined(jpn)
    unsigned char unknown_0_[0x5c];
    unsigned char fieldEncounterGroups_60_[0x120 - 0x5c];
#else
    unsigned char unknown1_0_[0x60];
    unsigned char fieldEncounterGroups_60_[0x124 - 0x60];
#endif
    unsigned char battleEncounterGroups_124_[4];
};

struct Struct_ov017_021b7284_7 {
    unsigned char unknown_0_[2];
    short monsterId_2_;
    unsigned char unknown_4_[0x168 - 0x4];
    unsigned short encounterGroupId_168_;
};

struct Struct_02018300_3 {
    unsigned char unknown_0_[0xb2];
    unsigned short moveSpeed_b2_;
};

struct PartyMember_02053f7c_3;

struct Struct_ov017_021b7284_8 {
    unsigned char unknown_0_[0xf78];
    unsigned char memberObjectIndices_f78_[4];
    unsigned char memberCount_f7c_;
};

struct LocalWireless_0202c1a4 {
    int unknown_0_;
    unsigned char unknown_4_[0x100d - 0x4];
    unsigned char unknown_100d_;
};

struct BattleJoinRecord_0207d7f4 {
    unsigned char unknown_0_[2];
    unsigned short battleZoneId_2_;
    signed char unknown_4_;
    signed char unknown_5_;
    unsigned char unknown_6_[2];
    signed char unknown_8_[4];
};

extern "C" Struct_ov017_021b7284_4* GetZone3D_02012fe4(void);
extern "C" Struct_ov017_021b7284_6* FindCurrentActiveZone_02027cb0(void);
extern "C" Struct_ov017_021b7284_7* FindFieldMonsterById_ov017_021a278c(void* gameResources, int fieldMonsterId);
extern "C" int RollScriptedBattleId_ov017_021b8a34(Struct_0209afd4_5* battleEncounterGroups, int groupId, int monsterId);
extern "C" int func_ov017_021b8abc(int arg0, Struct_ov017_021b7284* arg1);
extern "C" void func_ov017_021b8b34(Struct_ov017_021b7284_2* arg0);
extern "C" void func_0209b448(Struct_0209afd4_5* arg0, int arg1, Struct_ov017_021b7284_2* arg2, Struct_ov017_021b7284_6* arg3);
extern "C" GroundAttributes_0204bd7c* func_02033fa0(void* arg0);
extern "C" unsigned short GetBattleZoneId_0204bd7c(GroundAttributes_0204bd7c* groundAttributes);
extern "C" Struct_02099a68* func_02011584(void* arg0);
extern "C" int func_02099a68(Struct_02099a68* arg0, unsigned short arg1);
extern "C" Struct_ov017_021b7284_5* func_0209bdc8(Struct_0209bdc8* arg0, int arg1, unsigned int arg2);
extern "C" void PickBattleEncounterMonsters_0209afd4(Struct_0209afd4_5* battleEncounterGroups, short monsterId, short groupId, short monsterGroupId, Struct_ov017_021b7284_2* pickedMonsters, Struct_ov017_021b7284_6* activeZone);
extern "C" void func_ov000_0215d414(Struct_01ff91ac_22* arg0, Struct_ov017_021b7284_3* arg1);
extern "C" void InitBattleScene_ov000_02160140(void* battleScene);
extern "C" void func_ov017_02195540(unsigned char* arg0);
extern "C" void func_ov000_021605d0(unsigned char* arg0, Struct_ov000_021605d0* arg1);
extern "C" Struct_0205859c* GetEffectManager_02057924(void);
extern "C" void func_0205859c(Struct_0205859c* arg0);
extern "C" LocalWireless_0202c1a4* func_0202ae18(void);
struct Struct_0200ffc0;
extern "C" void* GetShip_0200ffc0(Struct_0200ffc0* gameState);
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3* object, int standStill);
extern "C" void SetPartyMemberBattleId_02053f7c(PartyMember_02053f7c_3* member, unsigned short battleId, int isForced);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" void __clear(void* arg0, int arg1);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void StartBattleWithMembers_ov017_021b848c(Struct_ov017_021b7284_9* battleManager, signed char* joinedMembers, signed char ownerObjectIndex, int isJoiningLate, unsigned short battleZoneId, signed char surpriseSide, int isStartMessageShown, int scriptedBattleId);
extern "C" BattleJoinRecord_0207d7f4* GetBattleJoinTable_0207d78c(void);
extern "C" int IsBattleJoinRecordComplete_0207d978(BattleJoinRecord_0207d7f4* battleJoinTable, unsigned short battleId);
extern "C" int func_0207da30(unsigned char* arg0, int arg1, int arg2);
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(LocalWireless_0202c1a4* wireless);
extern "C" void SetBattleJoinDecision_0207d7f4(BattleJoinRecord_0207d7f4* battleJoinTable, unsigned short battleId, int memberIndex, int isJoining, signed char ownerObjectIndex, unsigned short battleZoneId, unsigned char surpriseSide);
extern "C" BattleJoinRecord_0207d7f4* FindBattleJoinRecord_0207d9bc(BattleJoinRecord_0207d7f4* battleJoinTable, unsigned short battleId);
extern "C" void func_ov017_021ca2a0(int arg0, int arg1);

struct Struct_ov017_021b7284_10 {
    unsigned short battleId_0_;
    unsigned short battleZoneId_2_;
    unsigned char unknown_4_;
    unsigned char isShipEncounter_5_;
    short encounterGroupId_6_;
    unsigned char unknown_8_;
    unsigned char unknown_9_;
    unsigned short scriptedBattleId_a_;
    unsigned char timeOfDayIndex_c_;
};

extern "C" void func_ov017_021c5284(Struct_ov017_021b7284_10* arg0);
extern "C" void SendPartyMemberHeldItems_ov017_021cff8c(int memberIndex, int isForced);

// USA: SetUpBattle_ov017_021b7284
// JPN: func_ov017_021b7834
extern "C" ARM void SetUpBattle_ov017_021b7284(Struct_ov017_021b7284_9* battleManager) {
    int i;
    int encounterScriptedBattleId;
    int encounterGroupId;
    GameState* gameState = GameState::GetInstance();
    Struct_ov017_021b7284_4* zone = GetZone3D_02012fe4();
    Struct_ov017_021b7284_3 enemySetup;
    Struct_ov000_021605d0 sceneParams;
    Struct_ov017_021b7284_10 startNotice;
    Struct_ov017_021b7284 chosenEncounter;
    Struct_ov017_021b7284_2 pickedMonsters;
    Struct_ov017_021b7284_2 drawnMonsters;
    Struct_ov017_021b7284 encounter;
    signed char joinedMembers[4];
    enemySetup.pBattleSetup_0_ = &battleManager->battleSetup_1c_;
    int scriptedBattleId = battleManager->scriptedBattleId_28_;
    encounterGroupId = battleManager->encounterGroupId_44_;
    unsigned char isShipEncounter = battleManager->isShipEncounter_42_;
    unsigned short battleId = battleManager->battleId_24_;
    GameState* encounterGameState = GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    memset(&encounter, 0, sizeof(encounter));

    if (scriptedBattleId >= 0) {
        func_02074114(&battleManager->scriptedBattle_2c_, scriptedBattleId);
        Struct_02074060* scriptedBattle = &battleManager->scriptedBattle_2c_;
        for (i = 0; i < 3; i++) {
            encounter.unknown_0_[i] = scriptedBattle->monsterIds_2_[i];
            encounter.monsterCounts_8_[i] = scriptedBattle->monsterCounts_8_[i];
        }
    } else {
        encounterScriptedBattleId = -1;
        if (isShipEncounter != 0) {
            Struct_ov017_021b7284_6* activeZone = FindCurrentActiveZone_02027cb0();
            if (activeZone == NULL) {
                goto done;
            }
            Struct_ov017_021b7284_7* monster = FindFieldMonsterById_ov017_021a278c(gameResources, battleId);
            if (monster != NULL) {
                encounterScriptedBattleId = RollScriptedBattleId_ov017_021b8a34((Struct_0209afd4_5*)activeZone->battleEncounterGroups_124_, encounterGroupId, monster->monsterId_2_);
            }
            if (func_ov017_021b8abc(encounterScriptedBattleId, &encounter) != 0) {
                goto done;
            }
            func_ov017_021b8b34(&drawnMonsters);
            func_ov017_021b8b34(&drawnMonsters);
            func_0209b448((Struct_0209afd4_5*)activeZone->battleEncounterGroups_124_, (short)encounterGroupId, &drawnMonsters, activeZone);
            for (int i = 0; i < 3; i++) {
                encounter.unknown_0_[i] = drawnMonsters.unknown_0_[i];
                encounter.monsterCounts_8_[i] = drawnMonsters.unknown_6_[i];
            }
        } else {
            Struct_ov017_021b7284_7* monster;
            LightingManager* lightingManager = LightingManager::GetInstance();
            Struct_ov017_021b7284_6* activeZone = FindCurrentActiveZone_02027cb0();
            monster = FindFieldMonsterById_ov017_021a278c(gameResources, battleId);
            void* currentLeader = encounterGameState->GetUnknownGameObject();
            if (activeZone == NULL || monster == NULL) {
                goto done;
            }
            int monsterId = monster->monsterId_2_;
            unsigned short battleZoneId = GetBattleZoneId_0204bd7c(func_02033fa0(currentLeader));
            int encounterMask = func_02099a68(func_02011584(encounterGameState), battleZoneId);
            Struct_ov017_021b7284_5* fieldEncounterGroup = func_0209bdc8((Struct_0209bdc8*)activeZone->fieldEncounterGroups_60_, lightingManager->timeOfDayIndex_, encounterMask);
            unsigned short groupId;
            if (fieldEncounterGroup != NULL) {
                groupId = fieldEncounterGroup->groupId_0_;
            } else {
                groupId = monster->encounterGroupId_168_;
            }
            encounterScriptedBattleId = RollScriptedBattleId_ov017_021b8a34((Struct_0209afd4_5*)activeZone->battleEncounterGroups_124_, monster->encounterGroupId_168_, monsterId);
            if (func_ov017_021b8abc(encounterScriptedBattleId, &encounter) != 0) {
                goto done;
            }
            func_ov017_021b8b34(&pickedMonsters);
            func_ov017_021b8b34(&pickedMonsters);
            PickBattleEncounterMonsters_0209afd4((Struct_0209afd4_5*)activeZone->battleEncounterGroups_124_, (short)monsterId, (short)groupId, (short)monster->encounterGroupId_168_, &pickedMonsters, activeZone);
            for (int i = 0; i < 3; i++) {
                encounter.unknown_0_[i] = pickedMonsters.unknown_0_[i];
                encounter.monsterCounts_8_[i] = pickedMonsters.unknown_6_[i];
                encounter.unknown_6_ = monsterId;
            }
        }
    }
done:
    chosenEncounter = encounter;
    enemySetup.monsterIds_4_[0] = chosenEncounter.unknown_0_[0];
    enemySetup.monsterIds_4_[1] = chosenEncounter.unknown_0_[1];
    enemySetup.monsterIds_4_[2] = chosenEncounter.unknown_0_[2];
    enemySetup.leadMonsterId_a_ = chosenEncounter.unknown_6_;
    enemySetup.monsterCounts_c_[0] = chosenEncounter.monsterCounts_8_[0];
    enemySetup.monsterCounts_c_[1] = chosenEncounter.monsterCounts_8_[1];
    enemySetup.monsterCounts_c_[2] = chosenEncounter.monsterCounts_8_[2];
    func_ov000_0215d414(battleManager->pBattle_6b0_, &enemySetup);
#if defined(jpn)
    battleManager->pBattleScene_6ac_ = battleManager->allocator_8_.Allocate(0x79fc);
#else
    battleManager->pBattleScene_6ac_ = battleManager->allocator_8_.Allocate(0x780c);
#endif
    InitBattleScene_ov000_02160140(battleManager->pBattleScene_6ac_);
    func_ov017_02195540((unsigned char*)GetGameResources());
    sceneParams.unknown_0_ = battleManager->pBattle_6b0_;
    sceneParams.unknown_8_ = &battleManager->allocator_8_;
    sceneParams.unknown_4_ = &battleManager->battleSetup_1c_;
    func_ov000_021605d0((unsigned char*)battleManager->pBattleScene_6ac_, &sceneParams);
    zone->unknown_105_ |= 1;
    func_0205859c(GetEffectManager_02057924());
    LocalWireless_0202c1a4* wireless = func_0202ae18();

    if (battleManager->unknown_20_ != 0) {
        Struct_02018300_3* currentLeader = (Struct_02018300_3*)gameState->GetUnknownGameObject();
        void* ship = GetShip_0200ffc0((Struct_0200ffc0*)gameState);
        Struct_ov017_021b7284_8* party = (Struct_ov017_021b7284_8*)GetParty_02010828(gameState);
        DisablePlayerControl_020397cc(currentLeader, 1);
        currentLeader->moveSpeed_b2_ = 0;
        GroundAttributes_0204bd7c* groundAttributes;
        if (battleManager->isShipEncounter_42_ != 0 && ship != NULL) {
            groundAttributes = func_02033fa0(ship);
        } else {
            groundAttributes = func_02033fa0(currentLeader);
        }
        for (int i = 0; i < party->memberCount_f7c_; i++) {
            SetPartyMemberBattleId_02053f7c((PartyMember_02053f7c_3*)gameState->GetPartyMemberByIndex(party->memberObjectIndices_f78_[i]), battleManager->battleId_24_, 1);
        }
        if (IsLocalWirelessOn_0202b7d8(&wireless->unknown_0_) == 0) {
            __clear(joinedMembers, sizeof(joinedMembers));
            for (int i = 0; i < party->memberCount_f7c_; i++) {
                joinedMembers[party->memberObjectIndices_f78_[i]] = 1;
            }
            int protagonistIndex = GetProtagonistObjectIndex_020100a8(gameState);
            StartBattleWithMembers_ov017_021b848c(battleManager, joinedMembers, protagonistIndex, 0, GetBattleZoneId_0204bd7c(groundAttributes), battleManager->unknown_51_, 1, battleManager->scriptedBattleId_28_);
        } else {
            BattleJoinRecord_0207d7f4* battleJoinTable = GetBattleJoinTable_0207d78c();
            int isJoiningLate = IsBattleJoinRecordComplete_0207d978(battleJoinTable, battleManager->battleId_24_) != 0 ? 1 : 0;
            if (func_0207da30((unsigned char*)battleJoinTable, battleManager->battleId_24_, GetProtagonistObjectIndex_020100a8(gameState))) {
                isJoiningLate = 0;
            }
            if (GetOwnProtagonistObjectIndex_0202c1a4(wireless) == 0) {
                int memberIndex = GetProtagonistObjectIndex_020100a8(gameState);
                int ownerObjectIndex = GetProtagonistObjectIndex_020100a8(gameState);
                SetBattleJoinDecision_0207d7f4(battleJoinTable, battleManager->battleId_24_, memberIndex, 1, ownerObjectIndex, GetBattleZoneId_0204bd7c(groundAttributes), battleManager->unknown_51_);
                if (IsBattleJoinRecordComplete_0207d978(battleJoinTable, battleManager->battleId_24_)) {
                    BattleJoinRecord_0207d7f4* record = FindBattleJoinRecord_0207d9bc(battleJoinTable, battleManager->battleId_24_);
                    if (record != NULL) {
                        StartBattleWithMembers_ov017_021b848c(battleManager, record->unknown_8_, record->unknown_4_, isJoiningLate, record->battleZoneId_2_, record->unknown_5_, isJoiningLate == 0, battleManager->scriptedBattleId_28_);
                    }
                }
            }
            int playerCount = wireless->unknown_100d_;
            if (playerCount > 1) {
                if (GetOwnProtagonistObjectIndex_0202c1a4(wireless) == 0 && isJoiningLate != 0) {
                    func_ov017_021ca2a0(0, battleManager->battleId_24_);
                    battleManager->unknown_4c_ = 1;
                    battleManager->state_6b4_ = 2;
                } else {
                    startNotice.unknown_4_ = battleManager->unknown_22_;
                    startNotice.battleId_0_ = battleManager->battleId_24_;
                    startNotice.battleZoneId_2_ = GetBattleZoneId_0204bd7c(groundAttributes);
                    startNotice.isShipEncounter_5_ = battleManager->isShipEncounter_42_;
                    startNotice.encounterGroupId_6_ = battleManager->encounterGroupId_44_;
                    startNotice.unknown_8_ = battleManager->unknown_51_;
                    startNotice.unknown_9_ = battleManager->unknown_48_ != 0;
                    startNotice.scriptedBattleId_a_ = battleManager->scriptedBattleId_28_;
                    startNotice.timeOfDayIndex_c_ = battleManager->timeOfDayIndex_21_;
                    func_ov017_021c5284(&startNotice);
                    if (battleManager->unknown_48_ != 0) {
                        battleManager->unknown_4c_ = 1;
                        battleManager->state_6b4_ = 2;
                    }
                }
            }
        }
    }

    if (IsLocalWirelessOn_0202b7d8(&wireless->unknown_0_)) {
        Struct_ov017_021b7284_8* party = (Struct_ov017_021b7284_8*)GetParty_02010828(gameState);
        for (int i = 0; i < party->memberCount_f7c_; i++) {
            SendPartyMemberHeldItems_ov017_021cff8c(party->memberObjectIndices_f78_[i], 0);
        }
    }
    battleManager->battleFlags_6b6_ |= 0x100;
}
