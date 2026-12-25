#include <globaldefs.h>
#include "Graphics/itcm/VRAMStaging.h"
#include "Graphics/TextureArena.h"
#include "NitroSDK/VRAMAllocation.h"

extern "C" int func_0204027c(void* arg0, int arg1, int arg2, int arg3, int arg4);


struct NPCSpriteCache_02040468;
struct Struct_0203f02c {
    char unknown_0_[0x1c];
    int paletteColorCount_1c_;
    void* pPaletteColors_20_;
    int paletteVRAMOffset_24_;
    char unknown_28_[0xc];
    int largestTextureSize_34_;
};
extern "C" struct Struct_0203f02c* GetNPCSpriteSlot_02040468(struct NPCSpriteCache_02040468* spriteCache, int slotIndex);

int CancelVRAMStagingOperation(int value);
int StageMemoryToVRAM(VRAMSubregion subregion, const void* data, unsigned int offset,
    unsigned int length, bool highPriority, bool allocateStagingSpace);

struct Struct_0203d028_14 {
    struct NPCSpriteCache_02040468* pSpriteCache_0_;
    char unknown_4_[0x24];
    short slotIndex_28_;
    char unknown_2a_[0x22];
    int textureVRAMOffset_4c_;
    char unknown_50_[0xa];
    short paletteStagingTaskID_5a_;
};

// USA: LoadNPCSprite_0203f02c
extern "C" ARM void LoadNPCSprite_0203f02c(struct Struct_0203d028_14* sprite, int spriteFileName, int allocator, char* textureArena, int fileData, int fileSize) {
    ((TextureArena*)(textureArena))->Restore();

    int slotIndex;
    if (fileData) {
        slotIndex = func_0204027c(sprite->pSpriteCache_0_, spriteFileName, allocator, fileData, fileSize);
    } else {
        slotIndex = func_0204027c(sprite->pSpriteCache_0_, spriteFileName, allocator, 0, 0);
    }
    sprite->slotIndex_28_ = slotIndex;

    struct Struct_0203f02c* slot = GetNPCSpriteSlot_02040468(sprite->pSpriteCache_0_, sprite->slotIndex_28_);
    if (slot != NULL) {
        int textureImageHandle = ((int)FrameAllocateTextureImageVRAM(slot->largestTextureSize_34_, 0, 0));
        sprite->textureVRAMOffset_4c_ = ((unsigned int)textureImageHandle << 16) >> 13;
        CancelVRAMStagingOperation(sprite->paletteStagingTaskID_5a_);
        sprite->paletteStagingTaskID_5a_ = StageMemoryToVRAM(VRAMSubregion_TexturePalette, slot->pPaletteColors_20_, slot->paletteVRAMOffset_24_, slot->paletteColorCount_1c_ << 1, false, false);
    }

    ((TextureArena*)(textureArena))->Save();
}
