#include <globaldefs.h>
#include "NitroSDK/Matrix.h"

struct Struct_ov001_021592bc { int unknown_0_; int unknown_4_; int unknown_8_; };
ARM void Vector3fixMultiplyScalar(Vector3i const*, int, Vector3i*);

// USA: MoveGameObjectTowardStepTarget_02033e38
extern "C" ARM void MoveGameObjectTowardStepTarget_02033e38(void* object) {
    char* objectBytes = (char*)object;
    short* targetMoveStepField = (short*)(objectBytes + 0xc6);
    short step = *targetMoveStepField;
    if (step != 0) {
        Vector3i offset;
        Vector3fix_Subtract((Vector3i*)(objectBytes + 0xc8), (Vector3i*)(objectBytes + 0x44), &offset);
        int distance = Vector3fix_Length(&offset);
        if (distance < step) {
            *(Vector3i*)(objectBytes + 0x44) = *(Vector3i*)(objectBytes + 0xc8);
            *targetMoveStepField = 0;
        } else {
            int stepFraction = fix32_Divide(step, distance);
            Vector3fixMultiplyScalar(&offset, stepFraction, &offset);
            Vector3i newPosition;
            Vector3fix_Add((Vector3i*)(objectBytes + 0x44), &offset, &newPosition);
            *(Vector3i*)(objectBytes + 0x44) = newPosition;
        }
    }
}
