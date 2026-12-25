#include <globaldefs.h>

struct Struct_ov015_0218bae8 { void* unknown_0_; int unknown_4_; int entryCount_8_; };
extern "C" void* func_ov015_0218bae8(struct Struct_ov015_0218bae8* arg0, int arg1);

struct Struct_ov015_02193160 {
    char unknown_0_[0x3c];
    struct Struct_ov015_0218bae8 menuTables_3c_;
};

// USA: FindViewerMenuEntry_ov015_02193160
extern "C" ARM void* FindViewerMenuEntry_ov015_02193160(struct Struct_ov015_02193160 *scene, unsigned char menuPage, int *entryIndex) {
    int searchIndex = *entryIndex;
    while (searchIndex < scene->menuTables_3c_.entryCount_8_) {
        void *menuEntry = func_ov015_0218bae8(&scene->menuTables_3c_, searchIndex);
        if (!menuEntry)
            goto notfound;
        if (menuPage == *((unsigned char *)menuEntry + 0xa)) {
            *entryIndex = searchIndex;
            return menuEntry;
        }
        searchIndex++;
    }
notfound:
    return NULL;
}
