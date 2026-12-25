#include <globaldefs.h>
#include "Graphics/TextureArena.h"

struct TextureVRAMArea_0203d028;


struct Struct_ov005_02155d6c {
    char unknown_0_[0x70];
};

struct Struct_ov005_02153954 {
    char unknown_0_[0x294];
    Struct_ov005_02155d6c unknown_294_;
    Struct_ov005_02155d6c cellTextureArenas_304_[24];
    Struct_ov005_02155d6c draggedItemTextureArena_d84_;
};

// USA: InitEquipMenuUITextureArenas_ov005_02153b20
extern "C" ARM void InitEquipMenuUITextureArenas_ov005_02153b20(Struct_ov005_02153954* equipMenuUI) {
    for (int i = 0; i < 24; i++) {
        ((TextureArena*)(&equipMenuUI->cellTextureArenas_304_[i]))->Initialize(0x120, 0x20);
        ((TextureArena*)((struct TextureVRAMArea_0203d028*)&equipMenuUI->cellTextureArenas_304_[i]))->Reset();
    }
    ((TextureArena*)(&equipMenuUI->draggedItemTextureArena_d84_))->Initialize(0x120, 0x20);
    ((TextureArena*)((struct TextureVRAMArea_0203d028*)&equipMenuUI->draggedItemTextureArena_d84_))->Reset();
    ((TextureArena*)(&equipMenuUI->unknown_294_))->Initialize(0x3000, 0x400);
    ((TextureArena*)((struct TextureVRAMArea_0203d028*)&equipMenuUI->unknown_294_))->Reset();
}
