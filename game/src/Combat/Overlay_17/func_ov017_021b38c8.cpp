#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "std_library_functions.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct Struct_02052e2c;
struct Struct_ov017_021b38c8_2 { char textureArena_0_[0x70]; };
struct Struct_ov017_021b38c8_3 { Struct_ov017_021b38c8_2 textureArenas_0_[0x15]; Struct_ov017_021b38c8_2 nonPartyTextureArena_930_; };
struct ItemData_0206f81c_8 { char unknown_0_[0x18]; short itemId_18_; char unknown_1a_[6]; };
struct PartyMemberData_0206f81c { char unknown_0_[0x194]; ItemData_0206f81c_8 equipment_194_[11]; };
struct Struct_ov017_021b38c8_4 {
    unsigned short unknown_0_, slotIndex_2_; SafeAllocator allocators_4_[11];
    char unknown_e0_[0x52c - 0xe0]; SafeAllocator animationAllocator_52c_, extraAnimationAllocator_540_;
};
struct Struct_ov017_021b38c8_5 {
#if defined(jpn)
    char unknown_0_[0x148];
#else
    char unknown1_0_[0x154];
#endif
    Struct_ov017_021b38c8_4* unknown_154_;
    Struct_ov017_021b38c8_4* inline_ov017_021b38c8_2() { return unknown_154_; }
};
struct Struct_ov017_021b38c8_6 { char unknown_0_[8]; short armItemId_8_; char unknown_a_[0x18-0xa]; short widthScale_18_, heightScale_1a_; };
struct Struct_ov017_021b38c8 {
    char unknown_0_[8]; short memberIndex_8_; char unknown_a_;
    unsigned char loadFlags_b_;
    char unknown_c_[4]; int loadTaskIds_10_[11]; int animationLoadTaskId_3c_; int unknown_40_; int extraAnimationLoadTaskId_44_;
};
extern "C" PartyMemberData_0206f81c* func_02053c6c(unsigned char*);
extern "C" Struct_ov017_021b38c8_6* GetAppearance_02052e2c(Struct_02052e2c*);
extern "C" void InitPartyMemberSlotTextureArenas_020543ec(char*, char*);
extern "C" void GetPartyMemberModelParts_02072afc(int, int*, short*);
extern "C" ItemData_0206f81c_8* FindEquippedItem_02083554(PartyMemberData_0206f81c*, int);
extern "C" int FormatPartyMemberPartFileName_02072e94(char*, int, int, ItemData_0206f81c_8*, ItemData_0206f81c_8*);
extern "C" void FormatPartyMemberAnimationNames_02072d58(int, char*, char*);
#if defined(jpn)
#define data_ov017_021d7a38 data_ov017_021d8188
#endif
extern const char* data_ov017_021d7a38[2];
extern char gCharacterAnimationVariantFileNameFormat_ov017_021d7ace[], gCharacterAnimationFileNameFormat_ov017_021d7ad6[];
static inline int inline_ov017_021b38c8(int arg0, int arg1) { return (int)(((long long)arg0 * arg1 + 0x800) >> 12); }

// USA: QueuePartyMemberModelFiles_ov017_021b38c8
extern "C" ARM int QueuePartyMemberModelFiles_ov017_021b38c8(Struct_ov017_021b38c8* task) {
    SafeAllocator* allocators;
    ItemData_0206f81c_8* equipment;
    GameState* gameState = GameState::GetInstance();
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    GameObject* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, task->memberIndex_8_);
    if (!partyMemberBase) return 0;
    Struct_ov017_021b38c8_4* modelMemory = ((Struct_ov017_021b38c8_5*)partyMemberBase)->inline_ov017_021b38c8_2();
    if (!modelMemory) return 0;
    PartyMemberData_0206f81c* memberData = func_02053c6c((unsigned char*)partyMemberBase);
    if (!memberData) return 0;
    Struct_ov017_021b38c8_6* appearance = GetAppearance_02052e2c((Struct_02052e2c*)partyMemberBase);
    if (!appearance) return 0;
    if (!partyMemberBase->obj3D_.pModel_) {
        GameResources* gameResources = GetGameResources();
        int isPartySlot = 0;
        if (task->memberIndex_8_ >= 0 && task->memberIndex_8_ <= 3) isPartySlot = 1;
        char* textureArena;
        if (!isPartySlot) {
            Struct_ov017_021b38c8_3* textureArenas = (Struct_ov017_021b38c8_3*)gameResources->unknown_2cc_;
            textureArena = textureArenas->nonPartyTextureArena_930_.textureArena_0_;
        } else {
            Struct_ov017_021b38c8_3* textureArenas = (Struct_ov017_021b38c8_3*)gameResources->unknown_2cc_;
            textureArena = textureArenas->textureArenas_0_[modelMemory->slotIndex_2_ + 1].textureArena_0_;
        }
        InitPartyMemberSlotTextureArenas_020543ec((char*)modelMemory, textureArena);
    }
    int partObjectIndices[11];
    short partModelIds[12];
    GetPartyMemberModelParts_02072afc(task->memberIndex_8_, partObjectIndices, partModelIds);
    GameObject* part = gameState->GetGameObjectByIndex(partObjectIndices[7]);
    if (part && partModelIds[7] != part->obj3D_.unknown_2_) {
        GameObject* texturedPart = gameState->GetGameObjectByIndex(partObjectIndices[3]);
        GameObject* textureSourcePart = gameState->GetGameObjectByIndex(partObjectIndices[4]);
        if (texturedPart) texturedPart->obj3D_.unknown_2_ = -1;
        if (textureSourcePart) textureSourcePart->obj3D_.unknown_2_ = -1;
    }
    part = gameState->GetGameObjectByIndex(partObjectIndices[1]);
    if (part && partModelIds[1] != part->obj3D_.unknown_2_) {
        part = gameState->GetGameObjectByIndex(partObjectIndices[0]);
        if (part) part->obj3D_.unknown_2_ = -1;
    }
    if (partModelIds[0] != partyMemberBase->obj3D_.unknown_2_ && appearance->armItemId_8_ < 0) {
        part = gameState->GetGameObjectByIndex(partObjectIndices[5]);
        if (part) part->obj3D_.unknown_2_ = -1;
    }
    int isAnimationReloadNeeded = task->loadFlags_b_ & 2;
    part = gameState->GetGameObjectByIndex(partObjectIndices[8]);
    if (part && partModelIds[8] != part->obj3D_.unknown_2_) isAnimationReloadNeeded = 1;
    int isFenceNeeded;
    int isFullReload = task->loadFlags_b_ & 1;
    task->loadFlags_b_ &= ~1;
    int hasQueuedLoad = 0;
    isFenceNeeded = 1;
    FindEquippedItem_02083554(memberData, partModelIds[7]);
    equipment = memberData->equipment_194_;
    allocators = modelMemory->allocators_4_;
    for (int i = 0; i < 11; i++) {
        GameObject* part = gameState->GetGameObjectByIndex(partObjectIndices[i]);
        if (!part) continue;
        if (!isFullReload) {
            int partModelId = partModelIds[i];
            int loadedModelId = part->obj3D_.unknown_2_;
            if (partModelId == loadedModelId) continue;
        }
        part->obj3D_.unknown_2_ = partModelIds[i];
        if (partModelIds[i] < 0) continue;
        ItemData_0206f81c_8* equippedItem = FindEquippedItem_02083554(memberData, partModelIds[i]);
        if (!equippedItem) continue;
        char fileName[0x80];
        if (!FormatPartyMemberPartFileName_02072e94(fileName, task->memberIndex_8_, i, equippedItem, equipment)) {
            part->obj3D_.Initialize();
            part->obj3D_.unknown_2_ = partModelIds[i];
            continue;
        }
        part->obj3D_.Destroy();
        allocators[i].Reset();
        if (isFenceNeeded) { loader->AddFence(); isFenceNeeded = 0; }
        task->loadTaskIds_10_[i] = loader->QueueLoadFileInGP2(data_ov017_021d7a38[0], fileName, &allocators[i]);
        if ((unsigned int)i <= 1) {
            int heightScale = appearance->heightScale_1a_;
            short horizontalScale = 0.065f * (float)inline_ov017_021b38c8(heightScale, appearance->widthScale_18_);
            short verticalScale = 0.065f * (float)heightScale;
            part->obj3D_.SetScale(horizontalScale, verticalScale, horizontalScale);
            isAnimationReloadNeeded = 1;
        } else if (i == 2 || i == 3 || (unsigned int)(i - 7) <= 2) {
            int scaleX = fix32_Divide(0x1000, inline_ov017_021b38c8(appearance->heightScale_1a_, appearance->widthScale_18_));
            int scaleY = fix32_Divide(0x1000, appearance->heightScale_1a_);
            int scaleZ = scaleX;
            if (i == 2 || i == 3 || i == 7) {
                int halvedHeightScale = appearance->heightScale_1a_ - ((appearance->heightScale_1a_ - 0x1000) >> 1);
                scaleX = inline_ov017_021b38c8(scaleX, halvedHeightScale);
                scaleY = inline_ov017_021b38c8(scaleY, halvedHeightScale);
                scaleZ = inline_ov017_021b38c8(scaleZ, halvedHeightScale);
            }
            part->obj3D_.SetScale(scaleX, scaleY, scaleZ);
        }
        if (i == 8 || i == 1) isAnimationReloadNeeded = 1;
        hasQueuedLoad = 1;
    }
    if (isAnimationReloadNeeded) {
        char animationName[0x28];
        char extraAnimationName[0x28];
        char animationFileName[0x50];
        FormatPartyMemberAnimationNames_02072d58(task->memberIndex_8_, animationName, extraAnimationName);
        if (task->loadFlags_b_ & 4) {
            animationName[0] = 'm';
            sprintf(animationFileName, gCharacterAnimationVariantFileNameFormat_ov017_021d7ace, animationName);
            task->loadFlags_b_ &= ~4;
        } else sprintf(animationFileName, gCharacterAnimationFileNameFormat_ov017_021d7ad6, animationName);
        partyMemberBase->obj3D_.RemoveAllAnimationPackages();
        modelMemory->animationAllocator_52c_.Reset();
        modelMemory->extraAnimationAllocator_540_.Reset();
        task->animationLoadTaskId_3c_ = loader->QueueLoadFileInGP2(data_ov017_021d7a38[1], animationFileName, &modelMemory->animationAllocator_52c_);
        sprintf(animationFileName, gCharacterAnimationFileNameFormat_ov017_021d7ad6, extraAnimationName);
        task->extraAnimationLoadTaskId_44_ = loader->QueueLoadFileInGP2(data_ov017_021d7a38[1], animationFileName, 0);
        hasQueuedLoad = 1;
    }
    return hasQueuedLoad;
}
