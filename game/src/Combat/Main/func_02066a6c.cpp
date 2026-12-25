#include <globaldefs.h>

struct Struct_02066a6c_3 { char unknown_0_[4]; signed char unknown_4_; };
struct Struct_02066a6c_4 {
    char unknown_0_[12]; int unknown_c_; int unknown_10_; short unknown_14_; short unknown_16_; Struct_02066a6c_3* unknown_18_;
};
struct Struct_02066a6c_6 { short unknown_0_; short unknown_2_; int unknown_4_; int unknown_8_; int unknown_c_; int unknown_10_; int unknown_14_; int unknown_18_; };
struct Struct_02042b98_3 { char unknown_0_[0x440]; Struct_02066a6c_6* unknown_440_; };
struct Struct_02066a6c_2;
struct Struct_02066a6c_7 {
    char unknown_0_[0x34]; void* unknown_34_;
    char unknown_38_[0x8dc]; Struct_02066a6c_6 unknown_914_; Struct_02066a6c_6 unknown_930_;
    char unknown_94c_[0x6c]; Struct_02066a6c_4 unknown_9b8_[80];
    char unknown_1278_[0x604]; unsigned short unknown_187c_;
    char unknown_187e_[4]; unsigned short unknown_1882_[96];
    unsigned short unknown_1942_; short unknown_1944_;
    char unknown_1946_[0x7d]; unsigned char unknown_19c3_; unsigned char unknown_19c4_;
    char unknown_19c5_[0x17]; unsigned char unknown_19dc_;
    char unknown_19dd_[3]; Struct_02042b98_3 unknown_19e0_;
};
extern "C" void GetMessageWindowShakeOffset_0206b804(char*, int*, int*);
extern "C" void GetWindowFramePosition_02066cc0(Struct_02066a6c_2*, short*, short*);
extern "C" void SetWindowFramePosition_02042c24(Struct_02042b98_3*, int, int);
extern "C" void DrawWindowFrame_0202f404(void*, int, int);
extern "C" int GetFontDefaultWidth_02042648(int);
extern "C" void func_02066ce0(Struct_02066a6c_4*, int, int, short);
extern "C" void DrawGlyphQuad_020417b0(Struct_02066a6c_4*, int, int, int);
extern "C" void func_020654b8(Struct_02066a6c_7*, void*, Struct_02066a6c_4*, int, int, int);

// USA: func_02066a6c
extern "C" ARM void func_02066a6c(Struct_02066a6c_7* arg0, int arg1) {
    if (!arg0->unknown_19c4_) return;
    Struct_02042b98_3* var11 = &arg0->unknown_19e0_;
    int var12;
    unsigned short* var13;
    Struct_02066a6c_4* var14;
    int var15;
    int var16;
    var12 = 0;
    var13 = NULL;
    if (arg0->unknown_19c3_) {
        var13 = arg0->unknown_1882_;
        var12 = arg0->unknown_1942_ & 255;
    }
    if (var13) {
        int var17, var18;
        short var19, var20;
        GetMessageWindowShakeOffset_0206b804((char*)arg0, &var17, &var18);
        GetWindowFramePosition_02066cc0((Struct_02066a6c_2*)var11, &var19, &var20);
        var20 -= 19;
        var11->unknown_440_ = &arg0->unknown_930_;
        if (var11->unknown_440_) {
            var11->unknown_440_->unknown_10_ = 4096;
            var11->unknown_440_->unknown_14_ = 4096;
        }
        if (var11->unknown_440_) var11->unknown_440_->unknown_8_ = 2;
        if (arg1) SetWindowFramePosition_02042c24(var11, var19, var20);
        else {
            SetWindowFramePosition_02042c24(var11, (short)(var19 + var17), (short)(var20 + var18));
            DrawWindowFrame_0202f404(var11, 1, 0);
        }
        short var21 = 8 - (arg0->unknown_1944_ & 7);
        var19 += (var21 + 18) >> 1;
        var20 += 5;
        unsigned char var22 = GetFontDefaultWidth_02042648(arg0->unknown_19dc_);
        for (var15 = 0; var15 < var12; var15++) {
            var16 = var22 + 1;
            unsigned short var23 = var13[var15];
            if ((var23 & 0xff00) == 0xff00) {
                if (var23 == 0xff01) break;
                if (var23 == 0xff19) { var19 += var16; continue; }
            }
            var14 = &arg0->unknown_9b8_[var23];
            if (arg1) func_020654b8(arg0, arg0->unknown_34_, var14, var19, var20, 15);
            else {
                func_02066ce0(var14, var19, var20, 0);
                DrawGlyphQuad_020417b0(var14, arg0->unknown_187c_, 0, 31);
            }
            if (var14->unknown_18_) var19 += var14->unknown_18_->unknown_4_ + 1;
        }
    }
    var11->unknown_440_ = &arg0->unknown_914_;
}
