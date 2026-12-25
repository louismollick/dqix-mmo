#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" void ParseTagNumbers_020696bc(int text, int* values, int count);
extern "C" int GetMessageWindow_020421a0();

struct Struct_0204483c_2 {
    char unknown_0_[0x186c];
    int unknown_186c_[4];
    char unknown_187c_[0x131];
    signed char unknown_19ad_;
};
extern "C" void func_020457e8(struct Struct_0204483c_2* arg0, int arg1);

struct Struct_02069834 { void* pOutput_0_; };

// USA: ApplyTimeTag_02069834
extern "C" ARM int ApplyTimeTag_02069834(Struct_02069834* arg0, int arg1) {
    int var0;
    unsigned short var1;
    void* var2;
    ParseTagNumbers_020696bc(arg1, &var0, 1);
    func_020457e8((struct Struct_0204483c_2*)GetMessageWindow_020421a0(), var0);
    var2 = arg0->pOutput_0_;
    var1 = 0xff1a;
    memcpy(var2, &var1, 2);
    return 2;
}
