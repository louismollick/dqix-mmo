#include <globaldefs.h>
#include "Graphics/TextureArena.h"

struct TextureVRAMArea_0203d028;

struct Struct_020e7ce0 { int space_0_; int unknown_4_; };
extern struct Struct_020e7ce0 gPartyMemberSlotTextureArenaSizes_020e7ce0[];
extern struct Struct_020e7ce0 data_020e7ce4[];

// USA: InitPartyMemberSlotTextureArenas_020543ec
extern "C" ARM void InitPartyMemberSlotTextureArenas_020543ec(char* slot, char* textureArena) {
    int i;
    ((TextureArena*)((struct TextureVRAMArea_0203d028*)textureArena))->Reset();
    ((TextureArena*)(textureArena))->Restore();
    for (i = 0; i < 10; i++) {
        ((TextureArena*)(slot + 0xcc + i * 0x70))->Initialize(gPartyMemberSlotTextureArenaSizes_020e7ce0[i].space_0_, data_020e7ce4[i].space_0_);
    }
    ((TextureArena*)(slot + 0x168 + 0x400))->Initialize(0x240, 0x20);
    ((TextureArena*)(textureArena))->Save();
}
