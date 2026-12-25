#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "World/Object3D.h"
#include <globaldefs.h>
#include "Resource/Brightness.h"
#include "Graphics/TextureArena.h"

extern "C" {
void _ZN13SafeAllocator5ResetEv(void *);
void SetObject3DPositionFromVector_02059f38(void *, void *);
void SetObject3DPosition_020407b4(void *, int, int, int);
int IsQuestersRestLobbyZone_02098210(int, int);
unsigned short *GetZone3D_02012fe4(void);
}

#if defined(jpn)
#define data_ov003_0217fdfa data_ov003_0217e613
#endif
extern const char data_ov003_0217fdfa[];
extern const char gAbbeyEffectAnimationName_ov003_0217fe16[];

struct Struct_ov003_02158754 {
    char unknown_0_[2];
    short modelId_2_;
};

struct Struct_ov003_02158754_2 {
    char unknown_0_[4];
    short memberIndex_4_;
};

struct Struct_ov003_02158754_3 {
    void *pAllocators_0_;
    char unknown_4_[0x100 - 4];
#if defined(jpn)
    char unknown_100_[0xf3];
#else
    char unknown1_100_[0xf7];
#endif
    signed char memberIndex_1f7_;
    char unknown_1f8_[0x208 - 0x1f8];
    unsigned char effectLoadStep_208_;
    char unknown_209_[3];
    int effectTaskID_20c_;
    char textureArena_210_[0x280 - 0x210];
    char effect_280_[0x32c - 0x280];
    int isEffectVisible_32c_;
};

#if defined(jpn)
enum { Enum_ov003_02158754_716 = 0x27c, Enum_ov003_02158754_2112 = 0x860 };
#else
enum { Enum_ov003_02158754_716 = 0x2cc, Enum_ov003_02158754_2112 = 0x840 };
#endif

// USA: UpdateAbbeyEffectLoad_ov003_02158754
extern "C" ARM int UpdateAbbeyEffectLoad_ov003_02158754(struct Struct_ov003_02158754_3 *abbey) {
    BackgroundLoader *backgroundLoader = BackgroundLoader::GetInstance();
    if (abbey->effectLoadStep_208_ == 0) {
        backgroundLoader->AddFence();
        abbey->effectTaskID_20c_  = backgroundLoader->QueueLoadFile(data_ov003_0217fdfa, 0);
        abbey->effectLoadStep_208_ = abbey->effectLoadStep_208_ + 1;
    } else if (abbey->effectLoadStep_208_ == 1) {
        if (backgroundLoader->GetTaskStatus(abbey->effectTaskID_20c_) == 0) {
            return 0;
        }
        void *chrFileData        = 0;
        unsigned int chrFileSize = 0;
        backgroundLoader->GetLoadedFileByID(abbey->effectTaskID_20c_, &chrFileData, &chrFileSize);
        char *gameResources = (char *) GetGameResources();
        ((TextureArena*)(gameResources + Enum_ov003_02158754_716))->CreateDescendant((TextureArena*)(abbey->textureArena_210_));
        _ZN13SafeAllocator5ResetEv((char *) abbey->pAllocators_0_ + 0x8c);
        ((TextureArena*)(abbey->textureArena_210_))->Reset();
        ((TextureArena*)(abbey->textureArena_210_))->Restore();
        Object3D *effect = (Object3D *) abbey->effect_280_;
        effect->Initialize();
        ObjectArchiveLoadInfo loadInfo;
        loadInfo.fileData  = chrFileData;
        loadInfo.unk_8     = chrFileSize;
        loadInfo.allocator = (SafeAllocator *) ((char *) abbey->pAllocators_0_ + 0x8c);
        loadInfo.unk_10    = 1;
        effect->LoadFromCHRArchive(&loadInfo);
        GameState *gameState         = GameState::GetInstance();
        Object3D *partyMember          = (Object3D *) gameState->GetPartyMemberByIndex(abbey->memberIndex_1f7_);
        struct Struct_ov003_02158754 *partObject = (struct Struct_ov003_02158754 *) gameState->GetGameObjectByIndex(abbey->memberIndex_1f7_ * 0xc + 0x14);
        unsigned short *zone     = GetZone3D_02012fe4();
        unsigned int currentZoneID       = zone[0];
        if (partyMember->IsVisible() && partyMember->GetInheritedAlpha() != 0 && currentZoneID != 10000) {
            if (TestFlags04((GameResources*)gameResources, 4) == 0 || ((struct Struct_ov003_02158754_2 *) partyMember)->memberIndex_4_ == 0) {
                SetObject3DPositionFromVector_02059f38(effect, (char *) partyMember + 0x44);
                const Vector3fix &scale = partyMember->GetScale();
                effect->SetScale(&scale);
                effect->MaybeSetRegularAnimation(gAbbeyEffectAnimationName_ov003_0217fe16, 9);
                effect->EnableFlag(0x40000);
            } else {
                if (partObject != 0 && IsQuestersRestLobbyZone_02098210((int) ((char *) zone + Enum_ov003_02158754_2112), currentZoneID) != 0) {
                    if (partObject->modelId_2_ == 0x2347 || partObject->modelId_2_ == 0x2348 || partObject->modelId_2_ == 0x2349) {
                        if (partObject->modelId_2_ == 0x2347) {
                            SetObject3DPosition_020407b4(effect, 0x2347 - 0x2200, 0x266, -13230);
                        } else if (partObject->modelId_2_ == 0x2348) {
                            SetObject3DPosition_020407b4(effect, -7823, 0x266, -13230);
                        } else if (partObject->modelId_2_ == 0x2349) {
                            SetObject3DPosition_020407b4(effect, 0x2d70, 0x266, -13230);
                        }
                        const Vector3fix &scale = partyMember->GetScale();
                        effect->SetScale(&scale);
                        effect->MaybeSetRegularAnimation(gAbbeyEffectAnimationName_ov003_0217fe16, 9);
                        effect->EnableFlag(0x40000);
                    }
                }
            }
        } else {
            effect->EnableFlag(1);
        }
        ((TextureArena*)(abbey->textureArena_210_))->Save();
        abbey->isEffectVisible_32c_ = 1;
        backgroundLoader->RemoveTask(abbey->effectTaskID_20c_);
        abbey->effectTaskID_20c_  = -1;
        abbey->effectLoadStep_208_ = 0;
        return 1;
    }
    return 0;
}
