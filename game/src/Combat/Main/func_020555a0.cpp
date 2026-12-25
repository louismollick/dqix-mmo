#include <globaldefs.h>
#include "Graphics/TextureArena.h"

extern "C" void LoadEffectResourceArchive_020553ec(void* effect, int effectId, int allocator, int fileData, int fileSize);

struct Struct_020555a0 {
    int id_0_;
    int pAllocator_4_;
    char* pTextureArena_8_;
    int pFileData_c_;
    int fileSize_10_;
};

// USA: LoadPendingEffectResource_020555a0
extern "C" ARM void LoadPendingEffectResource_020555a0(struct Struct_020555a0* effect) {
    if (effect->pAllocator_4_ != 0 && effect->pFileData_c_ != 0 && effect->fileSize_10_ != 0 && effect->pTextureArena_8_ != 0) {
        ((TextureArena*)(effect->pTextureArena_8_))->Restore();
        LoadEffectResourceArchive_020553ec(effect, effect->id_0_, effect->pAllocator_4_, effect->pFileData_c_, effect->fileSize_10_);
        ((TextureArena*)(effect->pTextureArena_8_))->Save();
    }
    effect->pTextureArena_8_ = 0;
    effect->pFileData_c_ = 0;
    effect->fileSize_10_ = 0;
}
