#include <globaldefs.h>

struct Struct_02029634;
struct Struct_02029634_2;
extern "C" struct Struct_02029634_2* GetTextMenuEntry_0202a9ac(struct Struct_02029634* menu, int index);

struct Struct_0202a944 {
    int entryType_0_;
    char unknown_4_[0x30];
    struct Struct_0202a944* pNext_34_;
    char unknown_38_[0x4];
    unsigned char entryIndex_3c_;
    char unknown_3d_[0xB];
    void* pParentMenu_48_;
};

struct Struct_0202a944_2 {
    char unknown_0_[0x44];
    struct Struct_0202a944* pFirstEntry_44_;
    char unknown_48_[0x12];
    unsigned short entryCount_5a_;
};

// USA: AddTextMenuEntry_0202a944
extern "C" ARM void AddTextMenuEntry_0202a944(struct Struct_0202a944_2* menu, struct Struct_0202a944* entry) {
    entry->pNext_34_ = 0;
    if (menu->entryCount_5a_ == 0) {
        menu->pFirstEntry_44_ = entry;
        entry->entryIndex_3c_ = 0;
        menu->entryCount_5a_ = 1;
    } else {
        struct Struct_0202a944* lastEntry = (struct Struct_0202a944*)GetTextMenuEntry_0202a9ac((struct Struct_02029634*)menu, menu->entryCount_5a_ - 1);
        if (lastEntry != 0) {
            lastEntry->pNext_34_ = entry;
            entry->entryIndex_3c_ = (unsigned char)menu->entryCount_5a_;
            menu->entryCount_5a_ = menu->entryCount_5a_ + 1;
        }
    }
    if (entry->entryType_0_ == 1) {
        entry->pParentMenu_48_ = menu;
    }
}
