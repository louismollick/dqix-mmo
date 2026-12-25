#include <globaldefs.h>

enum { Enum_ov025_021e72a8_24576 = 0x6000, Enum_ov025_021e72a8_4053 = 0xfd5 };

#include "GameState/GameState.h"
#include "GameState/Field3b0.h"


extern "C" void* GetBattleScene_ov000_02160130(void);
extern "C" void func_0202ed7c(char* arg0, int arg1, int arg2, int arg3, int arg4);

struct Struct_ov025_021e72a8 {
    char unknown_0_[0x14];
    int unknown_14_;
    int unknown_18_;
    int unknown_1c_;
};

// USA: func_ov025_021e72a8
extern "C" ARM int func_ov025_021e72a8(struct Struct_ov025_021e72a8* arg0) {
    void* var0 = GetBattleScene_ov000_02160130();
    if (var0 != 0) {
        *(unsigned char*)((char*)var0 + Enum_ov025_021e72a8_24576 + Enum_ov025_021e72a8_4053) = 1;
    }
    GameState* var1 = GameState::GetInstance();
    char* var2 = (char*)func_020100bc(var1);
    func_0202ed7c(var2, (int)((char*)arg0 + 8), arg0->unknown_14_, arg0->unknown_18_, arg0->unknown_1c_);
    return 1;
}
