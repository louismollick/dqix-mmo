#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Filesystem/FileIO.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_ov023_021f2e6c {
    unsigned int questId_0_0_ : 9;
    unsigned int unknown_1_1_ : 5;
    unsigned int unknown_1_6_ : 1;
    unsigned int unknown_1_7_ : 1;
    unsigned int hasBattleScript_2_0_ : 1;
    unsigned int unknown_2_1_ : 15;
};
struct Struct_ov023_021f2e6c_3 {
    Struct_ov023_021f2e6c idAndFlags_0_;
    char unknown_4_[0xc];
};
struct Struct_ov023_021f2e6c_4 {
    unsigned char acceptedQuestCount_0_;
    char unknown_1_[3];
    Struct_ov023_021f2e6c_3 acceptedQuests_4_[1];
};
struct Struct_ov023_021f2e6c_5 {
    char unknown_0_[4];
    short questIds_4_[8];
    short questIdCount_14_;
};
struct Struct_ov023_021f2e6c_6 {
    char unknown_0_[0x6c];
    int messageId_6c_;
    int messageNumbers_70_[4];
    char unknown_80_[0x84 - 0x80];
    int monsterId_84_;
    int hasMonsterFadeOut_88_;
    int unknown_8c_;
};
struct Struct_ov023_021f2e6c_7 { int unknown_0_[3]; };
struct Struct_ov023_021f2e6c_8 { char* pSingularText_0_; char* pPluralText_4_; int unknown_8_; };
struct Struct_ov023_021f2e6c_9 { int unknown_0_[0x15]; };

extern "C" Struct_ov023_021f2e6c_4* GetQuestManager_02094d6c(void);
extern "C" unsigned char* GetMessageWindow_020421a0(void);
extern "C" void CloseAndRedrawTextWindows_ov023_021d8b6c(void* panel);
extern "C" void CloseResultPanel_ov023_021d8af8(void* resultPanel);
extern "C" void func_ov000_0215fa84(void* arg0, short* arg1, short* arg2, short* arg3);
struct QuestManager_0205faf4_7;
extern "C" void* FindAcceptedQuest_02096134(QuestManager_0205faf4_7*, int);
extern "C" void ClearMessageParams_02046380(unsigned char* window);
struct StringList_02072a68_2;
extern "C" char* FindStringInList_02072a68(StringList_02072a68_2*, int);
extern "C" void InitNoun_020e46c4(void* noun);
extern "C" unsigned char* GetEnemyByIndex_0200fea4(GameState* gameState, int index);
extern "C" Struct_ov023_021f2e6c_7 func_ov023_021ed804(Struct_ov023_021f2e6c_7 arg0, void* arg1);
extern "C" void func_ov023_021edf38(Struct_ov023_021f2e6c_7* arg0, const Struct_ov023_021f2e6c_7& arg1);
extern "C" void __clear(void* arg0, int arg1);
extern "C" void func_020dcf7c(int arg0, void* arg1);
extern "C" void PlayJingle_0209c6d8(void* manager, int jingleIndex);
#if !defined(jpn)
extern "C" void StartMessage_0204500c(void* window, char* text, int arg2, int arg3);
#endif
extern "C" void func_ov000_0215fa70(void* arg0, short arg1, short arg2, short arg3);
extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);
extern "C" int func_ov023_021ed92c(void);
struct Struct_ov023_021eeaac_2;
extern "C" void ResetBattleEndPhaseState_ov023_021eefac(Struct_ov023_021eeaac_2*);
struct Struct_020d784c;
extern "C" void func_020d784c(Struct_020d784c*);
extern "C" int IsMessageDismissed_ov023_021f4fc8(void);
struct Struct_02013fb4;
extern "C" void func_020d7870(void*, void*, Struct_02013fb4*, int, unsigned char);
struct ItemTable_020deb08;
extern "C" short GetItemTableSlotCount_020deb08(ItemTable_020deb08*);
extern "C" void ClearItemTable_020de868(void* itemTable);
extern "C" int LoadItemTableByCategories_020dea64(void* itemTable, void* allocator, void* fileData, int fileSize, void* categories, int categoryCount);
extern "C" int sprintf(char* arg0, const char* arg1, ...);
extern "C" void* memcpy(void* arg0, const void* arg1, unsigned int arg2);
extern "C" void ResetQuestBattleScript_0209e3dc(char*, int);
extern "C" void LoadQuestBattleScript_0209fd64(Struct_ov023_021f2e6c_6* script, SafeAllocator* allocator, void* scriptData, unsigned int scriptSize);
extern "C" void func_0209e46c(char*);
struct Struct_0209fe10;
extern "C" void QueueQuestBattleScriptEntry_0209fe10(Struct_0209fe10*, int);
struct Struct_0209fe18;
extern "C" void UpdateQuestBattleScript_0209fe18(Struct_0209fe18*);
struct Struct_020d794c;
extern "C" char* func_020d794c(Struct_020d794c*, int);
struct Struct_ov023_021f2e6c_2;
extern "C" int IsQuestBattleScriptIdle_ov023_021f3a8c(Struct_ov023_021f2e6c_2*);
struct MessageWindow_020465c0;
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0*, int, int);
extern "C" unsigned char* FindEnemyModel_ov000_02162d88(void* battleScene, unsigned short monsterId);
extern "C" void InitEnemy_02048614(unsigned char* enemy);
extern "C" void SetCombatantBattleState_02049c88(unsigned char* combatant, int battleState);
struct Struct_02048850;
struct Struct_02048850_2;
extern "C" void SetEnemyMonsterData_02048850(Struct_02048850*, Struct_02048850_2*);
extern "C" void CloneEnemyObject_02048588(unsigned char* sourceObject, unsigned char* clone);
struct Struct_02010604;
extern "C" int SetMotion_02033b88(Struct_02010604*, int);
extern "C" void SetCombatantOnBattlefield_02049f28(unsigned char* combatant);
extern "C" void* GetBattleCamera_ov000_02160f14(void* battleScene);
extern "C" void ResetBattleCamera_ov000_0216d370(void* camera, int resetRoll, int resetFieldOfView, int resetTurns);
extern "C" void SetBattleCameraAnchor_ov000_0216d530(void* camera, int objectIndex);
extern "C" void SetCameraTarget_0202e5c8(unsigned char*, int, int, int);
extern "C" void SetCameraOrbit_0202e5d8(void* camera, int angle, int height, int distance);
extern "C" void SetBattlingPartyMembersVisible_ov000_02163b90(void* arg0, int isVisible);
extern "C" void SetCombatantOffBattlefield_02049f3c(unsigned char* combatant);
extern "C" Struct_ov023_021f2e6c_9* func_0202ed64(void* arg0);
extern "C" void func_ov000_0216d2d0(void* arg0);
struct Struct_0202ed0c_2;
struct Struct_0202ed0c;
extern "C" void func_0202ed0c(Struct_0202ed0c_2*, Struct_0202ed0c*);

extern "C" int* _ZZ21inline_ov023_021f4c04vE1s;
extern char gMusicManager_02109bf4;
extern char gBattleQuestMessagePath_ov023_021fe2ca;
extern char gBattleQuestMessageFileName_ov023_021fe2e5;
extern const char* gItemDataPath_020f2a38;
extern const char* data_020f2a30;
extern char data_ov023_021fd862;
extern char gBattleQuestScriptPathFormat_ov023_021fe2f7;

#if defined(jpn)
extern char data_ov023_021fd54e[];
extern char data_ov023_021fd578[];
extern char gBattleQuestMessagePath_ov023_jpn_021fd5a2[];
struct Struct_0206f01c_2;
extern "C" void* FindMonsterData_0206f4f0(Struct_0206f01c_2*, int);
struct Struct_02046574_2;
extern "C" void SetMessageString_02046574(Struct_02046574_2*, int, char*);
extern "C" void func_020de968(int,char*);
extern "C" void StartMessage_0204500c(void*,char*,int);
extern "C" int func_020e052c(void*,void*,const char*,void*,short,unsigned char);
#endif
// USA: UpdateBattleEndQuestPhase_ov023_021f2e6c
extern "C" ARM int UpdateBattleEndQuestPhase_ov023_021f2e6c(char* battleScene) {
#if defined(jpn)
 enum {Enum_ov023_021f2e6c_21896=0x5778, Enum_ov023_021f2e6c_21904=0x5780, Enum_ov023_021f2e6c_21908=0x5784, Enum_ov023_021f2e6c_21948=0x57ac, Enum_ov023_021f2e6c_21900=0x577c, Enum_ov023_021f2e6c_668=0x218, Enum_ov023_021f2e6c_6578=0x17e2, Enum_ov023_021f2e6c_2456=0x868, Enum_ov023_021f2e6c_3756=0xe28, Enum_ov023_021f2e6c_21952=0x57b0, Enum_ov023_021f2e6c_552=0x2e4, Enum_ov023_021f2e6c_3784=0xe44, Enum_ov023_021f2e6c_21946=0x57aa, Enum_ov023_021f2e6c_21950=0x57ae, Enum_ov023_021f2e6c_21912=0x5788, Enum_ov023_021f2e6c_21944=0x57a8};
#else
 enum {Enum_ov023_021f2e6c_21896=0x5588, Enum_ov023_021f2e6c_21904=0x5590, Enum_ov023_021f2e6c_21908=0x5594, Enum_ov023_021f2e6c_21948=0x55bc, Enum_ov023_021f2e6c_21900=0x558c, Enum_ov023_021f2e6c_668=0x29c, Enum_ov023_021f2e6c_6578=0x19b2, Enum_ov023_021f2e6c_2456=0x998, Enum_ov023_021f2e6c_3756=0xeac, Enum_ov023_021f2e6c_21952=0x55c0, Enum_ov023_021f2e6c_552=0x228, Enum_ov023_021f2e6c_3784=0xec8, Enum_ov023_021f2e6c_21946=0x55ba, Enum_ov023_021f2e6c_21950=0x55be, Enum_ov023_021f2e6c_21912=0x5598, Enum_ov023_021f2e6c_21944=0x55b8};
#endif
    unsigned char* messageWindow;
    int* phaseState = _ZZ21inline_ov023_021f4c04vE1s;
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    Struct_ov023_021f2e6c_4* questManager = GetQuestManager_02094d6c();
    messageWindow = GetMessageWindow_020421a0();
    Struct_ov023_021f2e6c_3* acceptedQuests;
    int state = phaseState[0];
    if (state == 0) {
        if (*(void**)(battleScene + Enum_ov023_021f2e6c_21896) != 0) {
            CloseAndRedrawTextWindows_ov023_021d8b6c(*(void**)(battleScene + Enum_ov023_021f2e6c_21896));
            CloseResultPanel_ov023_021d8af8(*(void**)(battleScene + Enum_ov023_021f2e6c_21896));
            *(void**)(battleScene + Enum_ov023_021f2e6c_21896) = 0;
        }
        *(void**)(battleScene + Enum_ov023_021f2e6c_21904) = 0;
        *(void**)(battleScene + Enum_ov023_021f2e6c_21908) = 0;
        *(short*)(battleScene + Enum_ov023_021f2e6c_21948) = 0;
        *(short*)(battleScene + Enum_ov023_021f2e6c_21900) = -1;
        ((SafeAllocator*)(battleScene + 0x30))->Reset();
        if (*(short*)(*(char**)(battleScene + Enum_ov023_021f2e6c_668) + 0x8e4a) > 0) {
            short stealQuestId = 0;
            short stolenItemId = 0;
            short stealMonsterId = 0;
            func_ov000_0215fa84(*(void**)(battleScene + Enum_ov023_021f2e6c_668), &stealQuestId, &stealMonsterId, &stolenItemId);
            void* acceptedQuest = FindAcceptedQuest_02096134((QuestManager_0205faf4_7*)questManager, *(short*)(*(char**)(battleScene + Enum_ov023_021f2e6c_668) + 0x8e4a));
            if (stolenItemId != 0 && acceptedQuest != 0) {
                ClearMessageParams_02046380(messageWindow);
#if defined(jpn)
                char* var10 = data_ov023_021fd54e;
                if (stealQuestId == 0x12) var10 = data_ov023_021fd578;
                void* var11 = FindMonsterData_0206f4f0((Struct_0206f01c_2*)(*(char**)(battleScene + 0x21c) + 0x678), stealMonsterId);
                if (var11 != 0) SetMessageString_02046574((Struct_02046574_2*)messageWindow, 0, *(char**)var11);
                char var12[0x40];
                __clear(var12,0x40);
                func_020de968(stolenItemId,var12);
                SetMessageString_02046574((Struct_02046574_2*)messageWindow, 1, var12);
#else
                int stringId = 0x29;
                if (stealQuestId == 0x12) {
                    stringId = 0x2a;
                }
                char* text = FindStringInList_02072a68((StringList_02072a68_2*)(battleScene + 0x5904), stringId);
                Struct_ov023_021f2e6c_7 monsterNoun;
                InitNoun_020e46c4(&monsterNoun);
                GameState* gameState = GameState::GetInstance();
                for (int i = 0xc0; i <= 0xc7; i++) {
                    unsigned char* enemy = GetEnemyByIndex_0200fea4(gameState, i);
                    if (enemy != 0) {
                        void* monsterData = *(void**)(enemy + 0x144);
                        if (stealMonsterId == *(short*)((char*)monsterData + 8)) {
                            func_ov023_021edf38(&monsterNoun, func_ov023_021ed804(monsterNoun, monsterData));
                            *(Struct_ov023_021f2e6c_7**)(messageWindow + 0x20) = &monsterNoun;
                            break;
                        }
                    }
                }
                char singularText[0x80];
                char pluralText[0x80];
                Struct_ov023_021f2e6c_8 itemNoun;
                __clear(singularText, 0x80);
                __clear(pluralText, 0x80);
                InitNoun_020e46c4(&itemNoun);
                itemNoun.pSingularText_0_ = singularText;
                itemNoun.pPluralText_4_ = pluralText;
                func_020dcf7c(stolenItemId, &itemNoun);
                *(Struct_ov023_021f2e6c_8**)(messageWindow + 0x18) = &itemNoun;

#endif
                PlayJingle_0209c6d8(&gMusicManager_02109bf4, 0x3e);
#if defined(jpn)
                StartMessage_0204500c(messageWindow, var10, 1);
#else
                StartMessage_0204500c(messageWindow, text, 1, 0xe3);
#endif

                messageWindow[Enum_ov023_021f2e6c_6578] = 0;
                *(int*)(messageWindow + Enum_ov023_021f2e6c_2456) = 1;
                func_ov000_0215fa70(*(void**)(battleScene + Enum_ov023_021f2e6c_668), stealQuestId, 0, 0);
                phaseState[0] = 10;
                return *(int*)(battleScene + Enum_ov023_021f2e6c_3756);
            }
        }
        if (IsLocalWirelessGuest_0202c540(func_0202ae18()) != 0) {
            return 0xf;
        }
        if (func_ov023_021ed92c() != 0 && *(short*)(*(char**)(battleScene + Enum_ov023_021f2e6c_668) + 0x8e4a) == 0) {
            return 0xf;
        }
        int acceptedQuestCount = questManager->acceptedQuestCount_0_;
        Struct_ov023_021f2e6c_3* acceptedQuests = questManager->acceptedQuests_4_;
        int hasQuestToRun = 0;
        for (int i = 0; i < acceptedQuestCount; i++) {
            if (acceptedQuests[i].idAndFlags_0_.hasBattleScript_2_0_ && !acceptedQuests[i].idAndFlags_0_.unknown_1_7_) {
                hasQuestToRun = 1;
                break;
            }
        }
        if (hasQuestToRun == 0) {
            ResetBattleEndPhaseState_ov023_021eefac((Struct_ov023_021eeaac_2*)phaseState);
            return 0xf;
        }
        *(Struct_ov023_021f2e6c_5**)(battleScene + Enum_ov023_021f2e6c_21908) = (Struct_ov023_021f2e6c_5*)((SafeAllocator*)(battleScene + 0x30))->Allocate(0x18);
        *(Struct_ov023_021f2e6c_6**)(battleScene + Enum_ov023_021f2e6c_21904) = (Struct_ov023_021f2e6c_6*)((SafeAllocator*)(battleScene + 0x30))->Allocate(0x8a0);
        func_020d784c((Struct_020d784c*)(*(Struct_ov023_021f2e6c_5**)(battleScene + Enum_ov023_021f2e6c_21908)));
        *(SafeAllocator**)(battleScene + Enum_ov023_021f2e6c_21952) = (SafeAllocator*)((SafeAllocator*)(battleScene + 0x30))->Allocate(0x14);
        (*(SafeAllocator**)(battleScene + Enum_ov023_021f2e6c_21952))->CreateTypeA(((SafeAllocator*)(battleScene + 0x30))->Allocate(0xf000), 0xf000);
        FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
        ClearLoadedFontSets_02094b40(fontLoader);
        RequestSingleFontLoad_02094b30(fontLoader, 0x210, 1);
        phaseState[0] = 1;
    } else if (state == 10) {
        if (IsMessageDismissed_ov023_021f4fc8() != 0) {
            phaseState[0] = 0;
        }
    } else if (state == 11) {
#if defined(jpn)
        phaseState[2] = backgroundLoader->QueueLoadFile(gBattleQuestMessagePath_ov023_jpn_021fd5a2, 0);
#else
        phaseState[2] = backgroundLoader->QueueLoadFileInGP2(&gBattleQuestMessagePath_ov023_021fe2ca, &gBattleQuestMessageFileName_ov023_021fe2e5, 0);
#endif

        phaseState[0]++;
        return *(int*)(battleScene + Enum_ov023_021f2e6c_3756);
    } else if (state == 12) {
        if (backgroundLoader->GetTaskStatus(phaseState[2]) != 0) {
            unsigned int messageFileSize;
            void* messageFile;
            backgroundLoader->GetLoadedFileByID(phaseState[2], &messageFile, &messageFileSize);
            func_020d784c((Struct_020d784c*)(*(Struct_ov023_021f2e6c_5**)(battleScene + Enum_ov023_021f2e6c_21908)));
            int acceptedQuestCount;
            Struct_ov023_021f2e6c_3* acceptedQuests = questManager->acceptedQuests_4_;
            acceptedQuestCount = questManager->acceptedQuestCount_0_;
            for (int i = 0; i < acceptedQuestCount; i++) {
                if (acceptedQuests[i].idAndFlags_0_.hasBattleScript_2_0_ && !acceptedQuests[i].idAndFlags_0_.unknown_1_7_) {
                    int questId = acceptedQuests[i].idAndFlags_0_.questId_0_0_;
                    Struct_ov023_021f2e6c_5* messageList = *(Struct_ov023_021f2e6c_5**)(battleScene + Enum_ov023_021f2e6c_21908);
                    messageList->questIds_4_[messageList->questIdCount_14_++] = questId;
                }
            }
            func_020d7870(*(void**)(battleScene + Enum_ov023_021f2e6c_21908), battleScene + 0x30, (Struct_02013fb4*)messageFile, messageFileSize, 0);
            backgroundLoader->RemoveTask(phaseState[2]);
            phaseState[2] = -1;
            phaseState[0] = 4;
            *(short*)(battleScene + Enum_ov023_021f2e6c_21948) = 1;
        }
    } else if (state == 1) {
        if (UpdateFontLoad_02094b4c(GetFontLoader_02094a00()) != 0) {
            char* var35;
#if defined(jpn)
            char* var36 = battleScene + 0x3ec;
#else
            char* var37 = battleScene + 0x830;
#endif

#if defined(jpn)
            if (GetItemTableSlotCount_020deb08((ItemTable_020deb08*)(var36 + 0x3400)) <= 0) {
#else
            if (GetItemTableSlotCount_020deb08((ItemTable_020deb08*)(var37 + 0x3000)) <= 0) {
#endif

#if defined(jpn)
                ClearItemTable_020de868(var36 + 0x3400);
#else
                ClearItemTable_020de868(var37 + 0x3000);
#endif

                var35 = battleScene + Enum_ov023_021f2e6c_552;
                ((SafeAllocator*)(var35 + 0x5000))->Reset();
#if defined(jpn)
                func_020e052c(var36 + 0x3400, var35 + 0x5000, gItemDataPath_020f2a38, &data_ov023_021fd862, 3, 1);
#else
                BackgroundLoader::AddLockGlobal();
                unsigned int fileSize;
                void* fileData = ExtractFileFromGP2((const char*)(gItemDataPath_020f2a38), (const char*)(data_020f2a30), (unsigned int*)(&fileSize));
                if (fileData != 0) {
                    LoadItemTableByCategories_020dea64(var37 + 0x3000, var35 + 0x5000, fileData, fileSize, &data_ov023_021fd862, 3);

                }
                BackgroundLoader::RemoveLockGlobal();
#endif

            }
            phaseState[0] = 2;
        }
    } else if (state == 2) {
        acceptedQuests = questManager->acceptedQuests_4_;
        int acceptedQuestCount = questManager->acceptedQuestCount_0_;
        int isFound = 0;
        for (short i = *(short*)(battleScene + Enum_ov023_021f2e6c_21900) + 1; i < acceptedQuestCount; i++) {
            if (IsLocalWirelessGuest_0202c540(func_0202ae18()) != 0 || func_ov023_021ed92c() != 0) {
                if (*(short*)(*(char**)(battleScene + Enum_ov023_021f2e6c_668) + 0x8e4a) != acceptedQuests[i].idAndFlags_0_.questId_0_0_) {
                    continue;
                }
            }
            if (acceptedQuests[i].idAndFlags_0_.hasBattleScript_2_0_ && !acceptedQuests[i].idAndFlags_0_.unknown_1_7_) {
                *(short*)(battleScene + Enum_ov023_021f2e6c_21900) = i;
                isFound = 1;
                break;
            }
        }
        if (isFound == 0) {
            ResetBattleEndPhaseState_ov023_021eefac((Struct_ov023_021eeaac_2*)phaseState);
            return 0xf;
        }
        char filename[0x40];
        sprintf(filename, &gBattleQuestScriptPathFormat_ov023_021fe2f7, acceptedQuests[*(short*)(battleScene + Enum_ov023_021f2e6c_21900)].idAndFlags_0_.questId_0_0_ / 50 + 1);
        phaseState[1] = backgroundLoader->QueueLoadFile(filename, 0);
        phaseState[0] = 3;
    } else if (state == 3) {
        if (backgroundLoader->GetTaskStatus(phaseState[1]) != 0) {
            unsigned int scriptSize;
            void* scriptFile = 0;
            backgroundLoader->GetLoadedFileByID(phaseState[1], &scriptFile, &scriptSize);
            if (scriptFile == 0) {
                ResetBattleEndPhaseState_ov023_021eefac((Struct_ov023_021eeaac_2*)phaseState);
                return 0xf;
            }
            void* scriptData;
            acceptedQuests = questManager->acceptedQuests_4_;
            (*(SafeAllocator**)(battleScene + Enum_ov023_021f2e6c_21952))->Reset();
            scriptData = (*(SafeAllocator**)(battleScene + Enum_ov023_021f2e6c_21952))->Allocate(scriptSize);
            memcpy(scriptData, scriptFile, scriptSize);
            backgroundLoader->RemoveTask(phaseState[1]);
            phaseState[1] = -1;
            ResetQuestBattleScript_0209e3dc((char*)(*(Struct_ov023_021f2e6c_6**)(battleScene + Enum_ov023_021f2e6c_21904)), (int)(*(void**)(battleScene + Enum_ov023_021f2e6c_668)));
            LoadQuestBattleScript_0209fd64(*(Struct_ov023_021f2e6c_6**)(battleScene + Enum_ov023_021f2e6c_21904), *(SafeAllocator**)(battleScene + Enum_ov023_021f2e6c_21952), scriptData, scriptSize);
            func_0209e46c((char*)(*(Struct_ov023_021f2e6c_6**)(battleScene + Enum_ov023_021f2e6c_21904)));
            QueueQuestBattleScriptEntry_0209fe10((Struct_0209fe10*)(*(Struct_ov023_021f2e6c_6**)(battleScene + Enum_ov023_021f2e6c_21904)), acceptedQuests[*(short*)(battleScene + Enum_ov023_021f2e6c_21900)].idAndFlags_0_.questId_0_0_);
            phaseState[0] = 4;
        }
    } else if (state == 4) {
        if (*(short*)(battleScene + Enum_ov023_021f2e6c_21948) == 1) {
            *(short*)(battleScene + Enum_ov023_021f2e6c_21948) = 2;
        } else {
            UpdateQuestBattleScript_0209fe18((Struct_0209fe18*)(*(Struct_ov023_021f2e6c_6**)(battleScene + Enum_ov023_021f2e6c_21904)));
        }
        char* messageText = 0;
        int messageId = (*(Struct_ov023_021f2e6c_6**)(battleScene + Enum_ov023_021f2e6c_21904))->messageId_6c_;
        if (messageId > 0) {
            if (*(short*)(battleScene + Enum_ov023_021f2e6c_21948) == 2) {
                messageText = func_020d794c((Struct_020d794c*)(*(Struct_ov023_021f2e6c_5**)(battleScene + Enum_ov023_021f2e6c_21908)), (short)messageId);
            } else {
                phaseState[0] = 11;
                return *(int*)(battleScene + Enum_ov023_021f2e6c_3756);
            }
        }
        if (IsQuestBattleScriptIdle_ov023_021f3a8c((Struct_ov023_021f2e6c_2*)(*(Struct_ov023_021f2e6c_6**)(battleScene + Enum_ov023_021f2e6c_21904))) != 0 || messageText != 0) {
            Struct_ov023_021f2e6c_3* acceptedQuests = questManager->acceptedQuests_4_;
            if (IsQuestBattleScriptIdle_ov023_021f3a8c((Struct_ov023_021f2e6c_2*)(*(Struct_ov023_021f2e6c_6**)(battleScene + Enum_ov023_021f2e6c_21904))) != 0) {
                if (acceptedQuests[*(short*)(battleScene + Enum_ov023_021f2e6c_21900)].idAndFlags_0_.unknown_1_6_) {
                    acceptedQuests[*(short*)(battleScene + Enum_ov023_021f2e6c_21900)].idAndFlags_0_.unknown_1_7_ = 1;
                }
            }
            if (messageText != 0) {
                ClearMessageParams_02046380(messageWindow);
                for (int i = 0; i < 4; i++) {
                    SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, i, (*(Struct_ov023_021f2e6c_6**)(battleScene + Enum_ov023_021f2e6c_21904))->messageNumbers_70_[i]);
                }
#if defined(jpn)
                StartMessage_0204500c(messageWindow, func_020d794c((Struct_020d794c*)(*(Struct_ov023_021f2e6c_5**)(battleScene + Enum_ov023_021f2e6c_21908)), (short)(*(Struct_ov023_021f2e6c_6**)(battleScene + Enum_ov023_021f2e6c_21904))->messageId_6c_), 1);
#else
                StartMessage_0204500c(messageWindow, func_020d794c((Struct_020d794c*)(*(Struct_ov023_021f2e6c_5**)(battleScene + Enum_ov023_021f2e6c_21908)), (short)(*(Struct_ov023_021f2e6c_6**)(battleScene + Enum_ov023_021f2e6c_21904))->messageId_6c_), 1, 0xe3);
#endif

                messageWindow[Enum_ov023_021f2e6c_6578] = 0;
                *(int*)(messageWindow + Enum_ov023_021f2e6c_2456) = 1;
                int monsterId = (*(Struct_ov023_021f2e6c_6**)(battleScene + Enum_ov023_021f2e6c_21904))->monsterId_84_;
                if (monsterId > 0) {
                    unsigned char* sourceObject = FindEnemyModel_ov000_02162d88(battleScene, monsterId);
                    if (sourceObject != 0) {
                        GameState* gameState = GameState::GetInstance();
                        int objectIndex = 0xc0;
                        for (int i = 0xc0; i <= 0xc7; i++) {
                            unsigned char* enemy = GetEnemyByIndex_0200fea4(gameState, i);
                            if (enemy != 0 && *(int*)(enemy + 0x138) != 0) {
                                objectIndex = i;
                                break;
                            }
                        }
                        unsigned char* shownEnemy = GetEnemyByIndex_0200fea4(gameState, objectIndex);
                        int currentStats = *(int*)(shownEnemy + 0x138);
                        if (shownEnemy != 0 && currentStats != 0) {
                            int battleState = *(int*)(shownEnemy + 0x13c);
                            int previousMonsterData = *(int*)(shownEnemy + 0x144);
                            InitEnemy_02048614(shownEnemy);
                            *(short*)(shownEnemy + 4) = objectIndex;
                            SetCombatantBattleState_02049c88(shownEnemy, battleState);
                            SetEnemyMonsterData_02048850((Struct_02048850*)shownEnemy, (Struct_02048850_2*)previousMonsterData);
                            CloneEnemyObject_02048588(sourceObject, shownEnemy);
                            *(int*)(shownEnemy + 0x138) = currentStats;
                            ((Object3D*)shownEnemy)->SetField06(*(unsigned short*)(battleScene + Enum_ov023_021f2e6c_3784));
                            SetMotion_02033b88((Struct_02010604*)shownEnemy, 0);
                            shownEnemy[0xc2] |= 0x20;
                            ((Object3D*)shownEnemy)->SetInheritedAlpha(0x1f);
                            ((Object3D*)shownEnemy)->MakeVisible();
                            SetCombatantOnBattlefield_02049f28(shownEnemy);
                            void* camera = GetBattleCamera_ov000_02160f14(battleScene);
                            ResetBattleCamera_ov000_0216d370(camera, 1, 1, 1);
                            SetBattleCameraAnchor_ov000_0216d530(camera, objectIndex);
                            int enemyHeight = ((Object3D*)shownEnemy)->GetHeight();
                            int y = (int)(((long long)enemyHeight * 0x4cc + 0x800) >> 12);
                            if (y < 0) {
                                y = 0;
                            }
                            SetCameraTarget_0202e5c8((unsigned char*)camera, 0, y, 0);
                            int extraDistance = (int)(((long long)enemyHeight * 0x2333 + 0x800) >> 12);
                            int height = y + 0x800;
                            if (height < 0) {
                                height = 0;
                            }
                            SetCameraOrbit_0202e5d8(camera, 0, height, extraDistance + 0x4000);
                            SetBattlingPartyMembersVisible_ov000_02163b90(battleScene, 0);
                            *(short*)(battleScene + Enum_ov023_021f2e6c_21946) = objectIndex;
                        }
                    }
                }
                phaseState[0]++;
            } else {
                phaseState[0] = 6;
            }
        }
    } else if (state == 5) {
        int isFinished = 0;
        if (IsMessageDismissed_ov023_021f4fc8() != 0 || *(unsigned char*)(battleScene + Enum_ov023_021f2e6c_21950) != 0) {
            Struct_ov023_021f2e6c_6* script = *(Struct_ov023_021f2e6c_6**)(battleScene + Enum_ov023_021f2e6c_21904);
            if (script->monsterId_84_ > 0 && *(short*)(battleScene + Enum_ov023_021f2e6c_21946) > 0) {
                if (script->hasMonsterFadeOut_88_ != 0) {
                    GameState* gameState = GameState::GetInstance();
                    unsigned char* shownEnemy = (unsigned char*)gameState->GetGameObjectByIndex(*(short*)(battleScene + Enum_ov023_021f2e6c_21946));
                    if (shownEnemy != 0) {
                        int alpha = ((Object3D*)shownEnemy)->GetInheritedAlpha();
                        if (*(unsigned char*)(battleScene + Enum_ov023_021f2e6c_21950) == 0 && alpha == 0x1f) {
                            ((Object3D*)shownEnemy)->TransitionInheritedAlpha(0, 500);
                            *(unsigned char*)(battleScene + Enum_ov023_021f2e6c_21950) = 1;
                        }
                        if (alpha <= 0) {
                            ((Object3D*)shownEnemy)->MakeHidden();
                            SetCombatantOffBattlefield_02049f3c(shownEnemy);
                            *(unsigned char*)(battleScene + Enum_ov023_021f2e6c_21950) = 0;
                            void* camera = GetBattleCamera_ov000_02160f14(battleScene);
                            Struct_ov023_021f2e6c_9 savedCamera = *func_0202ed64(camera);
                            func_ov000_0216d2d0(camera);
                            func_0202ed0c((Struct_0202ed0c_2*)camera, (Struct_0202ed0c*)&savedCamera);
                            InitEnemy_02048614(shownEnemy);
                            *(short*)(battleScene + Enum_ov023_021f2e6c_21946) = 0;
                            isFinished = 1;
                        }
                    }
                }
            } else {
                isFinished = 1;
            }
        }
        if (isFinished != 0) {
            if (IsQuestBattleScriptIdle_ov023_021f3a8c((Struct_ov023_021f2e6c_2*)(*(Struct_ov023_021f2e6c_6**)(battleScene + Enum_ov023_021f2e6c_21904))) != 0) {
                phaseState[0]++;
            } else {
                (*(Struct_ov023_021f2e6c_6**)(battleScene + Enum_ov023_021f2e6c_21904))->messageId_6c_ = -1;
                (*(Struct_ov023_021f2e6c_6**)(battleScene + Enum_ov023_021f2e6c_21904))->monsterId_84_ = 0;
                phaseState[0] = 4;
            }
        }
    } else if (state == 6) {
        int var73 = (*(Struct_ov023_021f2e6c_6**)(battleScene + Enum_ov023_021f2e6c_21904))->unknown_8c_;
        if (var73 != 0) {
            *(int*)(battleScene + Enum_ov023_021f2e6c_21912 + *(short*)(battleScene + Enum_ov023_021f2e6c_21944) * 4) = var73;
            (*(short*)(battleScene + Enum_ov023_021f2e6c_21944))++;
        }
        phaseState[0] = 2;
    }
    return *(int*)(battleScene + Enum_ov023_021f2e6c_3756);
}
