#include <globaldefs.h>
#if defined(jpn)
#define REGION_LAYOUT(j,u) j
#define data_ov005_0215cd68 data_ov005_0215e148
#else
#define REGION_LAYOUT(j,u) u
#endif
#include "Memory/SafeAllocator.h"
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Resource/Brightness.h"
#include "Filesystem/FileIO.h"
#include "Graphics/BGLayer.h"
#include "Graphics/SPRSprite.h"
#include "Graphics/TextureArena.h"
#include "Resource/PAC.h"
#include "Resource/StringList.h"

extern "C" int GetResources_0200fb8c(int*);
extern "C" void InitEquipMenuCells_ov005_02155424(void* equipMenuUI);
extern "C" void func_ov005_02155544(void* arg0);
extern "C" void FillEquipMenuItemGrid_ov005_021555c0(void* equipMenuUI);
extern "C" void InitEquipMenuKeyCursor_ov005_021571d0(void* equipMenuUI);
extern "C" char* GetMessageWindow_020421a0();
extern "C" void Set3DClearColorAndDepth_020c5588(int color, int alpha, int depth, int polygonId, int isFogEnabled);
extern "C" int* GetBGVRAMManager_0203b628();
extern "C" void ReserveFirstBGTile_0203b678(int* bgVRAMManager, int isSubScreen, int bgIndex);
extern "C" void ResetBGVRAMManager_0203b66c(char*);
extern "C" void ResetBGVRAMManager_0203b634(char*);
struct BGLayer_02020cb8_5;
struct BGLayer_0204b12c;
struct BGLayer_0204af38;
extern "C" void ColorEffect_ConfigureAlphaBlend(unsigned int* out, unsigned char a, unsigned char b, unsigned char c, int d);
struct Struct_0201099c_3;
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;
struct BGLayer_02020cb8_2;
struct BGLayer_0204b8d0;
struct TextWindow_0204c7a8;
extern "C" void SetTextWindowBuffers_0204c7a8(TextWindow_0204c7a8*, SafeAllocator*, int, unsigned int);
struct TextWindow_0205cf78_2;
struct TextWindowManager_0205cf78;
extern "C" void SetTextWindowArray_0205cf78(TextWindowManager_0205cf78*, TextWindow_0205cf78_2*, unsigned char);
struct Struct_02000c9c_8;
extern "C" int func_0200fb08(Struct_02000c9c_8*);
struct ItemSortList_ov002_0215505c_2;
extern "C" void ClearItemSortList_ov023_021e1318(ItemSortList_ov002_0215505c_2*);
extern "C" void LoadItemSortList_ov023_021e133c(void* sortList, void* allocator, int scriptData, int scriptSize, int idFilter, short idFilterCount);
extern "C" void SetSelectionFrameTargetPosition_ov005_02154d18(void* frame, int x, int y);
extern "C" void SetSelectionFramePosition_ov005_02154d34(void* frame, int x, int y);
extern "C" void SetSelectionFrameTargetSize_ov005_02154d50(void* frame, int width, int height);
extern "C" void SetSelectionFrameSize_ov005_02154d7c(void* frame, int width, int height);
extern "C" char* GetEquipMenu_ov017_021a193c(int*);
extern "C" void LoadPartyMemberColors_020dc7e8(int destination, int partyMemberIndex);
extern "C" void InitItemInfoPanel_ov023_021dc134(void* panel, int itemId, int isEmbedded);
extern "C" void AllocateItemInfoPanelBuffers_ov023_021dbfd0(void* panel, void* allocator);

extern char data_ov005_0215cdb4[];
extern char data_ov005_0215cdcd[];
extern unsigned int data_ov005_0215cd68[3];
extern char data_ov005_0215cddd[];
extern char data_ov005_0215cdf3[];
#if defined(jpn)
extern char data_ov005_0215e194[];
extern char data_ov005_0215e1ad[];
void* LoadFileIntoMemory(const char* path, void* archive, unsigned int* size);
#endif

struct Struct_ov005_0215436c {
    char unknown_0_[0x1c];
    unsigned char isSubScreen_1c_0_ : 4;
    unsigned char bgIndex_1c_4_ : 4;
    char unknown_1d_[3];
};

union Struct_ov005_0215436c_2 {
    unsigned int flagWord_0_;
    struct {
        unsigned int unknown_0_0_ : 2;
        unsigned int unknown_0_2_ : 1;
        unsigned int unknown_0_3_ : 1;
        unsigned int unknown_0_4_ : 1;
        unsigned int unknown_0_5_ : 1;
        unsigned int unknown_0_6_ : 1;
        unsigned int unknown_0_7_ : 3;
        unsigned int unknown_1_2_ : 1;
        unsigned int unknown_1_3_ : 21;
    } flagBits_0_;
};

struct Struct_ov005_0215436c_3 {
    SafeAllocator bgAllocator_0_;
    char unknown_14_[0x21c - sizeof(SafeAllocator)];
    SafeAllocator stringListAllocator_21c_;
    char unknown_230_[0x244 - 0x21c - sizeof(SafeAllocator)];
    SafeAllocator itemInfoPanelAllocator_244_;
    char unknown_258_[0x258 - 0x244 - sizeof(SafeAllocator)];
    SafeAllocator itemSortListAllocator_258_;
    char unknown_26c_[0x294 - 0x258 - sizeof(SafeAllocator)];
    char menuTextureArena_294_[0xdf4 - 0x294];
    int pItemTable_df4_;
    char stringList_df8_[0xe10 - 0xdf8];
    int pTextBuffer_e10_;
    char unknown_e14_[REGION_LAYOUT(0xe80, 0xe84) - 0xe14];
    Struct_ov005_0215436c bgLayers_e84_[3];
    char windowManager_ee4_[0xf7c - 0xee4];
    Struct_ov005_0215436c* pBGLayers_f7c_;
    char unknown_f80_[0xf96 - 0xf80];
    unsigned char bgLayerCount_f96_;
    char unknown_f97_[0xfa0 - 0xf97];
    char textWindows_fa0_[3][0xe0];
    void* pCharacterData_1240_;
    char itemInfoPanel_1244_[0x128c - 0x1244];
    int pItemTable_128c_;
    char unknown_1290_[REGION_LAYOUT(0x1930 - 0x128c, 0x19b8 - 0x1290)];
    unsigned short panelFlags_19b8_;
    char unknown_19ba_[0x19be - 0x19ba];
    unsigned char memberIndex_19be_;
    char unknown_19bf_[0x19e0 - 0x19bf];
    char itemSortList_19e0_[0x1a30 - 0x19e0];
    unsigned char hasColumnWrap_1a30_;
    char unknown_1a31_[0x1a34 - 0x1a31];
    void* pCorners_1a34_;
    int cornerSize_1a38_[0x1a6c - 0x1a38 >> 2];
    int depth_1a6c_;
    char menuSprites_1a70_[0x2d90 - 0x1a70];
    short itemId_2d90_;
    char unknown_2d92_[0x3da9 - 0x2d92];
    unsigned char equipmentIconStep_3da9_;
    unsigned char bagIconStep_3daa_;
    char unknown_3dab_[0x3db8 - 0x3dab];
    unsigned char mode_3db8_;
    char unknown_3db9_[0x3dc4 - 0x3db9];
    unsigned char step_3dc4_;
    char unknown_3dc5_[3];
    int loadTaskId_3dc8_;
    Struct_ov005_0215436c_2 flags_3dcc_;
};

// USA: LoadEquipMenuUI_ov005_0215436c
extern "C" ARM int LoadEquipMenuUI_ov005_0215436c(Struct_ov005_0215436c_3* equipMenuUI) {
    unsigned int stringFileSize;
    void* innerName;
    void* bgPac;
    unsigned int bgPacSize;
    int innerLength;
    void* spritePac;
    unsigned int spritePacSize;
    void* scriptData;
    unsigned int scriptSize;
    void* innerFiles[REGION_LAYOUT(36, 38)];
    int innerLengths[REGION_LAYOUT(36, 38)];

    if (equipMenuUI->step_3dc4_ == 0xff) {
        return 1;
    }

    GameState* gameState = GameState::GetInstance();
    int gameResources = GetResources_0200fb8c((int*)gameState);
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();

    if (equipMenuUI->step_3dc4_ == 0) {
        InitEquipMenuCells_ov005_02155424(equipMenuUI);
        func_ov005_02155544(equipMenuUI);
        FillEquipMenuItemGrid_ov005_021555c0(equipMenuUI);
        equipMenuUI->flags_3dcc_.flagBits_0_.unknown_0_5_ = 1;
        equipMenuUI->equipmentIconStep_3da9_ = 0;
        equipMenuUI->flags_3dcc_.flagBits_0_.unknown_0_6_ = 1;
        equipMenuUI->bagIconStep_3daa_ = 0;
        equipMenuUI->step_3dc4_++;
    } else if (equipMenuUI->step_3dc4_ == 1) {
        if (equipMenuUI->bagIconStep_3daa_ == 0) {
            equipMenuUI->step_3dc4_++;
        }
    } else if (equipMenuUI->step_3dc4_ == 2) {
#if defined(jpn)
        equipMenuUI->bgAllocator_0_.Reset();
        void* var14 = equipMenuUI->bgAllocator_0_.Allocate(0x2000);
        LoadFileIntoMemory(data_ov005_0215e194, var14, &stringFileSize);
        equipMenuUI->stringListAllocator_21c_.Reset();
        ((StringList*)(equipMenuUI->stringList_df8_))->LoadFromMemory((SafeAllocator*)(&equipMenuUI->stringListAllocator_21c_), (const void*)(var14), stringFileSize);
        equipMenuUI->bgAllocator_0_.Reset();
        equipMenuUI->pTextBuffer_e10_ = *(int*)(GetMessageWindow_020421a0() + 0x28);
#else
        BackgroundLoader::AddLockGlobal();
        BackgroundLoader::FreeAllocationsGlobal();
        void* stringFileData = ExtractFileFromGP2((const char*)(data_ov005_0215cdb4), (const char*)(data_ov005_0215cdcd), (unsigned int*)(&stringFileSize));
        equipMenuUI->stringListAllocator_21c_.Reset();
        ((StringList*)(equipMenuUI->stringList_df8_))->LoadFromMemory((SafeAllocator*)(&equipMenuUI->stringListAllocator_21c_), (const void*)(stringFileData), stringFileSize);
        BackgroundLoader::RemoveLockGlobal();
        equipMenuUI->pTextBuffer_e10_ = *(int*)(GetMessageWindow_020421a0() + 0x5c);
#endif
        Set3DClearColorAndDepth_020c5588(0, 0, 0x7fff, 0, 0);
        SetFlags04((GameResources*)gameResources, 0x800);
        int* bgVRAMManager = GetBGVRAMManager_0203b628();
        ReserveFirstBGTile_0203b678(bgVRAMManager, 0, 1);
        ResetBGVRAMManager_0203b66c((char*)bgVRAMManager);
        ResetBGVRAMManager_0203b634((char*)bgVRAMManager);

        ((BGLayer*)((unsigned char*)&equipMenuUI->bgLayers_e84_[0]))->ConfigureTextMode(0);
        equipMenuUI->bgLayers_e84_[0].isSubScreen_1c_0_ = 0;
        equipMenuUI->bgLayers_e84_[0].bgIndex_1c_4_ = 1;
        ((BGLayer*)(&equipMenuUI->bgLayers_e84_[0]))->SetPriority(3);
        ((BGLayer*)((BGLayer_02020cb8_5*)&equipMenuUI->bgLayers_e84_[0]))->SetOffset(0, 0);
        ((BGLayer*)((BGLayer_0204b12c*)&equipMenuUI->bgLayers_e84_[0]))->AllocateIndexBuffer((SafeAllocator*)(&equipMenuUI->bgAllocator_0_));
        ((BGLayer*)((BGLayer_0204af38*)&equipMenuUI->bgLayers_e84_[0]))->AllocateSprites(6, (SafeAllocator*)(&equipMenuUI->bgAllocator_0_));

        ((BGLayer*)((unsigned char*)&equipMenuUI->bgLayers_e84_[1]))->ConfigureTextMode(0);
        equipMenuUI->bgLayers_e84_[1].isSubScreen_1c_0_ = 0;
        equipMenuUI->bgLayers_e84_[1].bgIndex_1c_4_ = 2;
        ((BGLayer*)(&equipMenuUI->bgLayers_e84_[1]))->SetPriority(2);
        ((BGLayer*)((BGLayer_02020cb8_5*)&equipMenuUI->bgLayers_e84_[1]))->SetOffset(0, 0);
        ((BGLayer*)((BGLayer_0204b12c*)&equipMenuUI->bgLayers_e84_[1]))->AllocateIndexBuffer((SafeAllocator*)(&equipMenuUI->bgAllocator_0_));
        ((BGLayer*)((BGLayer_0204af38*)&equipMenuUI->bgLayers_e84_[1]))->AllocateSprites(9, (SafeAllocator*)(&equipMenuUI->bgAllocator_0_));

        ((BGLayer*)((unsigned char*)&equipMenuUI->bgLayers_e84_[2]))->ConfigureTextMode(0);
        equipMenuUI->bgLayers_e84_[2].isSubScreen_1c_0_ = 0;
        equipMenuUI->bgLayers_e84_[2].bgIndex_1c_4_ = 3;
        ((BGLayer*)(&equipMenuUI->bgLayers_e84_[2]))->SetPriority(0);
        ((BGLayer*)((BGLayer_02020cb8_5*)&equipMenuUI->bgLayers_e84_[2]))->SetOffset(0, 0);
        ((BGLayer*)((BGLayer_0204b12c*)&equipMenuUI->bgLayers_e84_[2]))->AllocateIndexBuffer((SafeAllocator*)(&equipMenuUI->bgAllocator_0_));

        volatile unsigned short* bGControlFromBG1 = (volatile unsigned short*)0x400000a;
        bGControlFromBG1[0] = (bGControlFromBG1[0] & 0x43) | 0x1d00;
        bGControlFromBG1[1] = (bGControlFromBG1[1] & 0x43) | 0x1e00;
        bGControlFromBG1[2] = (bGControlFromBG1[2] & 0x43) | 0x1f04;
        ColorEffect_ConfigureAlphaBlend((unsigned int*)0x4000050, 1, 2, 0xa, 6);

#if defined(jpn)
        equipMenuUI->loadTaskId_3dc8_ = backgroundLoader->QueueLoadFile(((StringList*)((Struct_0201099c_3*)equipMenuUI->stringList_df8_))->GetString(0x3e8), 0);
#else
        const char* innerFile = ((StringList*)((Struct_0201099c_3*)equipMenuUI->stringList_df8_))->GetString(0x3e9);
        const char* gp2 = ((StringList*)((Struct_0201099c_3*)equipMenuUI->stringList_df8_))->GetString(0x3e8);
        equipMenuUI->loadTaskId_3dc8_ = backgroundLoader->QueueLoadFileInGP2(gp2, innerFile, 0);
#endif
        equipMenuUI->step_3dc4_++;
    } else if (equipMenuUI->step_3dc4_ == 3) {
        if (backgroundLoader->GetTaskStatus(equipMenuUI->loadTaskId_3dc8_) != 0) {
            backgroundLoader->GetLoadedFileByID(equipMenuUI->loadTaskId_3dc8_, &bgPac, &bgPacSize);
            int numFiles = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)bgPac));
            for (int i = 0; i < numFiles; i++) {
                void* fileData = GetFileInPACByIndex((void*)((PacEntry_02020aec*)bgPac), i, (const char**)(&innerName), (unsigned int*)(&innerLength));
                if (fileData != 0) {
                    if (i == 0) {
                        ((BGLayer*)(&equipMenuUI->bgLayers_e84_[2]))->ProcessGraphicsFile((const void*)fileData, (SafeAllocator*)(&equipMenuUI->bgAllocator_0_), innerLength);
                    } else if (i <= 8) {
                        ((BGLayer*)(&equipMenuUI->bgLayers_e84_[0]))->ProcessGraphicsFile((const void*)fileData, (SafeAllocator*)(&equipMenuUI->bgAllocator_0_), innerLength);
                    } else {
                        ((BGLayer*)(&equipMenuUI->bgLayers_e84_[1]))->ProcessGraphicsFile((const void*)fileData, (SafeAllocator*)(&equipMenuUI->bgAllocator_0_), innerLength);
                    }
                }
            }
            backgroundLoader->RemoveTask(equipMenuUI->loadTaskId_3dc8_);
            equipMenuUI->loadTaskId_3dc8_ = -1;

            ((BGLayer*)(&equipMenuUI->bgLayers_e84_[1]))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
            ((BGLayer*)((BGLayer_02020cb8_2*)&equipMenuUI->bgLayers_e84_[1]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
            ((BGLayer*)(&equipMenuUI->bgLayers_e84_[2]))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
            ((BGLayer*)((BGLayer_02020cb8_2*)&equipMenuUI->bgLayers_e84_[2]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
            ((BGLayer*)((BGLayer_0204b8d0*)&equipMenuUI->bgLayers_e84_[0]))->BlitSpriteByIndex(0, 0, 0, 0, 0, 0x20, 0x18, 0xffff);
            ((BGLayer*)((BGLayer_02020cb8_2*)&equipMenuUI->bgLayers_e84_[0]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
            ((BGLayer*)((BGLayer_0204b8d0*)&equipMenuUI->bgLayers_e84_[0]))->BlitSpriteByIndex(1, 0, 0, 0, 0x14, 0x10, 2, 0xffff);
            ((BGLayer*)((BGLayer_02020cb8_2*)&equipMenuUI->bgLayers_e84_[0]))->CleanCacheAndUploadIndexBuffer((const void*)(0));

            equipMenuUI->pCharacterData_1240_ = equipMenuUI->bgAllocator_0_.Allocate(0x2400);
            char* window;
            for (int i = 0; i < 3; i++) {
                window = equipMenuUI->textWindows_fa0_[i];
                SetTextWindowBuffers_0204c7a8((TextWindow_0204c7a8*)window, &equipMenuUI->bgAllocator_0_, (int)equipMenuUI->pCharacterData_1240_, data_ov005_0215cd68[i]);
                *(Struct_ov005_0215436c**)(window + 4) = &equipMenuUI->bgLayers_e84_[2];
            }
            equipMenuUI->pBGLayers_f7c_ = &equipMenuUI->bgLayers_e84_[2];
            equipMenuUI->bgLayerCount_f96_ = 1;
            SetTextWindowArray_0205cf78((TextWindowManager_0205cf78*)equipMenuUI->windowManager_ee4_, (TextWindow_0205cf78_2*)equipMenuUI->textWindows_fa0_, 3);

            const char* filename = ((StringList*)((Struct_0201099c_3*)equipMenuUI->stringList_df8_))->GetString(REGION_LAYOUT(0x3e9, 0x3ea));
            equipMenuUI->loadTaskId_3dc8_ = backgroundLoader->QueueLoadFile(filename, 0);
            equipMenuUI->step_3dc4_++;
        }
    } else if (equipMenuUI->step_3dc4_ == 4) {
        if (backgroundLoader->GetTaskStatus(equipMenuUI->loadTaskId_3dc8_) != 0) {
            backgroundLoader->GetLoadedFileByID(equipMenuUI->loadTaskId_3dc8_, &spritePac, &spritePacSize);
            int maxNumFiles = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)spritePac));
#if defined(jpn)
            const char* var27 = ((StringList*)((Struct_0201099c_3*)equipMenuUI->stringList_df8_))->GetString(0x7d0);
            if (GetFilesInPACByExtension((void*)((PacEntry_02020aec*)spritePac), (const char*)(var27), (void**)(innerFiles), maxNumFiles, (unsigned int*)(innerLengths), (const char**)(0)) != 0) {
                ((TextureArena*)((char*)equipMenuUI->menuTextureArena_294_))->Restore();
                for (int var28 = 0; var28 < maxNumFiles; var28++) {
                    ((SPRSprite*)(equipMenuUI->menuSprites_1a70_ + var28 * 0x88))->LoadFromSPR((const void*)((int)innerFiles[var28]), innerLengths[var28], (SafeAllocator*)((int)((char*)equipMenuUI + 0x14)));
                }
                ((TextureArena*)((char*)equipMenuUI->menuTextureArena_294_))->Save();
            }
            backgroundLoader->RemoveTask(equipMenuUI->loadTaskId_3dc8_);
            equipMenuUI->loadTaskId_3dc8_ = -1;
            equipMenuUI->loadTaskId_3dc8_ = backgroundLoader->QueueLoadFile(data_ov005_0215e1ad, 0);
#else
            int language = func_0200fb08((Struct_02000c9c_8*)gameState);
            int spriteIndex = 0;
            const char* extension = ((StringList*)((Struct_0201099c_3*)equipMenuUI->stringList_df8_))->GetString(0x7d0);
            if (GetFilesInPACByExtension((void*)((PacEntry_02020aec*)spritePac), (const char*)(extension), (void**)(innerFiles), maxNumFiles, (unsigned int*)(innerLengths), (const char**)(0)) != 0) {
                ((TextureArena*)((char*)equipMenuUI->menuTextureArena_294_))->Restore();
                for (int i = 0; i < maxNumFiles; i++) {
                    if (i == 0x23) {
                        if (language == 2 || language == 3) {
                            continue;
                        }
                    } else if (i == 0x24) {
                        if (language != 2) {
                            continue;
                        }
                    } else if (i == 0x25) {
                        if (language != 3) {
                            continue;
                        }
                    }
                    ((SPRSprite*)(equipMenuUI->menuSprites_1a70_ + spriteIndex * 0x88))->LoadFromSPR((const void*)((int)innerFiles[i]), innerLengths[i], (SafeAllocator*)((int)((char*)equipMenuUI + 0x14)));
                    spriteIndex++;
                }
                ((TextureArena*)((char*)equipMenuUI->menuTextureArena_294_))->Save();
            }
            backgroundLoader->RemoveTask(equipMenuUI->loadTaskId_3dc8_);
            equipMenuUI->loadTaskId_3dc8_ = -1;
            equipMenuUI->loadTaskId_3dc8_ = backgroundLoader->QueueLoadFileInGP2(data_ov005_0215cddd, data_ov005_0215cdf3, 0);
#endif
            equipMenuUI->step_3dc4_++;
        }
    } else if (equipMenuUI->step_3dc4_ == 5) {
        if (backgroundLoader->GetTaskStatus(equipMenuUI->loadTaskId_3dc8_) != 0) {
            backgroundLoader->GetLoadedFileByID(equipMenuUI->loadTaskId_3dc8_, &scriptData, &scriptSize);
            equipMenuUI->itemSortListAllocator_258_.Reset();
            ClearItemSortList_ov023_021e1318((ItemSortList_ov002_0215505c_2*)equipMenuUI->itemSortList_19e0_);
            LoadItemSortList_ov023_021e133c(equipMenuUI->itemSortList_19e0_, &equipMenuUI->itemSortListAllocator_258_, (int)scriptData, scriptSize, 0, 0);
            backgroundLoader->RemoveTask(equipMenuUI->loadTaskId_3dc8_);
            equipMenuUI->loadTaskId_3dc8_ = -1;
            equipMenuUI->step_3dc4_++;
        }
    } else {
        char* menuSprites = equipMenuUI->menuSprites_1a70_;
        volatile unsigned short* bGControl = (volatile unsigned short*)0x4000008;
        bGControl[0] = (bGControl[0] & ~3) | 1;
        bGControl[1] = (bGControl[1] & ~3) | 3;
        bGControl[2] = (bGControl[2] & ~3) | 2;
        bGControl[3] = bGControl[3] & ~3;
        volatile unsigned int* mainDisplayControl = (volatile unsigned int*)0x4000000;
        *mainDisplayControl = (*mainDisplayControl & ~0x1f00) | 0x1f00;

        equipMenuUI->pCorners_1a34_ = menuSprites;
        equipMenuUI->cornerSize_1a38_[0] = 0x8000;
        equipMenuUI->cornerSize_1a38_[1] = -0x3000;
        equipMenuUI->cornerSize_1a38_[2] = 0x3000;
        equipMenuUI->cornerSize_1a38_[3] = -0x3000;
        equipMenuUI->cornerSize_1a38_[4] = 0x3000;
        SetSelectionFrameTargetPosition_ov005_02154d18(&equipMenuUI->pCorners_1a34_, 0x85000, 0x17000);
        SetSelectionFramePosition_ov005_02154d34(&equipMenuUI->pCorners_1a34_, 0x85000, 0x17000);
        SetSelectionFrameTargetSize_ov005_02154d50(&equipMenuUI->pCorners_1a34_, 0x76000, 0x16000);
        SetSelectionFrameSize_ov005_02154d7c(&equipMenuUI->pCorners_1a34_, 0x76000, 0x16000);
        equipMenuUI->depth_1a6c_ = 0x5000;
        equipMenuUI->mode_3db8_ = 0;
        equipMenuUI->flags_3dcc_.flagWord_0_ |= 0x400;
        InitEquipMenuKeyCursor_ov005_021571d0(equipMenuUI);
        equipMenuUI->hasColumnWrap_1a30_ = 0;
        equipMenuUI->flags_3dcc_.flagBits_0_.unknown_0_2_ = 1;
        equipMenuUI->flags_3dcc_.flagBits_0_.unknown_0_3_ = 1;

        GameState::GetInstance();
        char* gameResourcesForEquipMenuTask = (char*)GetGameResources();
        int partyMemberIndex = *(int*)(GetEquipMenu_ov017_021a193c((int*)(*(int*)(gameResourcesForEquipMenuTask + REGION_LAYOUT(0x34f8, 0x3708)))) + REGION_LAYOUT(0x4f8, 0x4fc));
        LoadPartyMemberColors_020dc7e8(5, (signed char)partyMemberIndex);
        equipMenuUI->itemInfoPanelAllocator_244_.Reset();
        InitItemInfoPanel_ov023_021dc134(equipMenuUI->itemInfoPanel_1244_, equipMenuUI->itemId_2d90_, 0);
        equipMenuUI->panelFlags_19b8_ |= 0xd0;
        AllocateItemInfoPanelBuffers_ov023_021dbfd0(equipMenuUI->itemInfoPanel_1244_, &equipMenuUI->itemInfoPanelAllocator_244_);
        equipMenuUI->pItemTable_128c_ = equipMenuUI->pItemTable_df4_;
        equipMenuUI->memberIndex_19be_ = partyMemberIndex;
        equipMenuUI->step_3dc4_ = 0xff;
        return 1;
    }
    return 0;
}
