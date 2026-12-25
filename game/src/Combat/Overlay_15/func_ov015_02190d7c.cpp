#if defined(jpn)
#define R(j,u) (j)
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "GameState/GameState.h"
#include "GameState/Field3b0.h"
#include "Input/Input.h"

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

extern "C" void UpdateFollowCamera_020a20d8(void* camera);

struct Struct_ov015_02190d7c;
extern "C" void PushViewerMenuPage_ov015_021931b4(struct Struct_ov015_02190d7c* scene, int menuPage);
struct Struct_ov015_02190d7c_2;
extern "C" int PopViewerMenuPage_ov015_021931cc(struct Struct_ov015_02190d7c_2* scene);
extern "C" void BuildViewerMenu_ov015_02192700(void* scene, int textColor);
struct Struct_ov015_0218f1c4;
extern "C" ARM void UpdateViewerModel_ov015_0218f1c4(struct Struct_ov015_0218f1c4* viewerModel);

struct Struct_ov015_02190d7c_3 {
    int unknown_0_;
    struct Struct_ov015_02190d7c_3* unknown_4_;
};

struct Struct_ov015_02190d7c_4 {
    char unknown_0_[0x2c];
    struct Struct_ov015_02190d7c_3* unknown_2c_;
    char unknown_30_[0x38 - 0x2c - 4];
    signed char removedModelType_38_;
    char unknown_39_[0x194 - 0x38 - 1];
    int menuMode_194_;
    int otherMenuMode_198_;
    char unknown_19c_[0x1a4 - 0x198 - 4];
    int unknown_1a4_;
};

// USA: func_ov015_02190d7c
extern "C" ARM void func_ov015_02190d7c(struct Struct_ov015_02190d7c_4* arg0) {
    GameState* var0 = GameState::GetInstance();
    if (var0 == 0) {
        return;
    }
    void* var1 = func_020100bc(var0);
    if (var1 != 0) {
        UpdateFollowCamera_020a20d8(var1);
    }

    struct Struct_ov015_02190d7c_3* var2 = arg0->unknown_2c_;
    while (var2 != 0) {
        UpdateViewerModel_ov015_0218f1c4((struct Struct_ov015_0218f1c4*)var2->unknown_0_);
        var2 = var2->unknown_4_;
    }

    if (!g_keyManager.TestKeysPressed(4)) {
        return;
    }

    int var3 = arg0->menuMode_194_;
    arg0->menuMode_194_ = arg0->otherMenuMode_198_;
    arg0->otherMenuMode_198_ = var3;

    int var4;
    if (arg0->menuMode_194_ == 2) {
        PushViewerMenuPage_ov015_021931b4((struct Struct_ov015_02190d7c*)arg0, arg0->unknown_1a4_);
        arg0->unknown_1a4_ = 0x23;
        goto cleanup;
    }

    do {
        var4 = PopViewerMenuPage_ov015_021931cc((struct Struct_ov015_02190d7c_2*)arg0);
    } while (var4 >= 0x23);

    signed char var5 = arg0->removedModelType_38_;
    if (var5 >= 0) {
        switch (var5) {
        case 0:
        case 1:
            while (var4 >= 0xf) {
                var4 = PopViewerMenuPage_ov015_021931cc((struct Struct_ov015_02190d7c_2*)arg0);
            }
            goto reset;
        case 2:
            while (var4 >= 0x21) {
                var4 = PopViewerMenuPage_ov015_021931cc((struct Struct_ov015_02190d7c_2*)arg0);
            }
            goto reset;
        default:
        reset:
            arg0->removedModelType_38_ = -1;
            if (arg0->menuMode_194_ == 1) {
                arg0->menuMode_194_ = 0;
            }
            break;
        }
    }

    arg0->unknown_1a4_ = var4;
cleanup:
    BuildViewerMenu_ov015_02192700(arg0, 0);
}
