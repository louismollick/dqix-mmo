#include <globaldefs.h>
#include "NitroSDK/Interrupts.h"

extern "C" int IsMultibootChildId_ov027_021d9de8(int childId);
extern void* gMultibootParent_ov027_021e33ec;

// USA: SetMultibootChildCommand_ov027_021d8b40
#pragma optimize_for_size off
extern "C" ARM int SetMultibootChildCommand_ov027_021d8b40(int childId, int commandKind) {
    int command, requiredState;
    int priorState = DisableIRQInterrupts();
    switch (commandKind) {
    case 0: requiredState = 0xa; command = 4; break;
    case 1: requiredState = 0xa; command = 3; break;
    case 2: requiredState = 0xe; command = 2; break;
    case 3: requiredState = 0x7; command = 5; break;
    default:
        SetIRQInterruptState(priorState);
        return 0;
    }

    if (gMultibootParent_ov027_021e33ec != 0 && IsMultibootChildId_ov027_021d9de8(childId) != 0) {
        int childIndex = childId - 1;
        void* parent = gMultibootParent_ov027_021e33ec;
        int childState = *(int*)((char*)parent + childIndex * 4 + 0x1000 + 0x4e8);
        if (requiredState == childState) {
            *(short*)((char*)parent + childIndex * 2 + 0x1700 + 0x54) = (short)command;
            SetIRQInterruptState(priorState);
            return 1;
        }
    }
    SetIRQInterruptState(priorState);
    return 0;
}
