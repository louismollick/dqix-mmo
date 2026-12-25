#include <globaldefs.h>

struct Struct_020de5b0_3 { unsigned int equipDataAddress_0_; char unknown_4_[0x20 - 0x4]; };
struct Struct_020de5b0 { unsigned short unknown_0_; char unknown_2_[0xc - 0x2]; struct Struct_020de5b0_3* pEntries_c_; };
struct Struct_020de5b0_2;
extern "C" int func_020de5fc(struct Struct_020de5b0_2* arg0);

// USA: PrepareLoadedItemTable_020de5b0
extern "C" ARM int PrepareLoadedItemTable_020de5b0(struct Struct_020de5b0* itemTable) {
    struct Struct_020de5b0_3* equipRecords = itemTable->pEntries_c_ + itemTable->unknown_0_;
    struct Struct_020de5b0_3* item = itemTable->pEntries_c_;
    unsigned short itemCount = itemTable->unknown_0_;
    int i;
    for (i = 0; i < itemCount; i++, item++) {
        unsigned int equipDataAddress = 0;
        int equipDataIndex = (int)item->equipDataAddress_0_;
        if (equipDataIndex != -1) equipDataAddress = (unsigned int)(equipRecords + equipDataIndex);
        item->equipDataAddress_0_ = equipDataAddress;
    }
    func_020de5fc((struct Struct_020de5b0_2*)itemTable);
    return 1;
}
