// KEEP-NAME
// USA: func_ov009_02188bf8
#include <globaldefs.h>
#include "Resource/CharacterCreationUI.h"

struct Struct_ov009_0218aa70 {
    short unknown_0_, unknown_2_;
};
extern Struct_ov009_0218aa70 gBodyTypeScales_ov009_0218aa70[][5];

extern "C" ARM void func_ov009_02188bf8(unsigned char* arg0, int arg1, short* arg2, short* arg3) {
    CompanionCreationMenu_ov009_021842a0* var0 = (CompanionCreationMenu_ov009_021842a0*)arg0;
    Struct_ov009_0218aa70* var1 = &gBodyTypeScales_ov009_0218aa70[var0->gender_da3_][arg1];
    *arg2 = var1->unknown_0_;
    *arg3 = var1->unknown_2_;
}
