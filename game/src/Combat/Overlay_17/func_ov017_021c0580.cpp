#include <globaldefs.h>
#include "NitroSDK/OverlayId.h"
#include "Resource/GameResources.h"

struct Struct_ov017_021c0580;
struct MenuTask_0206f81c_2;
struct Struct_0206f81c_5;
struct Queue_020469f8;
struct QueueNode_020469f8_2;

extern "C" void ResetBattleRecordsTask_ov017_021c0820(Struct_ov017_021c0580* recordsMenu);
extern "C" void ResetMenuTask_ov017_021b2174(unsigned char* node);
extern "C" void SetMenuTaskFileName_ov017_021b2ba0(MenuTask_0206f81c_2* menuTask, char* fileName);
extern "C" void SetMenuTaskSetupFunction_ov017_021b2bd0(void* menuTask, int setupFunction, int overlayId);
extern "C" void SetMenuTaskScreenResetOnClose_ov017_021b2bdc(Struct_0206f81c_5* menuTask, unsigned int isScreenReset);
extern "C" void PrependToQueue_020469f8(Queue_020469f8* queue, QueueNode_020469f8_2* node);

// USA: OpenBattleRecordsList_ov017_021c0580
extern "C" ARM void OpenBattleRecordsList_ov017_021c0580(Struct_ov017_021c0580* recordsMenu, int listId, char* fileName, int setupFunction) {
#if defined(jpn)
 enum {Enum_ov017_021c0580_15180=0x392c, Enum_ov017_021c0580_14076=0x34ec};
#else
 enum {Enum_ov017_021c0580_15180=0x3b4c, Enum_ov017_021c0580_14076=0x36fc};
#endif
    void* resources = GetGameResources();
    Queue_020469f8* queue;
    unsigned char* menuTask = *(unsigned char**)((char*)resources + Enum_ov017_021c0580_15180);
    queue = *(Queue_020469f8**)((char*)resources + Enum_ov017_021c0580_14076);
    ResetBattleRecordsTask_ov017_021c0820(recordsMenu);
    *(unsigned char*)((char*)recordsMenu + 0x24) = listId;
    ResetMenuTask_ov017_021b2174(menuTask);
    SetMenuTaskFileName_ov017_021b2ba0((MenuTask_0206f81c_2*)menuTask, fileName);
    SetMenuTaskSetupFunction_ov017_021b2bd0(menuTask, setupFunction, OVERLAY_ID(4));
    SetMenuTaskScreenResetOnClose_ov017_021b2bdc((Struct_0206f81c_5*)menuTask, 0);
    PrependToQueue_020469f8(queue, (QueueNode_020469f8_2*)menuTask);
}
