#include <globaldefs.h>
#include "Resource/AlchemyPot.h"
#include "Resource/StringList.h"

struct Struct_ov006_021553bc;
struct Struct_0201099c_3;

#if defined(jpn)
#else
extern "C" const char** FindNounInTable_020e5294(void* nounTable, int nounId);
extern "C" void ExpandInflectionTags_020e4864(const char*, char*, int, int, int, int);
#endif
extern "C" void func_ov023_021dceac(char*, int, int, unsigned char, unsigned char, unsigned char);
extern "C" void func_ov023_021dced4(Struct_02000c9c*, unsigned char);
extern "C" void func_ov006_021571cc(Struct_ov006_021553bc*);

// USA: func_ov006_021553bc
extern "C" ARM void func_ov006_021553bc(Struct_ov006_02154614* arg0, short* arg1, unsigned char* arg2) {
    const char* var0[3] = {0};
    for (unsigned char var1 = 0; var1 < 3; var1++) {
        if (arg0->pItemNames_1ac_ != 0) {
#if defined(jpn)
            var0[var1] = (const char*)((int)((StringList*)((Struct_0201099c_3*)arg0->pItemNames_1ac_))->GetString(arg1[var1]));
#else
            const char** var2 = FindNounInTable_020e5294(arg0->pItemNames_1ac_, arg1[var1]);
            if (var2 != 0) {
                ExpandInflectionTags_020e4864(*var2, arg0->unknown_0_[var1], 1, 0, 0, 0);
                var0[var1] = arg0->unknown_0_[var1];
            }
#endif
            func_ov023_021dceac((char*)&arg0->itemInfoPanel_ae4_, var1, (int)var0[var1], arg2[var1], arg2[var1], 0);
        }
    }
    func_ov023_021dced4(&arg0->itemInfoPanel_ae4_, 1);
    func_ov006_021571cc((Struct_ov006_021553bc*)arg0);
}
