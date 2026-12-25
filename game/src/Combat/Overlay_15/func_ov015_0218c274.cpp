#include <globaldefs.h>
#include "std_library_functions.h"
#include "Combat/Overlay15ViewerContext.h"

struct ItemTable_0201099c_10;
struct ItemData_0201099c_9;
extern "C" struct ItemData_0201099c_9* FindItemData_020dedd0(struct ItemTable_0201099c_10* itemTable, int itemId);
extern "C" void* __clear(void* arg0, int arg1);

struct Struct_ov015_0218c274 {
    unsigned int unknown_0_;
    unsigned int unknown_4_0_ : 12;
    unsigned int unknown_5_4_ : 8;
    unsigned int unknown_6_4_ : 12;
};

extern char gDollAnimationPrefix_ov015_0219400a[3];
extern char gPCAnimationPrefix_ov015_0219400d[3];
extern char gFemalePCAnimationPrefix_ov015_02194010[3];
extern char gModelAnimationNameFormat_ov015_02194013[13];

// USA: func_ov015_0218c274
extern "C" ARM void func_ov015_0218c274(struct Struct_ov015_0218bcb0* arg0, char* arg1, int arg2) {
    short var0 = (short)arg0->pItemIds_20_[8];
    struct ItemData_0201099c_9* var1 = FindItemData_020dedd0((struct ItemTable_0201099c_10*)((char*)arg0->pScene_0_ + 0x4c), var0);
    short var2 = (short)arg0->pItemIds_20_[0];
    struct ItemData_0201099c_9* var3 = FindItemData_020dedd0((struct ItemTable_0201099c_10*)((char*)arg0->pScene_0_ + 0x4c), var2);

    int var4 = 0;
    int var5 = var4;
    if (var3 != 0) {
        struct Struct_ov015_0218c274* var6 = *(struct Struct_ov015_0218c274**)var3;
        var4 = var6->unknown_5_4_;
    }
    if (var1 != 0) {
        struct Struct_ov015_0218c274* var7 = *(struct Struct_ov015_0218c274**)var1;
        var5 = var7->unknown_5_4_;
    }

    char var8[4];
    __clear(var8, 4);

    char var9;
    if (arg0->modelType_1c_ == 1) {
        strcpy(var8, gDollAnimationPrefix_ov015_0219400a);
        var9 = (arg0->gender_3b_ == 0) ? 'm' : 'w';
    } else {
        strcpy(var8, gPCAnimationPrefix_ov015_0219400d);
        var9 = (arg0->isBattleMotionSet_48_ == 0) ? 'n' : 'b';
        if (arg2 != 0) {
            var9 = 'f';
        }
    }
    if (var9 == 'n' || var9 == 'f') {
        if (arg0->gender_3b_ == 1) {
            strcpy(var8, gFemalePCAnimationPrefix_ov015_02194010);
        }
    }

    sprintf(arg1, gModelAnimationNameFormat_ov015_02194013, var8, var4, var5, var9);
}
