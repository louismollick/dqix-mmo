#include <globaldefs.h>

struct Struct_020278a4 {
    int id_0_;
    char unknown_4_[0x20];
};

struct Struct_020278a4_2 {
    char unknown_0_[0x20];
    struct Struct_020278a4* pImages_20_;
    int imageCount_24_;
};

// USA: FindMinimapImageIndex_020278a4
extern "C" ARM int FindMinimapImageIndex_020278a4(struct Struct_020278a4_2* subScreenDisplay, int imageId) {
    int i;
    for (i = 0; i < subScreenDisplay->imageCount_24_; i++) {
        if (imageId == subScreenDisplay->pImages_20_[i].id_0_) {
            return i;
        }
    }
    return -1;
}
