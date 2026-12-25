#include <globaldefs.h>
#include "std_library_functions.h"
#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

struct Struct_020a1180 {
    unsigned int id_0_0_ : 9;
    unsigned int maleNameSortIndex_1_1_ : 9;
    unsigned int femaleNameSortIndex_2_2_ : 9;
    unsigned int category_3_3_ : 3;
    unsigned int plateType_3_6_ : 2;
    int pText_4_;
    int pNext_8_;
};
extern "C" void ClearAccoladeEntry_020a1380(struct Struct_020a1180* entry);

extern "C" int func_020d2ff0(const char* arg0);

struct Struct_020a1180_2;
struct Struct_020a1568;
extern "C" void AppendAccoladeEntry_020a1568(struct Struct_020a1568* table, struct Struct_020a1180_2* entry);

unsigned char data_02109d94;
unsigned short data_02109d96;
struct Struct_020a1568* data_02109d98;
SafeAllocator* data_02109d9c;
short* data_02109da0;

extern const char gStringFormat_020f1914[];

// USA: func_020a1180
extern "C" ARM int func_020a1180(Script::Parameter* arg0, int arg1) {
    struct Struct_020a1180 var0;
    ClearAccoladeEntry_020a1380(&var0);
    ClearAccoladeEntry_020a1380(&var0);

    var0.id_0_0_ = arg0[0].ToInt();

    if (data_02109da0 != 0 && data_02109d96 != 0) {
        bool var1 = false;
        for (int var2 = 0; var2 < data_02109d96; var2++) {
            if (var0.id_0_0_ == data_02109da0[var2]) {
                var1 = true;
                break;
            }
        }
        if (!var1) {
            return 1;
        }
    }

    var0.maleNameSortIndex_1_1_ = arg0[1].ToInt();
    var0.femaleNameSortIndex_2_2_ = arg0[2].ToInt();
    var0.category_3_3_ = arg0[3].ToInt();

    if (!(data_02109d94 & 1)) {
        if (var0.category_3_3_ == 0 || var0.category_3_3_ == 1) return 1;
    }
    if (!(data_02109d94 & 2)) {
        if (var0.category_3_3_ == 2) return 1;
    }
    if (!(data_02109d94 & 4)) {
        if (var0.category_3_3_ == 7) return 1;
    }
    if (!(data_02109d94 & 8)) {
        if (var0.category_3_3_ == 3 || var0.category_3_3_ == 4 || var0.category_3_3_ == 5 || var0.category_3_3_ == 6) return 1;
    }

    var0.plateType_3_6_ = arg0[4].ToInt();

    const char* var3 = arg0[5].ToString();
    int var4 = func_020d2ff0(var3);
    var0.pText_4_ = (int)data_02109d9c->Allocate(var4 + 1);
    sprintf((char*)var0.pText_4_, gStringFormat_020f1914, var3);
    ((char*)var0.pText_4_)[var4] = 0;
    AppendAccoladeEntry_020a1568(data_02109d98, (struct Struct_020a1180_2*)&var0);

    return 1;
}
