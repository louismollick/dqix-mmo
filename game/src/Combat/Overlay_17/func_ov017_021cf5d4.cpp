#include <globaldefs.h>
#include "Combat/Main/CopyRecord0200fbb4.h"
#include "GameState/GameState.h"

struct Queue_02046b1c;
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" int GetQueueHead_02046b1c(struct Queue_02046b1c* queue);
extern "C" void InitZoneEntry_02070378(char*);
struct Struct_02011b24;
extern "C" void MarkInRealmOfTheMighty_02011b24(struct Struct_02011b24* gameState);

struct Struct_ov017_021cf5d4 {
    unsigned char unknown_0_[4];
    unsigned short unknown_4_;
    signed char unknown_6_;
    unsigned char unknown_7_;
};

struct Struct_ov017_021cf5d4_2 {
    short unknown_0_;
    char unknown_2_;
    char unknown_3_[0x70 - 3];
};

// USA: func_ov017_021cf5d4
extern "C" ARM void func_ov017_021cf5d4(void* arg0, struct Struct_ov017_021cf5d4* arg1, GameState* arg2, unsigned char* arg3) {
#if defined(jpn)
 enum {Enum_ov017_021cf5d4_1788=0x4ec};
#else
 enum {Enum_ov017_021cf5d4_1788=0x6fc};
#endif
    int var0 = GetProtagonistObjectIndex_020100a8(arg2);
    if (arg1->unknown_6_ != var0) {
        return;
    }
    struct Queue_02046b1c* var1 = *(struct Queue_02046b1c**)(arg3 + 0x3000 + Enum_ov017_021cf5d4_1788);
    if (GetQueueHead_02046b1c(var1) != 0) {
        return;
    }
    struct Struct_ov017_021cf5d4_2 var2;
    InitZoneEntry_02070378((char*)&var2);
    var2.unknown_0_ = arg1->unknown_4_;
    var2.unknown_2_ = 1;
    if (arg1->unknown_7_ != 0) {
        MarkInRealmOfTheMighty_02011b24((struct Struct_02011b24*)arg2);
    }
    SetZoneEntry_0200fcfc(arg2, &var2);
}
