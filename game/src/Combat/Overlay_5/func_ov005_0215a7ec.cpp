#if defined(jpn)
#define R(j,u) (j)
#define func_ov005_02155d6c func_ov005_0215735c
#define func_ov005_02159c88 func_ov005_0215b1d4
#define func_ov005_0215a2c8 func_ov005_0215b81c
#define func_ov005_0215a37c func_ov005_0215b8d0
#define func_ov005_0215a3bc func_ov005_0215b910
#define func_ov005_0215a418 func_ov005_0215b96c
#define func_ov005_0215a620 func_ov005_0215bb74
#define func_ov005_0215aa44 func_ov005_0215bf64
#define func_ov005_0215ae7c func_ov005_0215c33c
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include <GameState/GameState.h>
#include "Resource/GameResources.h"
#include "Graphics/OBJSpriteSet.h"

struct YesNoWindow_020e28dc;
struct Struct_0205c570;

struct Struct_ov005_02158e04 {
    char unknown_0_[0xac];
    short unknown_ac_;
    short unknown_ae_;
    char unknown_b0_[0xbc - 0xb0];
    short unknown_bc_;
    short unknown_be_;
    char unknown_c0_[0xc4 - 0xc0];
    unsigned char unknown_c4_;
};

struct Struct_ov005_02153954 {
    char unknown_0_[R(0xe60, 0xe64)];
    YesNoWindow_020e28dc* unknown_e64_;
    void* unknown_e68_;
    char unknown_e6c_[0xee4 - 0xe6c];
    char unknown_ee4_[R(0x3d30 - 0xee0, 0x3db8 - 0xee4)];
    unsigned char unknown_3db8_;
    char unknown_3db9_[0x3dbc - 0x3db9];
    unsigned char unknown_3dbc_;
};

struct TextWindowManager_0205d81c;
extern "C" Struct_ov005_02158e04* GetCursorTextWindow_0205d8c4(TextWindowManager_0205d81c*);
extern "C" int IsYesNoWindowOpen_020e28dc(YesNoWindow_020e28dc* yesNoWindow);
extern "C" int IsTextWindowOpen_0204c7e0(unsigned char* textWindow);
extern "C" int GetCursorIndex_0205d794(Struct_0205c570* windowManager);
extern "C" void* GetEquipMenu_ov017_021a193c(int* equipMenuTask);
extern "C" void DrawEquipMenuCursor_ov023_021e3304(void* equipMenu, short x, short y);

// USA: func_ov005_0215a7ec
extern "C" ARM void func_ov005_0215a7ec(Struct_ov005_02153954* arg0) {
    Struct_ov005_02158e04* var0 = GetCursorTextWindow_0205d8c4((TextWindowManager_0205d81c*)arg0->unknown_ee4_);
    if (var0 != NULL) {
        unsigned char var1 = var0->unknown_c4_;
        if (arg0->unknown_e64_ != NULL && IsYesNoWindowOpen_020e28dc(arg0->unknown_e64_)) {
            ((OBJSpriteSet*)(arg0->unknown_e68_))->DrawAll();
        } else if (var1 == 1 && IsTextWindowOpen_0204c7e0((unsigned char*)var0)) {
            short var2 = (short)(var0->unknown_ac_ << 3) + var0->unknown_bc_;
            short var3 = (short)(var0->unknown_ae_ << 3) + var0->unknown_be_;
            if (var1 == 2) {
                var2 = 0xd4;
                int var4 = GetCursorIndex_0205d794((Struct_0205c570*)arg0->unknown_ee4_);
                if (var4 == 0)
                    var3 = 0x57;
                else if (var4 == 1)
                    var3 = 0x65;
            }
            DrawEquipMenuCursor_ov023_021e3304(GetEquipMenu_ov017_021a193c((int*)GetGameResources()->unknown_ptr_array_36fc[3]), var2 - 8, var3 - 2);
        }
    }
    if (arg0->unknown_3db8_ == 0) {
        short var5 = arg0->unknown_3dbc_ * 0x18 + 4;
        void* var6 = GetEquipMenu_ov017_021a193c((int*)GetGameResources()->unknown_ptr_array_36fc[3]);
        DrawEquipMenuCursor_ov023_021e3304(var6, 0x74, var5);
    }
}
