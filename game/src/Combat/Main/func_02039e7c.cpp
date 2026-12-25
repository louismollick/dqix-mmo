#include <globaldefs.h>
#include "Graphics/SPRSprite.h"

struct Struct_02039e7c;
extern "C" void func_02039ee8(struct Struct_02039e7c* arg0);

// USA: ResetBattleNumberPopups_02039e7c
extern "C" ARM void ResetBattleNumberPopups_02039e7c(void* popups) {
    char* popupsBytes = (char*)popups;
    int i;
    for (i = 0; i < 0x10; i++) {
        func_02039ee8((struct Struct_02039e7c*)(popupsBytes + 0x550 + i * 0x18));
    }
    for (i = 0; i < 5; i++) {
        ((SPRSprite*)(popupsBytes + i * 0x88))->Reset();
        ((SPRSprite*)(popupsBytes + 0x2a8 + i * 0x88))->Reset();
    }
    *(int*)(popupsBytes + 0x6d0) = 0;
    *(int*)(popupsBytes + 0x6d4) = 0;
}
