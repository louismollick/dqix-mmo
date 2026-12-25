#define R(j,u) (u)
#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" void AppendBattleRecordsCounts_ov008_02187b20(void* battleRecords, void* buffer, int clearRecords);
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);

struct Struct_ov008_02187a70 {
    char unknown_0_[0xb8];
    void* pTextBuffer_b8_;
    char unknown_bc_[0x1d0 - 0xbc];
    unsigned short unknown_1d0_;
    unsigned short unknown_1d2_;
    unsigned short unknown_1d4_;
    unsigned short unknown_1d6_;
    unsigned short unknown_1d8_;
    unsigned short unknown_1da_;
    unsigned short unknown_1dc_;
    unsigned short unknown_1de_;
    char unknown_1e0_[0x1e1 - 0x1e0];
    unsigned char unknown_1e1_;
    char unknown_1e2_[0x1e5 - 0x1e2];
    unsigned char unknown_1e5_;
    unsigned char unknown_1e6_;
    unsigned char unknown_1e7_;
};

// USA: func_ov008_02187a70
extern "C" ARM void func_ov008_02187a70(Struct_ov008_02187a70* arg0, int arg1) {
    arg0->unknown_1d0_ = 0x12;
    arg0->unknown_1d2_ = R(0xc,0xb);
    arg0->unknown_1d4_ = 0xd;
    arg0->unknown_1d6_ = 3;
    arg0->unknown_1d8_ = 2;
    arg0->unknown_1da_ = 1;
    arg0->unknown_1dc_ = 0xa;
    arg0->unknown_1de_ = 0xf;
    arg0->unknown_1e7_ = 0xa;
    arg0->unknown_1e1_ = 3;
    arg0->unknown_1e5_ = 1;
    arg0->unknown_1e6_ = 1;
    memset(arg0->pTextBuffer_b8_, 0, R(0x800,0x960));
    AppendBattleRecordsCounts_ov008_02187b20(arg0, arg0->pTextBuffer_b8_, arg1);
    OpenTextWindow_0205d304((char*)arg0 + 0x130, arg0->pTextBuffer_b8_, 0, 0, 0, 0, 0, 0);
}
