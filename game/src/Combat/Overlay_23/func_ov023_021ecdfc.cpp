#include <globaldefs.h>
#include "Graphics/BGLayer.h"

struct BGLayer_0204b010;

struct BGLayer_0204b8d0;

struct Struct_ov023_021ecdfc {
    char unknown_0_[0x64];
    char unknown_64_[0x400 - 0x64];
    char unknown_400_[0x38];
    unsigned short flags_438_;
    char unknown_43a_[0x43d - 0x43a];
    unsigned char objIdx_43d_;
    char unknown_43e_[0];
    short sourceTileY_43e_;
    short destTileX_440_;
    short destTileOffsetY_442_;
    short width_444_;
    short sourceEndTileY_446_;
};

// USA: DrawAccoladeBanner_ov023_021ecdfc
extern "C" ARM void DrawAccoladeBanner_ov023_021ecdfc(struct Struct_ov023_021ecdfc* display) {
    if ((display->flags_438_ & 0x40) != 0 || (display->flags_438_ & 0x200) != 0) {
        ((BGLayer*)((struct BGLayer_0204b010*)&display->unknown_64_))->PrepareIndexBuffer((void*)(NULL));

        short sourceTileY = display->sourceTileY_43e_;
        short destTileY = display->destTileOffsetY_442_ + sourceTileY;
        short height = display->sourceEndTileY_446_ - sourceTileY;
        ((BGLayer*)((struct BGLayer_0204b8d0*)&display->unknown_64_))->BlitSpriteByIndex(display->objIdx_43d_, 0, sourceTileY, display->destTileX_440_, destTileY, display->width_444_, height, 0xffff);

        ((BGLayer*)(&display->unknown_64_))->CleanIndexBufferCache((const void*)(NULL));
    }
}
