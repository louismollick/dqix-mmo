#include <globaldefs.h>
#include <std_library_functions.h>
#include <Filesystem/BackgroundLoader.h>
#include <Memory/SafeAllocator.h>
#include <Grotto/Main/ActiveGrottoClass.h>
#include <GameState/GameState.h>
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_ov017_021b8478 func_ov017_021b8988
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_0206f01c_2;
struct StringList_02072a68_2;
struct Struct_ov023_021edc08_5;
struct Struct_ov023_021eeaac_2;
struct Struct_020a0110;
struct Struct_020a0330;
struct Struct_020a0388;

struct Struct_ov023_021eefd0_8;
extern "C" void func_ov023_021edf38(void* arg0, Struct_ov023_021edc08_5* arg1);

struct Struct_ov023_021eefd0_8 {
    const char* unknown_0_;
    const char* unknown_4_;
    unsigned int unknown_8_;

    Struct_ov023_021eefd0_8& operator=(const Struct_ov023_021eefd0_8& arg0)
    {
        func_ov023_021edf38(this, (Struct_ov023_021edc08_5*)&arg0);
        return *this;
    }
};

struct Struct_ov023_021eefd0_9 {
    char unknown_0_[0x10];
    Struct_ov023_021eefd0_8* pTargetNoun_10_;
    char unknown_14_[0x20 - 0x14];
    Struct_ov023_021eefd0_8* pEnemyTargetNoun_20_;
#if defined(jpn)
    char unknown1_24_[0x868 - 0x24];
    int isOpen_998_;
    char unknown_86c_[0x17e2 - 0x86c];
    unsigned char hasTextSound_19b2_;

#else
    char unknown_24_[0x998 - 0x24];
    int isOpen_998_;
    char unknown_99c_[0x19b2 - 0x99c];
    unsigned char hasTextSound_19b2_;
    char unknown_19b3_[0x19d7 - 0x19b3];
    unsigned char isTargetPlural_19d7_;

#endif
};

struct Struct_ov023_021eefd0 {
    char unknown_0_[0xc];
    unsigned int unknown_c_0_ : 7;
    unsigned int highestLegacyMapLevel_c_7_ : 7;
    unsigned int unknown_d_6_ : 14;
    unsigned int unknown_f_4_ : 4;
    char unknown_10_[0x68 - 0x10];
    char unknown_68_[0xb0 - 0x68];
};

struct Struct_ov023_021eefd0_2 {
    unsigned short currentZoneID_0_;
#if defined(jpn)
    char unknown_2_[0x240c - 2];
#else
    char unknown1_2_[0x23ec - 2];
#endif

    ActiveGrottoClass grotto_23ec_;
};

struct Struct_ov023_021eefd0_3 {
    char unknown_0_[0xc];
    int scriptedBattleId_c_;
};

struct Struct_ov023_021eefd0_4 {
    char unknown_0_[0x8e30];
    int entryCount_8e30_;
};

struct Struct_ov023_021eefd0_5 {
    char unknown_0_[0x24];
    unsigned char isRegularMapBoss_24_;
    unsigned char isLegacyMapBoss_25_;
    char unknown_26_[0x678 - 0x26];
    char monsterTable_678_[0xc];
};

struct Struct_ov023_021eefd0_6 {
    int state_0_;
    int unknown_4_;
    int unknown_8_;
    int loadTaskId_c_;
    unsigned char isNothingGained_10_;
    char unknown_11_[0x10c - 0x11];
    char monsterTable_10c_[0xc];
};

struct Struct_ov023_021eefd0_7 {
    char unknown_0_[0x30];
    SafeAllocator workAllocator_30_;
#if defined(jpn)
    char unknown_44_[0x218 - 0x44];
    Struct_ov023_021eefd0_4* pBattle_29c_;
    Struct_ov023_021eefd0_5* pBattleSetup_2a0_;
    char unknown_220_[0xe28 - 0x220];
    int step_eac_;
    char unknown_e2c_[0x5ab9 - 0xe2c];
    unsigned char unknown_5ab9_;
    unsigned short resultMonsterId_58ca_;
    char unknown_5abc_[0x5af4 - 0x5abc];
    char resultStringList_5904_[0x7028 - 0x5af4];
    int isMapBossBattle_6e38_;
    char unknown_702c_[0x703a - 0x702c];
    unsigned char waitCount_6e4a_;

#else
    char unknown1_44_[0x29c - 0x44];
    Struct_ov023_021eefd0_4* pBattle_29c_;
    Struct_ov023_021eefd0_5* pBattleSetup_2a0_;
    char unknown_2a4_[0xeac - 0x2a4];
    int step_eac_;
    char unknown_eb0_[0x58c9 - 0xeb0];
    unsigned char resultMessageKind_58c9_;
    unsigned short resultMonsterId_58ca_;
    char unknown_58cc_[0x5904 - 0x58cc];
    char resultStringList_5904_[0x6e38 - 0x5904];
    int isMapBossBattle_6e38_;
    char unknown_6e3c_[0x6e4a - 0x6e3c];
    unsigned char waitCount_6e4a_;

#endif
};

extern "C" Struct_ov023_021eefd0_6* _ZZ21inline_ov023_021f4c04vE1s;
extern const char data_ov023_021fe230[];
extern const char data_ov023_021fe246[];
extern char gMusicManager_02109bf4[];
#if defined(jpn)
extern const char data_ov023_021fd4ec[];
extern const char data_ov023_021fd504[];
extern "C" void StartMessage_0204500c(Struct_ov023_021eefd0_9*, const char*, int);
#endif

extern "C" Struct_ov023_021eefd0_9* GetMessageWindow_020421a0();
extern "C" void ClearMonsterTable_0206efc4(void* monsterTable);
extern "C" void func_0206f200(int arg0, int arg1, int arg2, int arg3, int arg4);
extern "C" void* FindMonsterData_0206f4f0(Struct_0206f01c_2* monsterTable, int monsterId);
extern "C" void InitNoun_020e46c4(void* noun);
extern "C" const char* FindStringInList_02072a68(StringList_02072a68_2* stringList, int stringId);
extern "C" void GetBattleRecords_020ac4c0(void* records);
extern "C" void AddBattleVictoryCount_020a0330(Struct_020a0330* records, unsigned int count);
extern "C" void func_020a0110(Struct_020a0110* arg0, unsigned int arg1);
extern "C" void func_020a0388(Struct_020a0388* arg0, unsigned int arg1);
extern "C" void SetBattleRecords_020ac494(void* records);
extern "C" void PlayJingle_0209c6d8(void* manager, int jingleIndex);
extern "C" void func_ov017_021cfc74(unsigned char arg0);
extern "C" void ResetBattleEndPhaseState_ov023_021eefac(Struct_ov023_021eeaac_2* phaseState);
extern "C" int func_0201b588(int arg0);
extern "C" void func_020117cc(char* arg0, DetailedTreasureMapData* arg1);

extern "C" {
void __clear(void* arg0, unsigned long arg1);
Struct_ov023_021eefd0_3* func_ov017_021b8478(void* arg0);
Struct_ov023_021eefd0_8 func_ov023_021ed804(Struct_ov023_021eefd0_8 arg0, void* arg1);
#if !defined(jpn)
void StartMessage_0204500c(Struct_ov023_021eefd0_9* window, const char* text, int arg2, int arg3);
#endif
void* func_0202ae18();
int IsNotLocalWirelessGuest_0202c508(void* wireless);
int IsLocalWirelessGuest_0202c540(void* wireless);
int IsMessageDismissed_ov023_021f4fc8();
Struct_ov023_021eefd0_2* GetZone3D_02012fe4();
void func_020426bc(void* arg0, char* arg1, int arg2);
void VectorizedMemset(void* arg0, int arg1, unsigned int arg2);
void VectorizedInvertedMemcpy(const void* arg0, void* arg1, unsigned int arg2);
void func_02011744(GameState* arg0);
}

// USA: UpdateBattleEndResultMessagePhase_ov023_021eefd0
extern "C" ARM int UpdateBattleEndResultMessagePhase_ov023_021eefd0(Struct_ov023_021eefd0_7* battleScene)
{
    Struct_ov023_021eefd0_6* phaseState = _ZZ21inline_ov023_021f4c04vE1s;
    if (phaseState->state_0_ == 0)
    {
        void* monsterTable = battleScene->pBattleSetup_2a0_->monsterTable_678_;
        Struct_ov023_021eefd0_9* messageWindow = GetMessageWindow_020421a0();
        BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
        int hasNoLoadTask = 1;
        if (_ZZ21inline_ov023_021f4c04vE1s->loadTaskId_c_ > BackgroundLoader::TaskStatus_Invalid)
        {
            if (backgroundLoader->GetTaskStatus(_ZZ21inline_ov023_021f4c04vE1s->loadTaskId_c_))
            {
                void* loadedFile;
                unsigned int fileSize;
                backgroundLoader->GetLoadedFileByID(_ZZ21inline_ov023_021f4c04vE1s->loadTaskId_c_, &loadedFile, &fileSize);
                if (loadedFile != NULL)
                {
                    battleScene->workAllocator_30_.Reset();
                    monsterTable = _ZZ21inline_ov023_021f4c04vE1s->monsterTable_10c_;
                    ClearMonsterTable_0206efc4(monsterTable);
                    func_0206f200((int)monsterTable, (int)&battleScene->workAllocator_30_, (int)loadedFile, fileSize, (short)battleScene->resultMonsterId_58ca_);
                }
                backgroundLoader->RemoveTask(_ZZ21inline_ov023_021f4c04vE1s->loadTaskId_c_);
                _ZZ21inline_ov023_021f4c04vE1s->loadTaskId_c_ = -1;
                hasNoLoadTask = 0;
            }
            else
            {
                return battleScene->step_eac_;
            }
        }
        if (hasNoLoadTask && battleScene->resultMonsterId_58ca_ != 0 && FindMonsterData_0206f4f0((Struct_0206f01c_2*)monsterTable, (short)battleScene->resultMonsterId_58ca_) == NULL)
        {
            monsterTable = _ZZ21inline_ov023_021f4c04vE1s->monsterTable_10c_;
            if (FindMonsterData_0206f4f0((Struct_0206f01c_2*)monsterTable, (short)battleScene->resultMonsterId_58ca_) == NULL)
            {
#if defined(jpn)
                _ZZ21inline_ov023_021f4c04vE1s->loadTaskId_c_ = backgroundLoader->QueueLoadFile(data_ov023_021fd4ec, NULL);
#else
                _ZZ21inline_ov023_021f4c04vE1s->loadTaskId_c_ = backgroundLoader->QueueLoadFileInGP2(data_ov023_021fe230, data_ov023_021fe246, NULL);
#endif

                return battleScene->step_eac_;
            }
        }
        GameResources* gameResources = GetGameResources();
        void* battleManager = NULL;
        Struct_ov023_021eefd0_3* battleSetup = NULL;
        int scriptedBattleId = -1;
        if (gameResources != NULL)
            battleManager = gameResources->unknown_ptr_3718;
        if (battleManager != NULL)
            battleSetup = func_ov017_021b8478(battleManager);
#if defined(jpn)
        char var11[40];
        if (battleSetup != NULL)
            scriptedBattleId = battleSetup->scriptedBattleId_c_;
        __clear(var11, sizeof(var11));
        char text[80];
        switch (battleScene->unknown_5ab9_)
        {
        case 0:
        {
            void* var12 = FindMonsterData_0206f4f0((Struct_0206f01c_2*)monsterTable, (short)battleScene->resultMonsterId_58ca_);
            if (var12 != NULL)
                strcpy(var11, *(const char**)var12);
            sprintf(text, FindStringInList_02072a68((StringList_02072a68_2*)battleScene->resultStringList_5904_, 1), var11);
            break;
        }
        case 1:
        {
            void* var13 = FindMonsterData_0206f4f0((Struct_0206f01c_2*)monsterTable, (short)battleScene->resultMonsterId_58ca_);
            if (var13 != NULL)
                sprintf(var11, FindStringInList_02072a68((StringList_02072a68_2*)battleScene->resultStringList_5904_, 5), *(const char**)var13);
            sprintf(text, FindStringInList_02072a68((StringList_02072a68_2*)battleScene->resultStringList_5904_, 1), var11);
            break;
        }
        case 2:
        {
            if (scriptedBattleId == 0x36 || scriptedBattleId == 0x43 || scriptedBattleId == 0x50)
                strcpy(var11, data_ov023_021fd504);
            else
                strcpy(var11, FindStringInList_02072a68((StringList_02072a68_2*)battleScene->resultStringList_5904_, 4));
            sprintf(text, FindStringInList_02072a68((StringList_02072a68_2*)battleScene->resultStringList_5904_, 1), var11);
            break;
        }
        case 3:
        {
            void* var14 = FindMonsterData_0206f4f0((Struct_0206f01c_2*)monsterTable, (short)battleScene->resultMonsterId_58ca_);
            if (var14 != NULL)
                strcpy(var11, *(const char**)var14);
            sprintf(text, FindStringInList_02072a68((StringList_02072a68_2*)battleScene->resultStringList_5904_, 3), var11);
            break;
        }
        case 4:
        {
            void* var15 = FindMonsterData_0206f4f0((Struct_0206f01c_2*)monsterTable, (short)battleScene->resultMonsterId_58ca_);
            if (var15 != NULL)
                sprintf(var11, FindStringInList_02072a68((StringList_02072a68_2*)battleScene->resultStringList_5904_, 5), *(const char**)var15);
            sprintf(text, FindStringInList_02072a68((StringList_02072a68_2*)battleScene->resultStringList_5904_, 3), var11);
            break;
        }
        case 5:
        {
            strcpy(var11, FindStringInList_02072a68((StringList_02072a68_2*)battleScene->resultStringList_5904_, 4));
            sprintf(text, FindStringInList_02072a68((StringList_02072a68_2*)battleScene->resultStringList_5904_, 3), var11);
            break;
        }
        case 6:
        {
            void* var16 = FindMonsterData_0206f4f0((Struct_0206f01c_2*)monsterTable, (short)battleScene->resultMonsterId_58ca_);
            if (var16 != NULL)
                strcpy(var11, *(const char**)var16);
            sprintf(text, FindStringInList_02072a68((StringList_02072a68_2*)battleScene->resultStringList_5904_, 2), var11);
            break;
        }
        case 7:
        {
            void* var17 = FindMonsterData_0206f4f0((Struct_0206f01c_2*)monsterTable, (short)battleScene->resultMonsterId_58ca_);
            if (var17 != NULL)
                sprintf(var11, FindStringInList_02072a68((StringList_02072a68_2*)battleScene->resultStringList_5904_, 5), *(const char**)var17);
            sprintf(text, FindStringInList_02072a68((StringList_02072a68_2*)battleScene->resultStringList_5904_, 2), var11);
            break;
        }
        case 8:
        {
            strcpy(var11, FindStringInList_02072a68((StringList_02072a68_2*)battleScene->resultStringList_5904_, 4));
            sprintf(text, FindStringInList_02072a68((StringList_02072a68_2*)battleScene->resultStringList_5904_, 2), var11);
            break;
        }
        }

#else
        Struct_ov023_021eefd0_8 noun;
        if (battleSetup != NULL)
            scriptedBattleId = battleSetup->scriptedBattleId_c_;
        InitNoun_020e46c4(&noun);
        void* monsterData = FindMonsterData_0206f4f0((Struct_0206f01c_2*)monsterTable, (short)battleScene->resultMonsterId_58ca_);
        if (scriptedBattleId == 0x36 || scriptedBattleId == 0x43 || scriptedBattleId == 0x50)
            monsterData = FindMonsterData_0206f4f0((Struct_0206f01c_2*)monsterTable, 0x1fc);
        if (monsterData != NULL)
        {
            noun = func_ov023_021ed804(noun, monsterData);
            messageWindow->pEnemyTargetNoun_20_ = &noun;
            messageWindow->pTargetNoun_10_ = &noun;
        }
        char text[0x12c];
        switch (battleScene->resultMessageKind_58c9_)
        {
        case 0:
            sprintf(text, FindStringInList_02072a68((StringList_02072a68_2*)battleScene->resultStringList_5904_, 1));
            break;
        case 1:
            messageWindow->isTargetPlural_19d7_ = 1;
            sprintf(text, FindStringInList_02072a68((StringList_02072a68_2*)battleScene->resultStringList_5904_, 1));
            break;
        case 2:
            if (scriptedBattleId == 0x36 || scriptedBattleId == 0x43 || scriptedBattleId == 0x50)
                sprintf(text, FindStringInList_02072a68((StringList_02072a68_2*)battleScene->resultStringList_5904_, 1));
            else
                sprintf(text, FindStringInList_02072a68((StringList_02072a68_2*)battleScene->resultStringList_5904_, 0x32));
            break;
        case 3:
            sprintf(text, FindStringInList_02072a68((StringList_02072a68_2*)battleScene->resultStringList_5904_, 3));
            break;
        case 4:
            messageWindow->isTargetPlural_19d7_ = 1;
            sprintf(text, FindStringInList_02072a68((StringList_02072a68_2*)battleScene->resultStringList_5904_, 3));
            break;
        case 5:
            sprintf(text, FindStringInList_02072a68((StringList_02072a68_2*)battleScene->resultStringList_5904_, 0x34));
            break;
        case 6:
            sprintf(text, FindStringInList_02072a68((StringList_02072a68_2*)battleScene->resultStringList_5904_, 2));
            break;
        case 7:
            messageWindow->isTargetPlural_19d7_ = 1;
            sprintf(text, FindStringInList_02072a68((StringList_02072a68_2*)battleScene->resultStringList_5904_, 2));
            break;
        case 8:
            sprintf(text, FindStringInList_02072a68((StringList_02072a68_2*)battleScene->resultStringList_5904_, 0x33));
            break;
        }

#endif
        if (battleScene->pBattleSetup_2a0_->isLegacyMapBoss_25_ != 0)
            strcat(text, FindStringInList_02072a68((StringList_02072a68_2*)battleScene->resultStringList_5904_, 0x22));
        else if (phaseState->isNothingGained_10_ == 0)
            strcat(text, FindStringInList_02072a68((StringList_02072a68_2*)battleScene->resultStringList_5904_, 0x22));
#if defined(jpn)
        StartMessage_0204500c(messageWindow, text, 1);
#else
        StartMessage_0204500c(messageWindow, text, 1, 0xe3);
#endif

        messageWindow->hasTextSound_19b2_ = 0;
        messageWindow->isOpen_998_ = 1;
        if (battleScene->pBattle_29c_->entryCount_8e30_ > 0)
        {
            Struct_ov023_021eefd0 records;
            GetBattleRecords_020ac4c0(&records);
            AddBattleVictoryCount_020a0330((Struct_020a0330*)&records, 1);
            func_020a0110((Struct_020a0110*)records.unknown_68_, 1);
            SetBattleRecords_020ac494(&records);
        }
        if (!IsLocalWirelessGuest_0202c540(func_0202ae18()) || battleScene->pBattleSetup_2a0_->isLegacyMapBoss_25_ == 0)
            PlayJingle_0209c6d8(gMusicManager_02109bf4, 0x36);
        phaseState->state_0_++;
        if (battleScene->pBattleSetup_2a0_->isRegularMapBoss_24_ != 0 || battleScene->pBattleSetup_2a0_->isLegacyMapBoss_25_ != 0)
        {
            GrottoStruct* grotto = GameState::GetInstance()->GetGrottoStruct();
            battleScene->isMapBossBattle_6e38_ = 1;
            grotto->unknown_0[3] = 1;
            func_ov017_021cfc74(1);
        }
        ClearMonsterTable_0206efc4(_ZZ21inline_ov023_021f4c04vE1s->monsterTable_10c_);
    }
    else if (phaseState->state_0_ == 100)
    {
        battleScene->waitCount_6e4a_++;
        if (IsMessageDismissed_ov023_021f4fc8() || battleScene->waitCount_6e4a_ > 30)
        {
            ResetBattleEndPhaseState_ov023_021eefac((Struct_ov023_021eeaac_2*)phaseState);
            return 0x10;
        }
    }
    else if (phaseState->state_0_ == 1)
    {
        if (IsMessageDismissed_ov023_021f4fc8())
            phaseState->state_0_ = 2;
    }
    else if (phaseState->state_0_ == 2)
    {
        ResetBattleEndPhaseState_ov023_021eefac((Struct_ov023_021eeaac_2*)phaseState);
        void* wireless = func_0202ae18();
        Struct_ov023_021eefd0_2* zone = GetZone3D_02012fe4();
        DetailedTreasureMapData* treasureMap = zone->grotto_23ec_.GetDetailedData();
        if (battleScene->pBattleSetup_2a0_->isLegacyMapBoss_25_ != 0)
        {
            if (func_0201b588(zone->currentZoneID_0_))
            {
                Struct_ov023_021eefd0 records;
                GetBattleRecords_020ac4c0(&records);
                func_020a0388((Struct_020a0388*)&records, 1);
                if (treasureMap != NULL && treasureMap->mapType_ == 2 && treasureMap->legacy_.level_ > records.highestLegacyMapLevel_c_7_)
                    records.highestLegacyMapLevel_c_7_ = treasureMap->legacy_.level_;
                SetBattleRecords_020ac494(&records);
            }
            return 4;
        }
        if (battleScene->pBattleSetup_2a0_->isRegularMapBoss_24_ != 0)
        {
            DetailedTreasureMapData* clearedTreasureMap = GetZone3D_02012fe4()->grotto_23ec_.GetDetailedData();
            GameState* gameState = GameState::GetInstance();
            if (IsNotLocalWirelessGuest_0202c508(wireless))
            {
                void* baseStats = gameState->GetProtagonist()->baseStats_;
#if defined(jpn)

#else
                char clearedBy[0xa];
                __clear(clearedBy, sizeof(clearedBy));
                func_020426bc(baseStats, clearedBy, 1);
#endif

                clearedTreasureMap->discoveryState_ = 3;
                VectorizedMemset(clearedTreasureMap->clearedBy_, 0, sizeof(clearedTreasureMap->clearedBy_));
#if defined(jpn)
                VectorizedInvertedMemcpy(baseStats, clearedTreasureMap->clearedBy_, 10);
#else
                VectorizedInvertedMemcpy(clearedBy, clearedTreasureMap->clearedBy_, sizeof(clearedBy));
#endif

                func_020117cc((char*)gameState, clearedTreasureMap);
                func_02011744(gameState);
            }
            if (func_0201b588(zone->currentZoneID_0_))
            {
                Struct_ov023_021eefd0 records;
                GetBattleRecords_020ac4c0(&records);
                func_020a0388((Struct_020a0388*)&records, 1);
                if (treasureMap != NULL && treasureMap->mapType_ == 1 && treasureMap->regular_.level_ > records.unknown_c_0_)
                    records.unknown_c_0_ = treasureMap->regular_.level_;
                SetBattleRecords_020ac494(&records);
            }
        }
        return phaseState->isNothingGained_10_ ? 0xe : 6;
    }
    return battleScene->step_eac_;
}
