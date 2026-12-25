#include <globaldefs.h>
#if defined(jpn)
#define REGION_LAYOUT(j,u) j
#else
#define REGION_LAYOUT(j,u) u
#endif

#include "GameState/GameState.h"
#include "std_library_functions.h"
#include "Resource/StringList.h"

struct Struct_ov003_0216b7bc {
    char unknown_0_[REGION_LAYOUT(0x28, 0x5c)];
    char* pTextBuffer_5c_;
    char unknown_60_[REGION_LAYOUT(0x868, 0x998) - REGION_LAYOUT(0x2c, 0x60)];
    int isOpen_998_;
    int textSoundType_99c_;
    int messageState_9a0_;
    char unknown_9a4_[REGION_LAYOUT(0x17e2, 0x19b2) - REGION_LAYOUT(0x874, 0x9a4)];
    unsigned char hasTextSound_19b2_;
};

struct Struct_ov003_0216b7bc_2 {
    char unknown_0_[0x1b42];
    unsigned char unknown_1b42_;
};

struct Struct_0201099c_3;

struct Struct_ov003_0216b7bc_3 {
    char unknown_0_[4];
    short unknown_4_;
    short unknown_6_;
    char unknown_8_[2];
    short unknown_a_;
    char unknown_c_[REGION_LAYOUT(0x11b4, 0x1324) - 0xc];
    char unknown_1324_[4];
};

extern "C" struct Struct_ov003_0216b7bc* GetMessageWindow_020421a0();
extern "C" void* GetZone3D_02012fe4(void);
extern "C" int AppendText_02042058(char* buffer, const char* text);
extern "C" void ClearMessageParams_02046380(struct Struct_ov003_0216b7bc* window);
#if !defined(jpn)
extern "C" void StartMessage_0204500c(struct Struct_ov003_0216b7bc* window, char* text, int arg2, int arg3);
#endif
#if defined(jpn)
extern "C" void func_ov003_0216d8d4(struct Struct_ov003_0216b7bc_3* arg0, int arg1);
extern "C" void StartMessage_0204500c(struct Struct_ov003_0216b7bc* window, char* text, int arg2);
#else
extern "C" void func_ov003_0216d8d4(struct Struct_ov003_0216b7bc_3* arg0, int arg1, int arg2, int arg3, int arg4);
#endif

extern char gPadWaitAddTag_ov003_021801b2[];
extern char gPageTag_ov003_021801c2[];

// USA: func_ov003_0216b7bc
extern "C" ARM void func_ov003_0216b7bc(struct Struct_ov003_0216b7bc_3* arg0) {
    struct Struct_ov003_0216b7bc* var0 = GetMessageWindow_020421a0();
    GameState::GetInstance();
    if (arg0->unknown_a_ == 3) {
        arg0->unknown_6_ = 2;
        arg0->unknown_a_ = 0;
    }
    if (arg0->unknown_6_ == 0) {
#if defined(jpn)
        char* var2;
        struct Struct_ov003_0216b7bc_2* var1 = (struct Struct_ov003_0216b7bc_2*)((char*)GetZone3D_02012fe4() + REGION_LAYOUT(0x860, 0x840));
        var2 = var0->pTextBuffer_5c_;
#else
        struct Struct_ov003_0216b7bc_2* var1 = (struct Struct_ov003_0216b7bc_2*)((char*)GetZone3D_02012fe4() + REGION_LAYOUT(0x860, 0x840));
        char* var2 = var0->pTextBuffer_5c_;
#endif
        memset(var2, 0, REGION_LAYOUT(0x800, 0x960));
        AppendText_02042058(var2, ((StringList*)((struct Struct_0201099c_3*)arg0->unknown_1324_))->GetString(0));
        if (var1->unknown_1b42_ == 0) {
            AppendText_02042058(var2, gPadWaitAddTag_ov003_021801b2);
        } else {
            AppendText_02042058(var2, gPageTag_ov003_021801c2);
        }
        unsigned char var3 = var1->unknown_1b42_;
#if defined(jpn)
        if (var3 & 0x1) {
            AppendText_02042058(var2, ((StringList*)((struct Struct_0201099c_3*)arg0->unknown_1324_))->GetString(1));
        }
        else if (var3 & 0x2) {
            AppendText_02042058(var2, ((StringList*)((struct Struct_0201099c_3*)arg0->unknown_1324_))->GetString(2));
        }
        else if (var3 & 0x4) {
            AppendText_02042058(var2, ((StringList*)((struct Struct_0201099c_3*)arg0->unknown_1324_))->GetString(3));
        }
        else if (var3 & 0x8) {
            AppendText_02042058(var2, ((StringList*)((struct Struct_0201099c_3*)arg0->unknown_1324_))->GetString(4));
        }
        else if (var3 & 0x10) {
            AppendText_02042058(var2, ((StringList*)((struct Struct_0201099c_3*)arg0->unknown_1324_))->GetString(5));
        }
#else
        int var4 = -1;
        if (var3 & 1) {
            var4 = 1;
        } else if (var3 & 2) {
            var4 = 2;
        } else if (var3 & 4) {
            var4 = 3;
        } else if (var3 & 8) {
            var4 = 4;
        } else if (var3 & 0x10) {
            var4 = 5;
        }
        if (var4 >= 0) {
            AppendText_02042058(var2, ((StringList*)((struct Struct_0201099c_3*)arg0->unknown_1324_))->GetString(var4));
        }
#endif
        var1->unknown_1b42_ &= ~0xff;
#if defined(jpn)
        StartMessage_0204500c(var0, var2, 0);
#else
        ClearMessageParams_02046380(var0);
        StartMessage_0204500c(var0, var2, 0, 0xe3);
#endif
        var0->hasTextSound_19b2_ = 1;
        var0->textSoundType_99c_ = 2;
        var0->isOpen_998_ = 1;
        arg0->unknown_6_ = 1;
    } else if (arg0->unknown_6_ == 1) {
        if (var0->messageState_9a0_ == 3) {
#if defined(jpn)
            func_ov003_0216d8d4(arg0, 0x29);
#else
            func_ov003_0216d8d4(arg0, 0x29, -1, -1, -1);
#endif
            arg0->unknown_6_ = 2;
        }
    } else if (arg0->unknown_6_ == 2 && var0->messageState_9a0_ == 3) {
        arg0->unknown_4_ = 2;
        arg0->unknown_6_ = 0;
    }
}
