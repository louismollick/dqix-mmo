#include <globaldefs.h>
#include "World/ZoneLootableRecord.h"
#include "Graphics/SPRSprite.h"
#include "Graphics/TextureArena.h"

struct TextureVRAMArea_0203d028;
struct Struct_02012fa4;

struct Struct_ov005_021556e4_2 {
	char unknown_0_[4];
	struct TextureVRAMArea_0203d028* pTextureArena_4_;
	struct Struct_02012fa4* pItemSprite_8_;
	char unknown_c_[0x18 - 0xc];
	short loadedItemId_18_;
};

// USA: ReleaseEquipMenuCellSprite_ov005_02155d38
extern "C" ARM void ReleaseEquipMenuCellSprite_ov005_02155d38(Struct_ov005_021556e4_2* cell) {
	if (cell->pTextureArena_4_) ((TextureArena*)(cell->pTextureArena_4_))->Reset();
	if (cell->pItemSprite_8_) ((SPRSprite*)(cell->pItemSprite_8_))->Release();
	cell->loadedItemId_18_ = -1;
}
