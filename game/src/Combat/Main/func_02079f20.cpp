#include <globaldefs.h>

struct ActionDamageData_02079ee0 {
    int unknown_0_;
    int unknown_4_;
};

struct ActionDamageTable_02079ee0_2 {
    unsigned int entryCount_0_0_ : 12;
    unsigned int unknown_1_4_ : 20;
    struct ActionDamageData_02079ee0* pEntries_4_;
};

typedef int (*Type_02079ee0)(struct ActionDamageData_02079ee0*);

// USA: BinarySearchActionDamageTable_02079f20
extern "C" ARM struct ActionDamageData_02079ee0* BinarySearchActionDamageTable_02079f20(struct ActionDamageTable_02079ee0_2* table, int damageId, Type_02079ee0 getKey) {
    struct ActionDamageData_02079ee0* var0;
    int var1;
    int var2;
    int var3;
    int var4;
    struct ActionDamageData_02079ee0* var5;
    int var6;

    var0 = table->pEntries_4_;
    if (var0 == NULL || getKey == NULL) return NULL;
    var1 = table->entryCount_0_0_;
    if (var1 == 0) return NULL;
    var3 = var1 - 1;
    var2 = 0;
    while (var2 <= var3) {
        var4 = var2 + ((var3 - var2 + 1) >> 1);
        var5 = var0 + var4;
        var6 = getKey(var5);
        if (var6 == damageId) return var5;
        if (var6 > damageId) var3 = var4 - 1;
        else var2 = var4 + 1;
    }
    return NULL;
}
