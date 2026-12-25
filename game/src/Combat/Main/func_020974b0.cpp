#include <globaldefs.h>

struct Struct_020974b0_2 {
    struct Struct_020974b0_2* pNextItem_0_;
    char unknown_4_[0xe];
    signed char family_12_;
    unsigned char isIncluded_13_0_ : 1;
    unsigned char unknown_13_1_ : 1;
    unsigned char unknown_13_2_ : 6;
    unsigned char* unknown_14_;
    unsigned char unknown_18_;
    char unknown_19_[0x20 - 0x19];
};

struct Struct_020974b0 {
    struct Struct_020974b0_2* unknown_0_;
    unsigned int itemCount_4_0_ : 12;
    unsigned int unknown_5_4_ : 20;
    struct Struct_020974b0_2* pItems_8_;
};

extern "C" void func_02097628(void*);
extern "C" void func_020976e0(void*);
extern "C" void func_02097844(struct Struct_020974b0_2**, int);

extern "C" {
// USA: FilterAndSortMonsterList_020974b0
extern "C" ARM struct Struct_020974b0_2* FilterAndSortMonsterList_020974b0(struct Struct_020974b0* monsterList, int family, int arg2, bool isSortedByName, short itemsPerPage, short* outItemCount) {
    unsigned short itemCount = monsterList->itemCount_4_0_;
    struct Struct_020974b0_2* items = monsterList->pItems_8_;
    monsterList->unknown_0_ = NULL;
    short i;
    for (i = 0; i < itemCount; i++) {
        struct Struct_020974b0_2* item = &items[i];
        item->pNextItem_0_ = NULL;
        item->isIncluded_13_0_ = 1;
    }
    if (family >= 0) {
        short j;
        for (j = 0; j < itemCount; j++) {
            struct Struct_020974b0_2* comparedItem = &items[j];
            comparedItem->isIncluded_13_0_ = (comparedItem->family_12_ == family);
        }
    }
    if (arg2 >= 0) {
        unsigned char var6 = arg2;
        short j;
        for (j = 0; j < itemCount; j++) {
            struct Struct_020974b0_2* searchedItem = &items[j];
            searchedItem->isIncluded_13_0_ = 0;
            unsigned char k;
            for (k = 0; k < searchedItem->unknown_18_; k++) {
                if (searchedItem->unknown_14_[k] == var6) {
                    searchedItem->isIncluded_13_0_ = 1;
                    break;
                }
            }
        }
    }
    if (!isSortedByName) {
        func_02097628(monsterList);
    } else {
        func_020976e0(monsterList);
    }
    *outItemCount = 0;
    struct Struct_020974b0_2* listItem = monsterList->unknown_0_;
    while (listItem != NULL) {
        (*outItemCount)++;
        listItem = listItem->pNextItem_0_;
    }
    func_02097844((struct Struct_020974b0_2**)&monsterList->unknown_0_, itemsPerPage);
    return monsterList->unknown_0_;
}
}
