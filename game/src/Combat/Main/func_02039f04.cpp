#include <globaldefs.h>
#include "Filesystem/FileIO.h"
#include "Graphics/SPRSprite.h"


struct Struct_02039f04 {
    const char* pInnerFilePath_0_;
    void* pSprite_4_;
};

union Struct_020e7844 {
    unsigned int words_0_[20];
    struct Struct_02039f04 entries_0_[10];
};

extern const union Struct_020e7844 data_020e7844;

// USA: LoadBattleNumberPopupSprites_02039f04
extern "C" ARM void LoadBattleNumberPopupSprites_02039f04(char* popups, int allocator, const void* narcBuffer) {
    union Struct_020e7844 spriteTable;
    int i;

    spriteTable = data_020e7844;

    spriteTable.entries_0_[0].pSprite_4_ = popups + 0x000;
    spriteTable.entries_0_[1].pSprite_4_ = popups + 0x088;
    spriteTable.entries_0_[2].pSprite_4_ = popups + 0x110;
    spriteTable.entries_0_[3].pSprite_4_ = popups + 0x198;
    spriteTable.entries_0_[4].pSprite_4_ = popups + 0x220;
    spriteTable.entries_0_[5].pSprite_4_ = popups + 0x2a8;
    spriteTable.entries_0_[6].pSprite_4_ = popups + 0x330;
    spriteTable.entries_0_[7].pSprite_4_ = popups + 0x3b8;
    spriteTable.entries_0_[8].pSprite_4_ = popups + 0x440;
    spriteTable.entries_0_[9].pSprite_4_ = popups + 0x4c8;

    for (i = 0; i < 10; i++) {
        unsigned int fileSize = 0;
        const void* fileData = 0;
        void* sprite;
        GetFileInNarc(narcBuffer, spriteTable.entries_0_[i].pInnerFilePath_0_, &fileData, &fileSize, 0);
        sprite = spriteTable.entries_0_[i].pSprite_4_;
        ((SPRSprite*)(sprite))->LoadFromSPR((const void*)(fileData), (SafeAllocator*)(allocator));
        *(int*)sprite = 0x3e;
    }
}
