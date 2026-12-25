#include <globaldefs.h>

struct ItemTable_020deb08;
extern "C" short GetItemTableSlotCount_020deb08(struct ItemTable_020deb08* itemTable);

struct Struct_0205faf4_9 {
    unsigned short unknown_0_;
    unsigned short unknown_2_;
    unsigned short unknown_4_;
    unsigned short unknown_6_;
    int unknown_8_;
    void* unknown_c_;
};

// USA: GetItemTableEntry_020deb24
extern "C" ARM void* GetItemTableEntry_020deb24(struct Struct_0205faf4_9* itemTable, int index) {
    int slotCount = GetItemTableSlotCount_020deb08((struct ItemTable_020deb08*)itemTable);
    if (index < 0 || index >= slotCount) {
        return NULL;
    }
    return (char*)itemTable->unknown_c_ + index * 0x20;
}
