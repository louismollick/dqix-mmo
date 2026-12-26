#include <globaldefs.h>
#include "Resource/ActionDataTables.h"
#include "GameState/GameState.h"
#include "Combat/Main/BattleList.h"
#include "Grotto/Main/ActiveGrottoClass.h"
#include "World/Object3D.h"


struct Struct_ov023_021eeaac_2 { int state_0_; };
struct LocalWireless_0202c1a4;
struct Combatant_02049b54_2;
struct Struct_02046574_2;
struct StringList_02072a68_2 { int unknown_0_[2]; };
struct Struct_ov000_0217964c_2 : Object3D { char unknown_ac_[0x138 - sizeof(Object3D)]; void* pCurrentStats_138_; };
struct Struct_ov003_02162f40 { char unknown_0_[0x2a]; signed char ownerObjectIndex_2a_; };
struct Struct_0202ea4c { int unknown_0_; Vector3fix eye_4_, target_10_; char unknown_1c_[0x40 - 0x1c]; };
struct Struct_ov023_021ef6f4_3 {
    char unknown_0_[0x2a0]; Struct_ov003_02162f40* pBattleSetup_2a0_;
    char unknown_2a4_[0xc18 - 0x2a4]; Struct_0202ea4c battleCamera_c18_;
    char unknown_c58_[0xeac - 0xc58]; int step_eac_;
    char unknown_eb0_[0x576c - 0xeb0]; unsigned char isExperienceGiven_576c_;
    char unknown_576d_[0x58c0 - 0x576d]; int totalExperience_58c0_;
    char unknown_58c4_[8]; unsigned short turnCount_58cc_;
    char unknown_58ce_[0x5904 - 0x58ce]; StringList_02072a68_2 resultStringList_5904_;
    char unknown_590c_[0x6e2e - 0x590c]; unsigned char bossCount_6e2e_; char unknown_6e2f_;
    unsigned short bossObjectIndices_6e30_[3];
};
struct MessageWindow_020465c0 {
    char unknown_0_[0x20]; void* pEnemyTargetNoun_20_;
    char unknown_24_[0x2c8 - 0x24]; int defaultCursorIndex_2c8_;
    char unknown_2cc_[0x998 - 0x2cc]; int isOpen_998_; int unknown_99c_; int messageState_9a0_;
    char unknown_9a4_[0x19b2 - 0x9a4]; unsigned char hasTextSound_19b2_;
};
struct Struct_ov023_021ef6f4 { char unknown_0_[0x23ec]; ActiveGrottoClass grotto_23ec_; };
struct Struct_ov023_021ef6f4_2 { char* pName_0_; };
extern "C" Struct_ov023_021eeaac_2* _ZZ21inline_ov023_021f4c04vE1s;
extern char gMusicManager_02109bf4[] __attribute__((aligned(4)));
extern char data_ov023_021fe258[];
extern "C" MessageWindow_020465c0* GetMessageWindow_020421a0();
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(LocalWireless_0202c1a4*);
extern "C" void func_ov000_02163b60(void*);
extern "C" void ResetBattleEndPhaseState_ov023_021eefac(Struct_ov023_021eeaac_2*);
extern "C" Struct_ov000_0217964c_2* GetEnemyByIndex_0200fea4(GameState*, int);
extern "C" const char* FindStringInList_02072a68(StringList_02072a68_2*, int);
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0*, int, int);
extern "C" int IsJinglePlaying_0209ca2c(void*);
extern "C" void func_ov023_021f00f4(int*, int, int, int);
extern "C" Vector3fix GetCombatantLineupPosition_02049b54(Combatant_02049b54_2*);
extern "C" void SetCombatantOnBattlefield_02049f28(unsigned char*);
extern "C" void ComputeCameraOrbit_0202ea4c(Struct_0202ea4c*);
extern "C" void UpdateAnchoredBattleCamera_ov000_0216d50c(void*);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState*);
extern "C" void PlayJingle_0209c6d8(void*, int);
extern "C" void func_020117cc(char*, DetailedTreasureMapData*);
extern "C" void func_ov023_021ed988(char*, int);
extern "C" Struct_ov023_021ef6f4_2* FindActionData_02079e2c(char*, int);
extern "C" void SetMessageString_02046574(Struct_02046574_2*, int, char*);
extern "C" {
void* func_0202ae18();
Struct_ov023_021ef6f4* GetZone3D_02012fe4();
void __clear(void*, unsigned int);
void InitEnemyNoun_020e4ce8(void*, Struct_ov000_0217964c_2*, int);
void StartMessage_0204500c(MessageWindow_020465c0*, const char*, int, int);
int IsMessageDismissed_ov023_021f4fc8();
void ResetBattleCamera_ov000_0216d370(void*, int, int, int);
void SetBattlingPartyMembersVisible_ov000_02163b90(Struct_ov023_021ef6f4_3*, int);
int GetMessageChoice_020457e0(MessageWindow_020465c0*);
void func_02011744(GameState*);
}

extern bool continuedLegacyBattle;
extern unsigned int suspendedHeroes;

// USA: UpdateBattleEndLegacyMapBossPhase_ov023_021ef6f4
extern "C" ARM int UpdateBattleEndLegacyMapBossPhase_ov023_021ef6f4(Struct_ov023_021ef6f4_3* battleScene) {
    GameState* gameState = GameState::GetInstance();
    Struct_ov023_021eeaac_2* phaseState = _ZZ21inline_ov023_021f4c04vE1s;
    MessageWindow_020465c0* messageWindow = GetMessageWindow_020421a0();
    void* wireless = func_0202ae18();
    DetailedTreasureMapData* treasureMap = GetZone3D_02012fe4()->grotto_23ec_.GetDetailedData();
    char text[0x300];
    __clear(text, sizeof(text));
    int enemyNoun[3];
    if (phaseState->state_0_ == 0) {
        // A guest can run the battle after Continue, but the map and the
        // experience the boss would consume still belong to seat zero.
        if (continuedLegacyBattle && (suspendedHeroes & 1)) {
            if (gameState->protagonistObjectIndex_ == 0) {
                treasureMap->UpdateFollowingCompletion(false, battleScene->turnCount_58cc_);
                func_020117cc((char*)gameState, treasureMap);
                func_02011744(gameState);
            }
            ResetBattleEndPhaseState_ov023_021eefac(phaseState);
            return 5;
        }
        // Combat ownership may still be with a guest after an earlier skip.
        // The host commands again on an ordinary winning turn.
        int rewardOwner = continuedLegacyBattle ? 0 : battleScene->pBattleSetup_2a0_->ownerObjectIndex_2a_;
        if (!IsLocalWirelessOn_0202b7d8((int*)wireless) || rewardOwner == GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4*)wireless)) {
            func_ov000_02163b60(battleScene);
            phaseState->state_0_ = 1;
        } else { ResetBattleEndPhaseState_ov023_021eefac(phaseState); return 5; }
    } else if (phaseState->state_0_ == 1) {
        int candidateCount = 1;
        if (treasureMap->legacy_.bossID_ == 9) candidateCount = 3;
        for (int i = 0; i < candidateCount; ++i) {
            Struct_ov000_0217964c_2* boss = GetEnemyByIndex_0200fea4(gameState, i + 0xc0);
            if (boss && boss->pCurrentStats_138_) {
                battleScene->bossObjectIndices_6e30_[battleScene->bossCount_6e2e_] = boss->unknown_4_;
                ++battleScene->bossCount_6e2e_;
            }
        }
        if ((!treasureMap->legacy_.minTurns_ || battleScene->turnCount_58cc_ < treasureMap->legacy_.minTurns_) && battleScene->turnCount_58cc_ < 1000) {
            Struct_ov000_0217964c_2* namedBoss = GetEnemyByIndex_0200fea4(gameState, battleScene->bossObjectIndices_6e30_[0]);
            if (treasureMap->legacy_.bossID_ == 9) namedBoss = GetEnemyByIndex_0200fea4(gameState, battleScene->bossObjectIndices_6e30_[1]);
            InitEnemyNoun_020e4ce8(enemyNoun, namedBoss, 1);
            sprintf(text, FindStringInList_02072a68(&battleScene->resultStringList_5904_, 0x23));
            messageWindow->pEnemyTargetNoun_20_ = enemyNoun;
            SetMessageNumber_020465c0(messageWindow, 0, battleScene->turnCount_58cc_);
            SetMessageNumber_020465c0(messageWindow, 1, treasureMap->legacy_.level_);
            StartMessage_0204500c(messageWindow, text, 1, 0xe3);
            messageWindow->hasTextSound_19b2_ = 0;
            messageWindow->isOpen_998_ = 1;
            phaseState->state_0_ = 2;
        } else phaseState->state_0_ = 3;
    } else if (phaseState->state_0_ == 2) {
        if (!IsJinglePlaying_0209ca2c(gMusicManager_02109bf4) && IsMessageDismissed_ov023_021f4fc8()) phaseState->state_0_ = 3;
    } else if (phaseState->state_0_ == 3) {
        ResetBattleCamera_ov000_0216d370(&battleScene->battleCamera_c18_, 1, 1, 1);
        int distanceScale = 0x3000;
        if (treasureMap->legacy_.bossID_ == 9) distanceScale = 0x2333;
        int radiusSum = 0;
        int tallestHeight = 0;
        Vector3fix bossCenter;
        func_ov023_021f00f4(&bossCenter.x, 0, 0, 0);
        for (int i = 0; i < battleScene->bossCount_6e2e_; ++i) {
            Struct_ov000_0217964c_2* boss = GetEnemyByIndex_0200fea4(gameState, battleScene->bossObjectIndices_6e30_[i]);
            boss->position_ = GetCombatantLineupPosition_02049b54((Combatant_02049b54_2*)boss);
            boss->rotation_.x = 0;
            boss->rotation_.y = 0;
            boss->rotation_.z = 0;
            Vector3fix_Add(&bossCenter, &boss->position_, &bossCenter);
            radiusSum += boss->GetRadius();
            if (tallestHeight < boss->GetHeight()) tallestHeight = boss->GetHeight();
            boss->MaybeSetRegularAnimation(data_ov023_021fe258, 8);
            boss->TransitionInheritedAlpha(31, 200);
            boss->MakeVisible();
            SetCombatantOnBattlefield_02049f28((unsigned char*)boss);
        }
        bossCenter.x = fix32_Divide(bossCenter.x, battleScene->bossCount_6e2e_ << 12);
        bossCenter.y = fix32_Divide(bossCenter.y, battleScene->bossCount_6e2e_ << 12);
        bossCenter.z = fix32_Divide(bossCenter.z, battleScene->bossCount_6e2e_ << 12);
        SetBattlingPartyMembersVisible_ov000_02163b90(battleScene, 0);
        int halfHeight = fix32_Divide(tallestHeight, 0x2000);
        Vector3fix cameraTarget;
        func_ov023_021f00f4(&cameraTarget.x, bossCenter.x, bossCenter.y + halfHeight, bossCenter.z);
        int cameraDistance = FIX32_MULTIPLY(radiusSum, distanceScale);
        Vector3fix cameraEye;
        func_ov023_021f00f4(&cameraEye.x, cameraTarget.x, cameraTarget.y, cameraTarget.z + cameraDistance);
        battleScene->battleCamera_c18_.target_10_ = cameraTarget;
        battleScene->battleCamera_c18_.eye_4_ = cameraEye;
        ComputeCameraOrbit_0202ea4c(&battleScene->battleCamera_c18_);
        UpdateAnchoredBattleCamera_ov000_0216d50c(&battleScene->battleCamera_c18_);
        sprintf(text, FindStringInList_02072a68(&battleScene->resultStringList_5904_, 0x1b));
        Struct_ov000_0217964c_2* namedBoss = GetEnemyByIndex_0200fea4(gameState, battleScene->bossObjectIndices_6e30_[0]);
        if (treasureMap->legacy_.bossID_ == 9) namedBoss = GetEnemyByIndex_0200fea4(gameState, battleScene->bossObjectIndices_6e30_[1]);
        InitEnemyNoun_020e4ce8(enemyNoun, namedBoss, 1);
        messageWindow->pEnemyTargetNoun_20_ = enemyNoun;
        StartMessage_0204500c(messageWindow, text, 1, 0xe3);
        messageWindow->hasTextSound_19b2_ = 0;
        messageWindow->isOpen_998_ = 1;
        phaseState->state_0_ = 4;
    } else if (phaseState->state_0_ == 4) {
        if (IsMessageDismissed_ov023_021f4fc8()) {
            if (treasureMap->legacy_.level_ >= 99) {
                sprintf(text, FindStringInList_02072a68(&battleScene->resultStringList_5904_, 0x1d));
                Struct_ov000_0217964c_2* namedBoss = GetEnemyByIndex_0200fea4(gameState, battleScene->bossObjectIndices_6e30_[0]);
                if (treasureMap->legacy_.bossID_ == 9) namedBoss = GetEnemyByIndex_0200fea4(gameState, battleScene->bossObjectIndices_6e30_[1]);
                InitEnemyNoun_020e4ce8(enemyNoun, namedBoss, 1);
                messageWindow->pEnemyTargetNoun_20_ = enemyNoun;
                StartMessage_0204500c(messageWindow, text, 1, 0xe3);
                messageWindow->hasTextSound_19b2_ = 0;
                messageWindow->isOpen_998_ = 1;
                phaseState->state_0_ = 8;
            } else {
                sprintf(text, FindStringInList_02072a68(&battleScene->resultStringList_5904_, 0x1c), treasureMap->legacy_.bossName_);
                Struct_ov000_0217964c_2* namedBoss = GetEnemyByIndex_0200fea4(gameState, battleScene->bossObjectIndices_6e30_[0]);
                if (treasureMap->legacy_.bossID_ == 9) namedBoss = GetEnemyByIndex_0200fea4(gameState, battleScene->bossObjectIndices_6e30_[1]);
                InitEnemyNoun_020e4ce8(enemyNoun, namedBoss, 1);
                messageWindow->pEnemyTargetNoun_20_ = enemyNoun;
                StartMessage_0204500c(messageWindow, text, 1, 0xe3);
                messageWindow->hasTextSound_19b2_ = 0;
                messageWindow->isOpen_998_ = 1;
                phaseState->state_0_ = 5;
            }
        }
    } else if (phaseState->state_0_ == 5) {
        if (IsMessageDismissed_ov023_021f4fc8()) {
            GetPartyMemberBaseByIndex_0200ff1c(gameState, GetProtagonistObjectIndex_020100a8(gameState));
            sprintf(text, FindStringInList_02072a68(&battleScene->resultStringList_5904_, 0x1e));
            Struct_ov000_0217964c_2* namedBoss = GetEnemyByIndex_0200fea4(gameState, battleScene->bossObjectIndices_6e30_[0]);
            if (treasureMap->legacy_.bossID_ == 9) namedBoss = GetEnemyByIndex_0200fea4(gameState, battleScene->bossObjectIndices_6e30_[1]);
            InitEnemyNoun_020e4ce8(enemyNoun, namedBoss, 1);
            messageWindow->pEnemyTargetNoun_20_ = enemyNoun;
            SetMessageNumber_020465c0(messageWindow, 0, battleScene->totalExperience_58c0_);
            StartMessage_0204500c(messageWindow, text, 1, 0xe3);
            messageWindow->hasTextSound_19b2_ = 0;
            messageWindow->isOpen_998_ = 1;
            messageWindow->defaultCursorIndex_2c8_ = 1;
            phaseState->state_0_ = 6;
        }
    } else if (phaseState->state_0_ == 6) {
        if (messageWindow->messageState_9a0_ != 3) return battleScene->step_eac_;
        if (!GetMessageChoice_020457e0(messageWindow)) phaseState->state_0_ = 7; else phaseState->state_0_ = 8;
    } else if (phaseState->state_0_ == 7) {
        if (IsMessageDismissed_ov023_021f4fc8()) {
            battleScene->isExperienceGiven_576c_ = 1;
            sprintf(text, FindStringInList_02072a68(&battleScene->resultStringList_5904_, 0x1f));
            Struct_ov000_0217964c_2* namedBoss = GetEnemyByIndex_0200fea4(gameState, battleScene->bossObjectIndices_6e30_[0]);
            if (treasureMap->legacy_.bossID_ == 9) namedBoss = GetEnemyByIndex_0200fea4(gameState, battleScene->bossObjectIndices_6e30_[1]);
            InitEnemyNoun_020e4ce8(enemyNoun, namedBoss, 1);
            messageWindow->pEnemyTargetNoun_20_ = enemyNoun;
            SetMessageNumber_020465c0(messageWindow, 0, treasureMap->legacy_.level_ + 1);
            StartMessage_0204500c(messageWindow, text, 1, 0xe3);
            messageWindow->hasTextSound_19b2_ = 0;
            messageWindow->isOpen_998_ = 1;
            PlayJingle_0209c6d8(gMusicManager_02109bf4, 0x35);
            treasureMap->UpdateFollowingCompletion(true, 0);
            func_020117cc((char*)gameState, treasureMap);
            func_02011744(gameState);
            if (treasureMap->legacy_.GetLearnedMove(treasureMap->legacy_.level_, -1)) phaseState->state_0_ = 9;
            else phaseState->state_0_ = 11;
        }
    } else if (phaseState->state_0_ == 8) {
        func_ov023_021ed988((char*)battleScene, 1500);
        treasureMap->UpdateFollowingCompletion(false, battleScene->turnCount_58cc_);
        func_020117cc((char*)gameState, treasureMap);
        func_02011744(gameState);
        phaseState->state_0_ = 10;
    } else if (phaseState->state_0_ == 9) {
        if (IsMessageDismissed_ov023_021f4fc8()) {
            int learnedActionId = treasureMap->legacy_.GetLearnedMove(treasureMap->legacy_.level_, 1);
            if (learnedActionId) {
                Struct_ov023_021ef6f4_2* actionData = FindActionData_02079e2c((char*)GetActionTables_020797dc(), (short)learnedActionId);
                sprintf(text, FindStringInList_02072a68(&battleScene->resultStringList_5904_, 0x20));
                Struct_ov000_0217964c_2* namedBoss = GetEnemyByIndex_0200fea4(gameState, battleScene->bossObjectIndices_6e30_[0]);
                if (treasureMap->legacy_.bossID_ == 9) namedBoss = GetEnemyByIndex_0200fea4(gameState, battleScene->bossObjectIndices_6e30_[1]);
                InitEnemyNoun_020e4ce8(enemyNoun, namedBoss, 1);
                messageWindow->pEnemyTargetNoun_20_ = enemyNoun;
                SetMessageString_02046574((Struct_02046574_2*)messageWindow, 1, actionData->pName_0_);
                StartMessage_0204500c(messageWindow, text, 1, 0xe3);
                messageWindow->hasTextSound_19b2_ = 0;
                messageWindow->isOpen_998_ = 1;
            }
            phaseState->state_0_ = 11;
        }
    } else if (phaseState->state_0_ == 10) {
        if (!GetEnemyByIndex_0200fea4(gameState, battleScene->bossObjectIndices_6e30_[0])->GetInheritedAlpha() || !battleScene->bossCount_6e2e_) phaseState->state_0_ = 11;
    } else if (phaseState->state_0_ == 11) {
        if (IsMessageDismissed_ov023_021f4fc8()) { ResetBattleEndPhaseState_ov023_021eefac(phaseState); return 5; }
    }
    return battleScene->step_eac_;
}
