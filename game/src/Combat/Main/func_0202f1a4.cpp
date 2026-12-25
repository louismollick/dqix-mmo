#include <globaldefs.h>
#include "Graphics/SPRSprite.h"

// USA: ResetWindowFrame_0202f1a4
extern "C" ARM void ResetWindowFrame_0202f1a4(char* frame) {
    int i;
    for (i = 0; i < 8; i++) {
        ((SPRSprite*)(frame + i * 0x88))->Reset();
    }
    *(int*)(frame + 0x440) = 0;
    *(int*)(frame + 0x444) = 0;
}
