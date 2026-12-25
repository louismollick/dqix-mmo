#include "Combat/MenuNodeChain.h"
#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Graphics/BGLayer.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/PAC.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_020c54a4 func_020c6f70
#endif

#if defined(jpn)
#define REGIONAL_OFFSET(jp, us) jp
#define REGION_LOAD(gp2, inner, jp) QueueLoadFile(jp, (SafeAllocator*)0)
#define data_ov006_021602bb data_ov006_02161600
extern char data_ov006_021615ce[];
extern char data_ov006_021615e8[];
extern char data_ov006_02161617[];
extern char data_ov006_0216162c[];
extern char data_ov006_02161641[];
extern char data_ov006_02161657[];
struct Struct_0207f914;
extern "C" void func_02080654(Struct_0207f914*, int, int);
#else
#define REGIONAL_OFFSET(jp, us) us
#define REGION_LOAD(gp2, inner, jp) QueueLoadFileInGP2(gp2, inner, (SafeAllocator*)0)
#endif

extern int gMusicManager_02109bf4;
extern char data_ov006_0216026c[];
extern char data_ov006_02160286[];
extern char data_ov006_02160297[];
extern char data_ov006_021602ab[];
extern char data_ov006_021602bb[];
extern char data_ov006_021602d2[];
extern char data_ov006_021602e7[];
extern char data_ov006_021602f8[];
extern char data_ov006_0216030a[];
extern char data_ov006_02160318[];
extern char data_ov006_0216032e[];
extern char data_ov006_02160340[];
extern char data_ov006_02160359[];

extern "C" int GetResources_0200fb8c(int* gameState);
struct Struct_0209c3b4_2;
extern "C" int PlayMusic_0209c3b4(Struct_0209c3b4_2*, int);
extern "C" void func_020c54a4(int, unsigned int, unsigned int, unsigned short);
extern "C" void Set3DClearColorAndDepth_020c5588(int, int, int, int, int);
struct StringTable_0201099c_14;
struct Struct_02071be8;
extern "C" void ResetAlchemyRecipeList_02071be8(Struct_02071be8*);
struct Struct_02013fb4;
extern "C" void LoadAlchemyRecipeList_02071c00(int, int, Struct_02013fb4*, int);
extern "C" void* GetSubBG0ScreenBase();
extern "C" void* memset(void*, int, unsigned int);
struct BGLayer_02020cb8;
struct BGLayer_02020cb8_5;
struct BGLayer_0204b12c;
struct BGLayer_0204af38;
struct SafeAllocator;
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;
struct BGLayer_02020cb8_2;
extern "C" void InitTextWindow_0204c684(void*);
struct TextWindow_0204c7a8;
extern "C" void SetTextWindowBuffers_0204c7a8(TextWindow_0204c7a8*, SafeAllocator*, int, unsigned int);
extern "C" void ResetLayout_ov023_021e20c0(void*);
extern "C" void LoadLayout_ov023_021e20f0(void*, void*, void*, unsigned int);
extern "C" void* FindLayoutGroup_ov006_02157368(void*, int);
extern "C" void InitNounTable_020e526c(void*);
extern "C" void LoadNounTable_020e5604(void*, void*, void*, unsigned int);
struct Struct_0207f914;
extern "C" void func_0207f914(Struct_0207f914*, int, int, int);
extern "C" int UpdateMenuLayoutLoad_0207f9f4(void*);
extern "C" void func_020810a0(void*, int);
struct MenuLayout_0207f7f0;
struct TextWindow_0207f7f0_2;
extern "C" void SetMenuLayoutWindowArray_0207f7f0(MenuLayout_0207f7f0*, TextWindow_0207f7f0_2*, int);
extern "C" void CenterMenuLayoutText_0208108c(void*, int);
extern "C" void ColorEffect_ConfigureAlphaBlend(unsigned int*, int, int, int, int);
extern "C" void BuildKrakPotItemLists_ov006_02158de0(void*);
extern "C" void func_ov006_02153744(void*, void*, void*, int);
struct Struct_02071ffc_4;
extern "C" void FilterAndSortAlchemyRecipeList_02071ffc(Struct_02071ffc_4*, int, int, int, short, short*);
extern "C" void ResetRecipeListPages_ov006_02158cac(void*);
extern "C" void SetKrakPotRecipeStates_ov006_02153c60(void*, int, unsigned short);
extern "C" void SetKrakPotRecipeList_ov006_0215373c(void*, void*);
struct MenuLayout_02081164;
extern "C" void SetMenuLayoutWindowFrameless_02081164(MenuLayout_02081164*, int, int);
extern "C" void OpenMenuLayoutWindow_020813ec(void*, int);
struct MenuLayout_0207fdcc_2;
extern "C" void* FindMenuLayoutWindow_02081da8(MenuLayout_0207fdcc_2*, int);
extern "C" void __clear(void*, int);
extern "C" void* GetMessageWindow_020421a0();
struct Struct_0201099c_3;
extern "C" void func_02046608(void*, int, void*, void*, int, int, unsigned char);
struct MenuLayout_02080f8c;
extern "C" void SetMenuLayoutTextString_02080f8c(MenuLayout_02080f8c*, int, int);

struct Struct_ov006_02158478 {
    unsigned char unknown_0_[0xb8];
    unsigned short characterAdvanceOverride_b8_;
    unsigned short lineAdvanceOverride_ba_;
};

struct Struct_ov006_0215a5fc {
    unsigned char isSubScreen_0_0_ : 4;
    unsigned char bgIndex_0_4_ : 4;
};

struct Struct_ov003_02154af4_3 {
#if !defined(jpn)
    unsigned char unknown_0_[0x08];
#endif
    void* unknown_8_;
    void* unknown_c_;
    unsigned char unknown_10_[0x04];
    MenuLayout_0207f7f0* pMenuLayout_14_;
    void* unknown_18_;
    BGLayer_02020cb8* unknown_1c_;
    TextWindow_0207f7f0_2* unknown_20_;
    void* pMetatiles_24_;
    unsigned char unknown_28_[0x04];
    int pFirstRecipe_2c_;
    int pPageFirstRecipe_30_;
    unsigned char unknown_34_[0x04];
    int pRecipeStates_38_;
    unsigned char unknown_3c_[0x54 - 0x3c];
    unsigned char unknown_54_[0x1c];
    unsigned char screenAndBGIndex_70_;
    unsigned char unknown_71_[0x74 - 0x71];
    unsigned char unknown_74_[0xac - 0x74];
    unsigned char unknown_ac_[0xe8 - 0xac];
    int pSpriteList_e8_;
    int pSpriteSetMetatiles_ec_;
    unsigned char unknown_f0_[0xf8 - 0xf0];
    unsigned short metatileCount_f8_;
    unsigned char unknown_fa_[0xfc - 0xfa];
    unsigned char isSubScreen_fc_;
    unsigned char unknown_fd_[0x100 - 0xfd];
    unsigned char unknown_100_[REGIONAL_OFFSET(0x48, 0x14c - 0x100)];
    int pListFirstRecipe_14c_;
    unsigned char unknown_150_[0x158 - 0x150];
    unsigned char unknown_158_[0x170 - 0x158];
    unsigned char unknown_170_[REGIONAL_OFFSET(0x300 - 0x164, 0x300 - 0x170)];
    unsigned char unknown_300_[0x54];
    int loadTaskId_354_;
    unsigned char unknown_358_[0x35c - 0x358];
    short* unknown_35c_;
    unsigned char unknown_360_[0x384 - 0x360];
    signed char categoryFilter_384_;
    signed char subcategoryFilter_385_;
    unsigned char sortOrder_386_;
    unsigned char unknown_387_[0x38f - 0x387];
    unsigned char state_38f_;
    unsigned char step_390_;
    unsigned char unknown_391_[0x394 - 0x391];
    unsigned short flags_394_;
};

struct Struct_ov006_0215a5fc_2 {
    short recipeCount_0_;
    unsigned char unknown_2_[2];
    unsigned int itemNameFileSize_4_;
    void* pItemNameFileData_8_;
    int spriteFileSize_c_;
    unsigned int spritePacSize_10_;
    void* pSpritePacData_14_;
    void* pSpriteFileName_18_;
    unsigned int layoutFileSize_1c_;
    void* pLayoutFileData_20_;
    int bgFileSize_24_;
    unsigned int bgPacSize_28_;
    void* pBGPacData_2c_;
    void* pBGFileName_30_;
    unsigned int recipeFileSize_34_;
    void* pRecipeFileData_38_;
    unsigned int stringFileSize_3c_;
    void* pStringFileData_40_;
#if !defined(jpn)
    unsigned char textBuffer_44_[0x400];
#endif
};

// USA: LoadKrakPotMenu_ov006_0215a5fc
extern "C" ARM void LoadKrakPotMenu_ov006_0215a5fc(Struct_ov003_02154af4_3* menu) {
    Struct_ov006_0215a5fc_2 scratch;
    GetResources_0200fb8c((int*)GameState::GetInstance());
    void* backgroundLoader = BackgroundLoader::GetInstance();
    unsigned char step = menu->step_390_;

    if (step == 0) {
        if ((menu->flags_394_ & 2) == 0) {
            PlayMusic_0209c3b4((Struct_0209c3b4_2*)&gMusicManager_02109bf4, 8);
        }
        func_020c54a4(0, 0, 0, 0);
        Set3DClearColorAndDepth_020c5588(0, 0, 0x7fff, 0, 0);
        FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
        ClearLoadedFontSets_02094b40(fontLoader);
        RequestFontLoad_02094b34(fontLoader, 0x6c, 0x1fd, 0, 0);
        menu->step_390_ = menu->step_390_ + 1;
    }
    else if (step == 1) {
        if (UpdateFontLoad_02094b4c(GetFontLoader_02094a00()) != 0) {
            menu->step_390_ = menu->step_390_ + 1;
        }
    }
    else if (step == 2) {
        menu->loadTaskId_354_ = ((BackgroundLoader*)backgroundLoader)->REGION_LOAD(data_ov006_0216026c, data_ov006_02160286, data_ov006_021615ce);
        menu->step_390_ = menu->step_390_ + 1;
    }
    else if (step == 3) {
        if (((BackgroundLoader*)backgroundLoader)->GetTaskStatus(menu->loadTaskId_354_) != 0) {
            ((BackgroundLoader*)backgroundLoader)->GetLoadedFileByID(menu->loadTaskId_354_, &scratch.pStringFileData_40_, &scratch.stringFileSize_3c_);
            if (scratch.pStringFileData_40_ != 0) {
                void* allocators = menu->unknown_c_;
                ((SafeAllocator*)((char*)allocators + 0x14))->Reset();
                ((StringList*)((StringTable_0201099c_14*)((char*)menu + REGIONAL_OFFSET(0x14c, 0x158))))->Reset();
                ((StringList*)((char*)menu + REGIONAL_OFFSET(0x14c, 0x158)))->LoadFromMemory((SafeAllocator*)((char*)allocators + 0x14), (const void*)(scratch.pStringFileData_40_), scratch.stringFileSize_3c_);
            }
            ((BackgroundLoader*)backgroundLoader)->RemoveTask(menu->loadTaskId_354_);
            menu->loadTaskId_354_ = -1;
            menu->step_390_ = menu->step_390_ + 1;
        }
    }
    else if (step == 4) {
        menu->loadTaskId_354_ = ((BackgroundLoader*)backgroundLoader)->REGION_LOAD(data_ov006_02160297, data_ov006_021602ab, data_ov006_021615e8);
        menu->step_390_ = menu->step_390_ + 1;
    }
    else if (step == 5) {
        if (((BackgroundLoader*)backgroundLoader)->GetTaskStatus(menu->loadTaskId_354_) != 0) {
            ((BackgroundLoader*)backgroundLoader)->GetLoadedFileByID(menu->loadTaskId_354_, &scratch.pRecipeFileData_38_, &scratch.recipeFileSize_34_);
            if (scratch.pRecipeFileData_38_ != 0) {
                void* allocator = menu->unknown_c_;
                ((SafeAllocator*)allocator)->Reset();
                ResetAlchemyRecipeList_02071be8((Struct_02071be8*)((char*)menu + REGIONAL_OFFSET(0x140, 0x14c)));
                LoadAlchemyRecipeList_02071c00((int)((char*)menu + REGIONAL_OFFSET(0x140, 0x14c)), (unsigned int)allocator, (Struct_02013fb4*)scratch.pRecipeFileData_38_, (int)scratch.recipeFileSize_34_);
            }
            ((BackgroundLoader*)backgroundLoader)->RemoveTask(menu->loadTaskId_354_);
            menu->loadTaskId_354_ = -1;
            menu->step_390_ = menu->step_390_ + 1;
        }
    }
    else if (step == 6) {
        volatile unsigned short* bgControl = (volatile unsigned short*)0x04001008;
        bgControl[0] = (bgControl[0] & 0x43) | 0x10 | 0x1000;
        bgControl[1] = (bgControl[1] & 0x43) | 0x1010 + 0x100;
        bgControl[2] = (bgControl[2] & 0x43) | 0x1010 + 0x200;
        *(volatile unsigned short*)0x0400100e = (*(volatile unsigned short*)0x0400100e & 0x43) | 0x1300;
        memset(GetSubBG0ScreenBase(), 0, 0x800);
        *(volatile unsigned int*)0x04001010 = 0;
        ((SafeAllocator*)((char*)menu->unknown_c_ + 0x3c))->Reset();
        ((BGLayer*)((BGLayer_02020cb8*)((char*)menu + REGIONAL_OFFSET(0x4c, 0x54))))->Reset();
        ((BGLayer*)((unsigned char*)((char*)menu + REGIONAL_OFFSET(0x4c, 0x54))))->ConfigureTextMode(0);
        menu->screenAndBGIndex_70_ = (unsigned char)((menu->screenAndBGIndex_70_ & ~0xf) | 1);
        menu->screenAndBGIndex_70_ = (unsigned char)((menu->screenAndBGIndex_70_ & ~0xf0) | 0x30);
        ((BGLayer*)((char*)menu + REGIONAL_OFFSET(0x4c, 0x54)))->SetPriority(3);
        ((BGLayer*)((BGLayer_02020cb8_5*)((char*)menu + REGIONAL_OFFSET(0x4c, 0x54))))->SetOffset(0, 0);
        ((BGLayer*)((BGLayer_0204b12c*)((char*)menu + REGIONAL_OFFSET(0x4c, 0x54))))->AllocateIndexBuffer((SafeAllocator*)((SafeAllocator*)((char*)menu->unknown_c_ + 0x3c)));
        ((BGLayer*)((BGLayer_0204af38*)((char*)menu + REGIONAL_OFFSET(0x4c, 0x54))))->AllocateSprites(REGIONAL_OFFSET(3, 7), (SafeAllocator*)((SafeAllocator*)((char*)menu->unknown_c_ + 0x3c)));
        menu->loadTaskId_354_ = ((BackgroundLoader*)backgroundLoader)->QueueLoadFile(data_ov006_021602bb, (SafeAllocator*)0);
        menu->step_390_ = menu->step_390_ + 1;
    }
    else if (step == 7) {
        if (((BackgroundLoader*)backgroundLoader)->GetTaskStatus(menu->loadTaskId_354_) != 0) {
            ((BackgroundLoader*)backgroundLoader)->GetLoadedFileByID(menu->loadTaskId_354_, &scratch.pBGPacData_2c_, &scratch.bgPacSize_28_);
            void* fileData;
            int fileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)scratch.pBGPacData_2c_));
            int i;
            for (i = 0; i < fileCount; i++) {
                fileData = GetFileInPACByIndex((void*)((PacEntry_02020aec*)scratch.pBGPacData_2c_), i, (const char**)(&scratch.pBGFileName_30_), (unsigned int*)(&scratch.bgFileSize_24_));
                if (fileData != 0) {
                if (i == 0) {
                    int j;
                    for (j = 0; j < 2; j++) {
                        unsigned char* layer = (unsigned char*)menu->unknown_1c_ + (j << 5);
                        ((BGLayer*)((BGLayer_02020cb8*)layer))->Reset();
                        ((BGLayer*)((unsigned char*)layer))->ConfigureTextMode(0);
                        Struct_ov006_0215a5fc* screenAndBGIndex = (Struct_ov006_0215a5fc*)(layer + 0x1c);
                        screenAndBGIndex->isSubScreen_0_0_ = 1;
                        screenAndBGIndex->bgIndex_0_4_ = (unsigned char)(j + 1);
                        ((BGLayer*)((BGLayer_02020cb8_5*)layer))->SetOffset(0, 0);
                        ((BGLayer*)(layer))->SetPriority(j + 1);
                        ((BGLayer*)((BGLayer_0204b12c*)layer))->AllocateIndexBuffer((SafeAllocator*)((SafeAllocator*)((char*)menu->unknown_c_ + 0x3c)));
                        ((BGLayer*)layer)->ProcessGraphicsFile((const void*)fileData, (SafeAllocator*)((char*)menu->unknown_c_ + 0x3c), scratch.bgFileSize_24_);
                    }
                }
                else {
                    ((BGLayer*)((char*)menu + REGIONAL_OFFSET(0x4c, 0x54)))->ProcessGraphicsFile((const void*)fileData, (SafeAllocator*)((char*)menu->unknown_c_ + 0x3c), scratch.bgFileSize_24_);
                }
                }
            }
            ((BGLayer*)((BGLayer_02020cb8_2*)((char*)menu + REGIONAL_OFFSET(0x4c, 0x54))))->CleanCacheAndUploadIndexBuffer((const void*)(0));
            ((BackgroundLoader*)backgroundLoader)->RemoveTask(menu->loadTaskId_354_);
            menu->loadTaskId_354_ = -1;
            menu->step_390_ = menu->step_390_ + 1;
        }
    }
    else if (step == 8) {
        void* allocators = menu->unknown_c_;
        ((SafeAllocator*)((char*)allocators + 0x50))->Reset();
        unsigned int i;
        for (i = 0; i < 7; i = (i + 1) & 0xff) {
            void* textWindow = (char*)menu->unknown_20_ + i * 0xe0;
            InitTextWindow_0204c684(textWindow);
            SetTextWindowBuffers_0204c7a8((TextWindow_0204c7a8*)textWindow, (SafeAllocator*)((char*)allocators + 0x50), (int)menu->unknown_8_, 0x600);
            *(unsigned int*)((char*)textWindow + 4) = (unsigned int)menu->unknown_1c_;
        }
        menu->loadTaskId_354_ = ((BackgroundLoader*)backgroundLoader)->REGION_LOAD(data_ov006_021602d2, data_ov006_021602e7, data_ov006_02161617);
        menu->step_390_ = menu->step_390_ + 1;
    }
    else if (step == 9) {
        if (((BackgroundLoader*)backgroundLoader)->GetTaskStatus(menu->loadTaskId_354_) != 0) {
            ((BackgroundLoader*)backgroundLoader)->GetLoadedFileByID(menu->loadTaskId_354_, &scratch.pLayoutFileData_20_, &scratch.layoutFileSize_1c_);
            if (scratch.pLayoutFileData_20_ != 0) {
                void* allocators = menu->unknown_c_;
                ((SafeAllocator*)((char*)allocators + 0x78))->Reset();
                ResetLayout_ov023_021e20c0((char*)menu + REGIONAL_OFFSET(0xf8, 0x100));
                LoadLayout_ov023_021e20f0((char*)menu + REGIONAL_OFFSET(0xf8, 0x100), (char*)allocators + 0x78, scratch.pLayoutFileData_20_, scratch.layoutFileSize_1c_);
                unsigned char* group = (unsigned char*)FindLayoutGroup_ov006_02157368((char*)menu + REGIONAL_OFFSET(0xf8, 0x100), 1);
                if (group != 0) {
                    group[0x16] = (unsigned char)(group[0x16] & ~1);
                }
                group = (unsigned char*)FindLayoutGroup_ov006_02157368((char*)menu + REGIONAL_OFFSET(0xf8, 0x100), 0x23);
                if (group != 0) {
                    group[0x16] = (unsigned char)(group[0x16] & ~1);
                }
                group = (unsigned char*)FindLayoutGroup_ov006_02157368((char*)menu + REGIONAL_OFFSET(0xf8, 0x100), 0x24);
                if (group != 0) {
                    group[0x16] = (unsigned char)(group[0x16] & ~1);
                }
            }
            ((BackgroundLoader*)backgroundLoader)->RemoveTask(menu->loadTaskId_354_);
            menu->loadTaskId_354_ = -1;
            menu->step_390_ = menu->step_390_ + 1;
        }
    }
    else if (step == 0xa) {
        ((OBJSpriteSet*)((char*)((char*)menu + REGIONAL_OFFSET(0xa4, 0xac))))->Reset();
        menu->isSubScreen_fc_ = 1;
        menu->pSpriteSetMetatiles_ec_ = (int)menu->pMetatiles_24_;
        menu->metatileCount_f8_ = 0x1d;
        menu->pSpriteList_e8_ = *(int*)((char*)menu->unknown_18_ + 0x20);
        menu->loadTaskId_354_ = ((BackgroundLoader*)backgroundLoader)->REGION_LOAD(data_ov006_021602f8, data_ov006_0216030a, data_ov006_0216162c);
        menu->step_390_ = menu->step_390_ + 1;
    }
    else if (step == 0xb) {
        if (((BackgroundLoader*)backgroundLoader)->GetTaskStatus(menu->loadTaskId_354_) != 0) {
            ((BackgroundLoader*)backgroundLoader)->GetLoadedFileByID(menu->loadTaskId_354_, &scratch.pSpritePacData_14_, &scratch.spritePacSize_10_);
            void* allocators;
            int fileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)scratch.pSpritePacData_14_));
            allocators = menu->unknown_c_;
            ((SafeAllocator*)((char*)allocators + 0x8c))->Reset();
            int i;
            for (i = 0; i < fileCount; i++) {
                void* spriteFileData = GetFileInPACByIndex((void*)((PacEntry_02020aec*)scratch.pSpritePacData_14_), i, (const char**)(&scratch.pSpriteFileName_18_), (unsigned int*)(&scratch.spriteFileSize_c_));
                if (spriteFileData != 0) {
                ((OBJSpriteSet*)((char*)menu + REGIONAL_OFFSET(0xa4, 0xac)))->LoadFromNitroFile((void*)(spriteFileData), (unsigned int)((void*)scratch.spriteFileSize_c_), (SafeAllocator*)((char*)allocators + 0x8c));
                }
            }
            ((BackgroundLoader*)backgroundLoader)->RemoveTask(menu->loadTaskId_354_);
            menu->loadTaskId_354_ = -1;
            menu->step_390_ = menu->step_390_ + 1;
            int metatileIndex;
            for (metatileIndex = 0; metatileIndex < 8; metatileIndex++) {
                *((unsigned char*)menu->pMetatiles_24_ + (metatileIndex + 0x12) * 0x28 + 0x22) = 0x18;
            }
        }
    }
    else if (step == 0xc) {
        menu->loadTaskId_354_ = ((BackgroundLoader*)backgroundLoader)->REGION_LOAD(data_ov006_02160318, data_ov006_0216032e, data_ov006_02161641);
        menu->step_390_ = menu->step_390_ + 1;
    }
    else if (step == 0xd) {
        if (((BackgroundLoader*)backgroundLoader)->GetTaskStatus(menu->loadTaskId_354_) != 0) {
            ((BackgroundLoader*)backgroundLoader)->GetLoadedFileByID(menu->loadTaskId_354_, &scratch.pItemNameFileData_8_, &scratch.itemNameFileSize_4_);
            if (scratch.pItemNameFileData_8_ != 0) {
                void* allocators = menu->unknown_c_;
                ((SafeAllocator*)((char*)allocators + 0x28))->Reset();
#if defined(jpn)
                ((StringList*)((StringTable_0201099c_14*)((char*)menu + REGIONAL_OFFSET(0x164, 0x170))))->Reset();
                ((StringList*)((char*)menu + REGIONAL_OFFSET(0x164, 0x170)))->LoadFromMemory((SafeAllocator*)((char*)allocators + 0x28), (const void*)(scratch.pItemNameFileData_8_), scratch.itemNameFileSize_4_);
#else
                InitNounTable_020e526c((char*)menu + REGIONAL_OFFSET(0x164, 0x170));
                LoadNounTable_020e5604((char*)menu + REGIONAL_OFFSET(0x164, 0x170), (char*)allocators + 0x28, scratch.pItemNameFileData_8_, scratch.itemNameFileSize_4_);
#endif
            }
            ((BackgroundLoader*)backgroundLoader)->RemoveTask(menu->loadTaskId_354_);
            menu->loadTaskId_354_ = -1;
            menu->step_390_ = menu->step_390_ + 1;
        }
    }
    else if (step == 0xe) {
        void* allocators = menu->unknown_c_;
        ((SafeAllocator*)((char*)allocators + 0x64))->Reset();
        ResetMenuLayout_0207f84c(menu->pMenuLayout_14_);
#if defined(jpn)
        func_02080654((Struct_0207f914*)menu->pMenuLayout_14_, (unsigned int)allocators + 0x64, (int)data_ov006_02161657);
#else
        func_0207f914((Struct_0207f914*)menu->pMenuLayout_14_, (unsigned int)allocators + 0x64, (int)data_ov006_02160340, (int)data_ov006_02160359);
#endif
        menu->step_390_ = menu->step_390_ + 1;
    }
    else if (step == 0xf) {
        int loadStatus = UpdateMenuLayoutLoad_0207f9f4(menu->pMenuLayout_14_);
        if (loadStatus == 0) {
            menu->step_390_ = menu->step_390_ + 1;
        }
        if (loadStatus < 0) {
            menu->state_38f_ = 0xc;
        }
    }
    else if (step == 0x10) {
        func_020810a0(menu->pMenuLayout_14_, 1);
        {
            MenuLayout_0207f7f0* menuLayout = menu->pMenuLayout_14_;
            menuLayout->pBGLayers_2c_ = menu->unknown_1c_;
            menuLayout->bgLayerCount_38_ = 2;
        }
        SetMenuLayoutWindowArray_0207f7f0(menu->pMenuLayout_14_, menu->unknown_20_, 7);
        menu->pMenuLayout_14_->windowBGIndex_3a_ = 1;
#if !defined(jpn)
        CenterMenuLayoutText_0208108c(menu->pMenuLayout_14_, 0x20);
        CenterMenuLayoutText_0208108c(menu->pMenuLayout_14_, 0x3e);
#endif
        volatile unsigned short* bgControl = (volatile unsigned short*)0x04001008;
        bgControl[0] = bgControl[0] & ~3;
        bgControl[1] = (bgControl[1] & ~3) | 1;
        bgControl[2] = (bgControl[2] & ~3) | 2;
        bgControl[3] = (bgControl[3] & ~3) | 3;
        *(volatile unsigned int*)0x04001000 = (*(volatile unsigned int*)0x04001000 & ~0x1f00) | 0x1f00;
        ColorEffect_ConfigureAlphaBlend((unsigned int*)((char*)bgControl + 0x48), 4, 0x18, 0xa, 6);
        BuildKrakPotItemLists_ov006_02158de0(menu);
        menu->state_38f_ = 1;
        menu->step_390_ = 0;
        func_ov006_02153744((char*)menu + REGIONAL_OFFSET(0x6c, 0x74), (char*)menu + REGIONAL_OFFSET(0x140, 0x14c), (void*)menu->pRecipeStates_38_, 0x1d8 - 1);
        FilterAndSortAlchemyRecipeList_02071ffc((Struct_02071ffc_4*)((char*)menu + REGIONAL_OFFSET(0x140, 0x14c)), -1, -1, 0, 0, (short*)((char*)menu + 0x35c));
        scratch.recipeCount_0_ = 0;
        FilterAndSortAlchemyRecipeList_02071ffc((Struct_02071ffc_4*)((char*)menu + REGIONAL_OFFSET(0x140, 0x14c)), menu->categoryFilter_384_, menu->subcategoryFilter_385_, menu->sortOrder_386_, 0x10, &scratch.recipeCount_0_);
        int firstRecipe = menu->pListFirstRecipe_14c_;
        menu->pFirstRecipe_2c_ = firstRecipe;
        menu->pPageFirstRecipe_30_ = firstRecipe;
        ResetRecipeListPages_ov006_02158cac(menu);
        SetKrakPotRecipeStates_ov006_02153c60((char*)menu + REGIONAL_OFFSET(0x6c, 0x74), menu->pRecipeStates_38_, 0x1d7);
        SetKrakPotRecipeList_ov006_0215373c((char*)menu + REGIONAL_OFFSET(0x6c, 0x74), (char*)menu + REGIONAL_OFFSET(0x140, 0x14c));
        if ((menu->flags_394_ & 2) == 0) {
            SetMenuLayoutWindowFrameless_02081164((MenuLayout_02081164*)menu->pMenuLayout_14_, 0, 1);
            SetMenuLayoutWindowFrameless_02081164((MenuLayout_02081164*)menu->pMenuLayout_14_, 1, 1);
            OpenMenuLayoutWindow_020813ec(menu->pMenuLayout_14_, 0);
            OpenMenuLayoutWindow_020813ec(menu->pMenuLayout_14_, 1);
            Struct_ov006_02158478* textWindow = (Struct_ov006_02158478*)FindMenuLayoutWindow_02081da8((MenuLayout_0207fdcc_2*)menu->pMenuLayout_14_, 1);
            if (textWindow != 0) {
                textWindow->characterAdvanceOverride_b8_ = 0xc;
                textWindow->lineAdvanceOverride_ba_ = 0x10;
            }
#if defined(jpn)
            void* var30 = ((void*)((StringList*)((Struct_0201099c_3*)((char*)menu + REGIONAL_OFFSET(0x14c, 0x158))))->GetString(0));
            SetMenuLayoutTextString_02080f8c((MenuLayout_02080f8c*)menu->pMenuLayout_14_, 1, (int)var30);
#else
            __clear(scratch.textBuffer_44_, 0x400);
            void* messageWindow = GetMessageWindow_020421a0();
            void* questionText = ((void*)((StringList*)((Struct_0201099c_3*)((char*)menu + REGIONAL_OFFSET(0x14c, 0x158))))->GetString(0));
            func_02046608(messageWindow, 0xc, questionText, scratch.textBuffer_44_, 0xe3, 0, 1);
            SetMenuLayoutTextString_02080f8c((MenuLayout_02080f8c*)menu->pMenuLayout_14_, 1, (int)scratch.textBuffer_44_);
#endif
            OpenMenuLayoutWindow_020813ec(menu->pMenuLayout_14_, 1);
        }
    }
}
