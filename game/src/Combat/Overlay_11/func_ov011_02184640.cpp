#include <globaldefs.h>
#include "Graphics/TextureArena.h"

struct MenuTextureNode_ov011_02184374;
extern "C" void InitMenuTextureNode_ov011_02184374(MenuTextureNode_ov011_02184374* node);

struct TextureVRAMArea_0203d028;

struct TextureVRAMArea_02015ef4_5;

// USA: InitMenuTextureArena_ov011_02184640
extern "C" ARM void InitMenuTextureArena_ov011_02184640(char* menu, char* parentArena) {
    InitMenuTextureNode_ov011_02184374((MenuTextureNode_ov011_02184374*)(menu + 0x20));
    ((TextureArena*)((TextureVRAMArea_0203d028*)parentArena))->Reset();
    ((TextureArena*)((TextureVRAMArea_02015ef4_5*)parentArena))->CreateDescendant((TextureArena*)((TextureVRAMArea_02015ef4_5*)(menu + 0x24)));
}
