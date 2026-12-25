#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Grotto/Main/ActiveGrottoClass.h"
#include "Resource/GameResources.h"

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
#include "std_library_functions.h"
extern const char data_020f1438[];
#endif

struct Struct_0208fa8c { unsigned short zoneId_0_; unsigned short previousZoneId_2_; };
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
struct QuestManager_0205faf4_7;
struct Struct_0205faf4_8 { unsigned int unknown_0_0_:14, unknown_1_6_:1; };
struct Struct_0208fc30 { char unknown_0_[8]; unsigned short eventId_8_; };

extern "C" Struct_0208fa8c* GetZone3D_02012fe4();
extern "C" int* func_0202ae18();
extern "C" unsigned char* func_0205ec34();
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" void ResetEventTask_ov017_021baedc(void* node, int isRestart);
extern "C" struct QuestManager_0205faf4_7* GetQuestManager_02094d6c();
extern "C" struct Struct_0205faf4_8* FindAcceptedQuest_02096134(struct QuestManager_0205faf4_7*, int);
extern "C" void AppendToQueue_020469b4(struct Queue_0201bdac_2*, struct QueueNode_0201bdac*);
extern "C" int func_0206dfb0(int, unsigned char*, int);
extern "C" void SetFlag_0206df6c(void*, unsigned char*, int, int);
extern "C" void ResetGrottoPopupTask_ov017_021beba4(char*);
extern "C" int func_0201b588(int);
extern "C" void* GetZoneEntry_0200fd0c(GameState* gameState);

// JPN: func_02090544
// USA: QueueGrottoEntryTask_0208fc30
extern "C" ARM void QueueGrottoEntryTask_0208fc30(ActiveGrottoClass* activeGrotto) {
#if defined(jpn)
    unsigned char* flagManager;
    GameResources* gameResources;
    bool isEventQueued;
    int* wireless;
    const char* dreamCharacter;
    int previousZoneId;
    struct Queue_0201bdac_2* taskQueue;
    int currentZoneId;
    void* eventTask;
#else
    int* wireless;
    unsigned char* flagManager;
    GameResources* gameResources;
    GrottoStruct* grotto;
    int currentZoneId;
    int previousZoneId;
    struct Queue_0201bdac_2* taskQueue;
#endif
    Struct_0208fa8c* zone = GetZone3D_02012fe4();
    currentZoneId = zone->zoneId_0_;
    previousZoneId = zone->previousZoneId_2_;
    wireless = func_0202ae18();
    flagManager = func_0205ec34();
    GameState* gameState = GameState::GetInstance();
    GetZoneEntry_0200fd0c(gameState);
    gameResources = GetGameResources();
    taskQueue = (struct Queue_0201bdac_2*)gameResources->unknown_ptr_array_36fc[0];
#if !defined(jpn)
    grotto = gameState->GetGrottoStruct();
#endif

    if (func_0201b588(currentZoneId) && !func_0201b588(previousZoneId) &&
        (previousZoneId < 0x7530 || previousZoneId > 0x9c3f)) {
#if defined(jpn)
        isEventQueued = false;
#else
        void* eventTask;
        bool isEventQueued = false;
#endif
        if (IsNotLocalWirelessGuest_0202c508(wireless)) {
            eventTask = gameResources->unknown_ptr_array_371c[6];
            ResetEventTask_ov017_021baedc(eventTask, 1);
            struct QuestManager_0205faf4_7* questManager = GetQuestManager_02094d6c();
#if defined(jpn)
            dreamCharacter = "\x96\xb2";
            const char* popupName = activeGrotto->GetPopupName();
            if (strstr(popupName, dreamCharacter) != NULL &&
#else
            if (*(unsigned short*)grotto->unk_a == 6 &&
#endif
                func_0206dfb0((int)flagManager, flagManager + 0x8c, 0x12) &&
                !func_0206dfb0((int)flagManager, flagManager + 0x8c, 0x2d) &&
                !FindAcceptedQuest_02096134(questManager, 0xae)->unknown_1_6_) {
                ((struct Struct_0208fc30*)eventTask)->eventId_8_ = 0x5105;
                AppendToQueue_020469b4(taskQueue, (struct QueueNode_0201bdac*)eventTask);
                isEventQueued = true;
                SetFlag_0206df6c(flagManager, flagManager + 0x8c, 0x2d, 1);
            } else if (activeGrotto->GetActiveGrottoEnviron() == 2 &&
                       func_0206dfb0((int)flagManager, flagManager + 0x8c, 0x13) &&
                       !func_0206dfb0((int)flagManager, flagManager + 0x8c, 0x2e) &&
                       !FindAcceptedQuest_02096134(questManager, 0xc1)->unknown_1_6_) {
                ((struct Struct_0208fc30*)eventTask)->eventId_8_ = 0x51c3;
                AppendToQueue_020469b4(taskQueue, (struct QueueNode_0201bdac*)eventTask);
                isEventQueued = true;
                SetFlag_0206df6c(flagManager, flagManager + 0x8c, 0x2e, 1);
            }
        }
        if (!isEventQueued && (unsigned char)activeGrotto->unknown_260_[0] == 0) {
            void* entryPopupTask = gameResources->unknown_ptr_array_3afc[28];
            ResetGrottoPopupTask_ov017_021beba4((char*)entryPopupTask);
            AppendToQueue_020469b4(taskQueue, (struct QueueNode_0201bdac*)entryPopupTask);
        }
    } else {
        if ((unsigned char)activeGrotto->unknown_260_[1] != 0) {
            void* requestedPopupTask = gameResources->unknown_ptr_array_3afc[28];
            ResetGrottoPopupTask_ov017_021beba4((char*)requestedPopupTask);
            AppendToQueue_020469b4(taskQueue, (struct QueueNode_0201bdac*)requestedPopupTask);
            activeGrotto->unknown_260_[1] = 0;
        }
    }
}
