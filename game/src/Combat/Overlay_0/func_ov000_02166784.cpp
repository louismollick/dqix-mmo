#include <globaldefs.h>
#include "NitroSDK/Cache.h"
#include "NitroSDK/Graphics3D/Graphics3D.h"

extern "C" int _ZN7Model3D7GetTEX0Ev(void* arg0);
struct Struct_ov000_02161c0c_3;
extern "C" int func_ov000_021673e0(struct Struct_ov000_02161c0c_3* arg0);
extern "C" void _ZN8Object3D23SetTexturePaletteOffsetEj(unsigned char* arg0, int arg1);
struct Nitro3DTextureSet;
int StageTexFilePaletteData(Nitro3DTextureSet volatile*, bool);

// USA: StageEnemyTexturePalette_ov000_02166784
extern "C" ARM void StageEnemyTexturePalette_ov000_02166784(struct Struct_ov000_02161c0c_3* battleScene, unsigned char* enemyModel, unsigned char* enemy) {
    int combatantIndex = *(short*)(enemy + 0x4);
    int enemySlot = combatantIndex - 0xc0;
    void* textureSet;
    int paletteOffset;
    if (enemySlot < 0) return;
    if (enemySlot > 0xc7) return;
    textureSet = *(void**)(enemyModel + 0x8);
    if (!textureSet) return;
    textureSet = (void*)_ZN7Model3D7GetTEX0Ev(textureSet);
    if (!textureSet) return;
    paletteOffset = func_ov000_021673e0(battleScene);
    {
        unsigned short paletteUnitCount = *(unsigned short*)((char*)textureSet + 0x30);
        int paletteDataOffset = *(int*)((char*)textureSet + 0x38);
        CleanInvalidateCacheRange((const void*)((char*)textureSet + paletteDataOffset), paletteUnitCount << 3);
        Nitro3D_StoreTexturePaletteVRAMOffsets((Nitro3DTextureSet*)(textureSet), paletteOffset);
        StageTexFilePaletteData((Nitro3DTextureSet volatile*)textureSet, 1);
        _ZN8Object3D23SetTexturePaletteOffsetEj(enemy, paletteOffset);
    }
}
