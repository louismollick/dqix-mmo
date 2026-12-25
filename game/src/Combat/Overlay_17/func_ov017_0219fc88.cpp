#if defined(jpn)
enum { Enum_ov017_0219fc88_1788 = 0x4ec, Enum_ov017_0219fc88_1844 = 0x524, Enum_ov017_0219fc88_1744 = 0x4c0, Enum_ov017_0219fc88_266 = 0x106 };
#else
enum { Enum_ov017_0219fc88_1788 = 0x6fc, Enum_ov017_0219fc88_1844 = 0x734, Enum_ov017_0219fc88_1744 = 0x6d0, Enum_ov017_0219fc88_266 = 0x10a };
#endif

#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif


extern "C" void* GetZone3D_02012fe4(void);
extern "C" void* GetZoneEntry_0200fd0c(GameState* gameState);

struct Struct_02071488 {
    char unknown_0_[0x46];
    short doneFlagOffset_46_;
    char unknown_48_[0x68 - 0x48];
};
extern "C" struct Struct_02071488* LoadEventRecord_02071574(unsigned int eventId, struct Struct_02071488* eventRecord);

extern "C" void* func_0205ec34(void);
extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);

extern "C" void ResetEventTask_ov017_021baedc(void* node, int isRestart);

struct Struct_020213fc;
extern "C" void SetSubScreenFadeInHeld_020213fc(struct Struct_020213fc* subScreenDisplay, int isHeld);

struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
extern "C" void AppendToQueue_020469b4(struct Queue_0201bdac_2* queue, struct QueueNode_0201bdac* node);

extern "C" void func_ov017_021bd398(void* arg0);

extern "C" int RunZoneEnterTrigger_020649f4(void* flagManager, void* triggerResult);
extern "C" void RunDeferredTriggerActions_0206f81c(void* triggerResult);

struct Struct_ov017_0219fc88 {
    char unknown_0_[2];
    unsigned char isQueued_2_;
    unsigned char isRunning_3_;
    char unknown_4_[8 - 4];
    unsigned short eventId_8_;
    char unknown_a_[Enum_ov017_0219fc88_266 - 0xa];
    unsigned char unknown_10a_;
};

struct Struct_ov017_0219fc88_2 {
    char unknown_0_[0xc];
    int zoneId_c_;
    char unknown_10_[0x34 - 0x10];
};

// USA: StartZoneEntryEvent_ov017_0219fc88
extern "C" ARM int StartZoneEntryEvent_ov017_0219fc88(void* task, int eventId) {
    GameState* gameState = GameState::GetInstance();
    unsigned short* zone = (unsigned short*)GetZone3D_02012fe4();
    void* zoneEntry;
    int isEventStarted;
    void* gameResources = GetGameResources();
    struct Queue_0201bdac_2* taskQueue = *(struct Queue_0201bdac_2**)((char*)gameResources + 0x3000 + Enum_ov017_0219fc88_1788);
    zoneEntry = GetZoneEntry_0200fd0c(gameState);

    struct Struct_02071488 eventEntry;
    isEventStarted = 0;

    if (LoadEventRecord_02071574((unsigned short)eventId, &eventEntry) != NULL) {
        void* flagManager = func_0205ec34();
        if (func_0206dfb0((int)flagManager, (unsigned char*)flagManager + 0x8c, eventEntry.doneFlagOffset_46_ + 0x38e) == 0) {
            struct Struct_ov017_0219fc88* eventTask = *(struct Struct_ov017_0219fc88**)((char*)gameResources + 0x3000 + Enum_ov017_0219fc88_1844);

            if (eventTask->isQueued_2_ != 0) {
                eventTask->eventId_8_ = eventId;
            } else if (eventTask->isRunning_3_ == 0) {
                ResetEventTask_ov017_021baedc(eventTask, 1);
                eventTask->eventId_8_ = eventId;
                SetSubScreenFadeInHeld_020213fc(*(struct Struct_020213fc**)((char*)gameResources + 0x3000 + Enum_ov017_0219fc88_1744), 1);
                AppendToQueue_020469b4(taskQueue, (struct QueueNode_0201bdac*)eventTask);
            }

            func_ov017_021bd398(eventTask);

            if (*((unsigned char*)zoneEntry + 0xd) != 0) eventTask->unknown_10a_ = 1;
            isEventStarted = 1;
        }
    }

    if (!isEventStarted) {
        void* triggerFlagManager = func_0205ec34();
        struct Struct_ov017_0219fc88_2 triggerResult;
        triggerResult.zoneId_c_ = *zone;
        if (RunZoneEnterTrigger_020649f4(triggerFlagManager, &triggerResult)) {
            RunDeferredTriggerActions_0206f81c(&triggerResult);
        }
    }

    return isEventStarted;
}
