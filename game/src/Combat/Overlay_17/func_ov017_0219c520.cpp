#include <globaldefs.h>
#include "NitroSDK/OverlayId.h"
#include "Resource/GameResources.h"

struct MenuTask_0206f81c_2;
struct Struct_0206f81c_5;
struct Struct_0206f81c_3;
struct Struct_0206f81c_4;
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
struct SafeAllocator;

extern "C" void ResetMenuTask_ov017_021b2174(unsigned char* node);
extern "C" void SetMenuTaskFileName_ov017_021b2ba0(MenuTask_0206f81c_2* menuTask, char* fileName);
extern "C" void SetMenuTaskSetupFunction_ov017_021b2bd0(void* menuTask, int setupFunction, int overlayId);
extern "C" void SetMenuTaskFadeOutSkipped_ov017_021b2bf4(Struct_0206f81c_3* menuTask, unsigned int isFadeOutSkipped);
extern "C" void SetMenuTaskFieldHideSkipped_ov017_021b2c0c(Struct_0206f81c_4* menuTask, unsigned int isFieldHideSkipped);
extern "C" void SetMenuTaskScreenResetOnClose_ov017_021b2bdc(Struct_0206f81c_5* menuTask, unsigned int isScreenReset);
extern "C" void AppendToQueue_020469b4(Queue_0201bdac_2* queue, QueueNode_0201bdac* node);
extern "C" void func_ov004_021689d8(SafeAllocator* arg0, void* arg1);
extern char data_ov017_021d75d0;

// USA: QueueRealmOfTheMightyMenuTask_ov017_0219c520
extern "C" ARM void QueueRealmOfTheMightyMenuTask_ov017_0219c520() {
#if defined(jpn)
 enum {Enum_ov017_0219c520_15180=0x392c, Enum_ov017_0219c520_14076=0x34ec};
#else
 enum {Enum_ov017_0219c520_15180=0x3b4c, Enum_ov017_0219c520_14076=0x36fc};
#endif
    void* gameResources = GetGameResources();
    Queue_0201bdac_2* queue;
    unsigned char* menuTask = *(unsigned char**)((char*)gameResources + Enum_ov017_0219c520_15180);
    queue = *(Queue_0201bdac_2**)((char*)gameResources + Enum_ov017_0219c520_14076);
    ResetMenuTask_ov017_021b2174(menuTask);
    SetMenuTaskFileName_ov017_021b2ba0((MenuTask_0206f81c_2*)menuTask, &data_ov017_021d75d0);
    SetMenuTaskSetupFunction_ov017_021b2bd0(menuTask, (int)func_ov004_021689d8, OVERLAY_ID(4));
    SetMenuTaskFadeOutSkipped_ov017_021b2bf4((Struct_0206f81c_3*)menuTask, 1);
    SetMenuTaskFieldHideSkipped_ov017_021b2c0c((Struct_0206f81c_4*)menuTask, 1);
    SetMenuTaskScreenResetOnClose_ov017_021b2bdc((Struct_0206f81c_5*)menuTask, 0);
    AppendToQueue_020469b4(queue, (QueueNode_0201bdac*)menuTask);
}
