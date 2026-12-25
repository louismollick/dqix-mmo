#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov020_0218d8d8_1136 = 0x400 };
#else
enum { Enum_ov020_0218d8d8_1136 = 0x470 };
#endif

#include "Memory/SafeAllocator.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);
extern "C" unsigned char GetGameMode_0200fb9c(char* gameState);

struct MusicManager_02109bf4_4;
extern "C" void StopMusic_0209c678(struct MusicManager_02109bf4_4* manager, int fadeDuration);

struct Struct_02109bf4_3;
extern "C" void ResetMusic_0209c20c(struct Struct_02109bf4_3* manager);

struct SoundEffectManager_0205e8ec;
extern "C" void ResetSoundEffects_0205e8ec(struct SoundEffectManager_0205e8ec* manager);

extern AllocatorUnion gMainHeap_02114e20;
extern char gMusicManager_02109bf4;
extern char gSoundEffectManager_02108760;

struct Struct_ov020_0218b710_3 {
    char unknown_0_[Enum_ov020_0218d8d8_1136];
    SafeAllocator allocator_470_;
};

// USA: DestroyBootScene_ov020_0218d8d8
extern "C" ARM void DestroyBootScene_ov020_0218d8d8(struct Struct_ov020_0218b710_3* scene) {
    GameState* gameState = GameState::GetInstance();
    SignedAllocatorHeader* block = scene->allocator_470_.GetSignedAllocator();
    scene->allocator_470_.Destroy();
    func_02012da4(&gMainHeap_02114e20, block);
    if (GetGameMode_0200fb9c((char*)gameState) == 2) {
        return;
    }
    StopMusic_0209c678((struct MusicManager_02109bf4_4*)&gMusicManager_02109bf4, 0);
    ResetMusic_0209c20c((struct Struct_02109bf4_3*)&gMusicManager_02109bf4);
    ResetSoundEffects_0205e8ec((struct SoundEffectManager_0205e8ec*)&gSoundEffectManager_02108760);
}
