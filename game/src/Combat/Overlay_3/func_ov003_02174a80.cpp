#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/ColorEffects.h"
#include "NitroSDK/Graphics.h"
#include "std_library_functions.h"
#include "Graphics/BGLayer.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/PAC.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_020de848 func_020e01c4
#endif

#if defined(jpn)
enum { Enum_ov003_02174a80_2096 = 0x7ac, Enum_ov003_02174a80_2164 = 0x7f0, Enum_ov003_02174a80_2008 = 0x754, Enum_ov003_02174a80_728 = 0x228, Enum_ov003_02174a80_1721 = 0x870 - 0x237 };
extern const char* gItemDataPath_020f2a38;
extern const char data_ov003_0217ed74[];
extern const char data_ov003_0217eda8[];
extern const char data_ov003_0217edc6[];
extern "C" void func_02080654(void*, SafeAllocator*, const char*);
#else
enum { Enum_ov003_02174a80_2096 = 0x830, Enum_ov003_02174a80_2164 = 0x874, Enum_ov003_02174a80_2008 = 0x7d8, Enum_ov003_02174a80_728 = 0x2d8, Enum_ov003_02174a80_1721 = 0x9a0 - 0x2e7 };
#endif

struct Struct_ov003_02174a80_6 {
    int unknown_0_;
    int unknown_4_;
};

struct Struct_ov003_02174a80_7 {
    SafeAllocator allocators_0_[6];
};

struct Struct_ov003_02174a80_8 {
    char unknown_0_[0x20];
    int pSpriteList_20_;
};

struct Struct_ov003_02174a80 {
    char unknown_0_[Enum_ov003_02174a80_728];
    void* pSpriteSet_2d8_;
    int pMetatiles_2dc_;
    int pSpriteList_2e0_;
    unsigned short cursorSpriteId_2e4_;
    unsigned char isAnimationUpdateEnabled_2e6_;
    char unknown_2e7_[Enum_ov003_02174a80_1721];
    int messageState_9a0_;
};

struct Struct_ov003_02174a80_2 {
    char unknown_0_[4];
    short numTileEntries_4_;
    char unknown_6_[0x16];
    unsigned char isSubScreen_1c_0_ : 4;
    unsigned char bgIndex_1c_4_ : 4;
    char unknown_1d_[3];
};

struct Struct_ov003_02174a80_3 {
    char unknown_0_[4];
    void* pBGLayer_4_;
    char unknown_8_[0xe0 - 8];
};

struct Struct_ov003_02174a80_4 {
    char unknown_0_[2];
    short stringFileNumber_2_;
    short itemIds_4_[0x12];
    unsigned short pricePercent_28_;
    unsigned char shopKind_2a_;
};

struct Struct_ov003_02174a80_5 {
    Struct_ov003_02174a80_8* pYesNoWindow_0_;
    Struct_ov003_02174a80_7* pAllocators_4_;
    char unknown_8_[4];
    char unknown_c_[Enum_ov003_02174a80_2096 - 0xc];
    int pMetatiles_830_;
    unsigned char unknown_834_;
    unsigned char itemCount_835_;
    unsigned char unknown_836_[0x12];
    short itemIds_848_[0x12];
    unsigned short pricePercent_86c_;
    short stringFileNumber_86e_;
    unsigned char shopKind_870_;
    char unknown_871_[0x89c - 0x871];
    void* pMenuLayout_89c_;
    Struct_ov003_02174a80_2 bgLayers_8a0_[2];
    Struct_ov003_02174a80_3 textWindows_8e0_[8];
    char unknown_fe0_[0xc];
    int loadTaskId_fec_;
    int unknown_ff0_;
    void* pCharacterData_ff4_;
    char unknown_ff8_[0x1034 - 0xff8];
    short shopId_1034_;
    char unknown_1036_[0x103e - 0x1036];
    unsigned char state_103e_;
    unsigned char step_103f_;
    char unknown_1040_;
    unsigned char fontLoadStep_1041_;
    char unknown_1042_[4];
    unsigned short flags_1046_;
};

extern "C" void func_020de848(void*);
extern "C" void LoadItemTableByCategories_020dea64(void*, SafeAllocator*, void*, unsigned int, const char*, int);
struct Struct_02072488;
extern "C" void func_02072488(Struct_02072488*);
struct Struct_02013fb4;
extern "C" void func_0207249c(int, int, Struct_02013fb4*, int);
extern "C" void* GetFacilityTags_0206f504(void);
struct Struct_0206f7f4;
extern "C" short func_0206f7f4(Struct_0206f7f4*, int);
struct Struct_020725d8;
extern "C" Struct_ov003_02174a80_4* func_020725d8(Struct_020725d8*, int);
struct Struct_ov003_02174114_4;
extern "C" void func_ov003_02174408(Struct_ov003_02174114_4*);
#if !defined(jpn)
#endif
struct BGLayer_0204b12c;
struct BGLayer_02020cb8_5;
extern "C" void MapVRAMBanksToMainBG(int);
extern "C" void MapVRAMBanksToMainObj(int);
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;
struct BGLayer_02020cb8_2;
struct TextWindow_0204c7a8;
extern "C" void SetTextWindowBuffers_0204c7a8(TextWindow_0204c7a8*, SafeAllocator*, int, unsigned int);
struct Struct_0207f914;
extern "C" void func_0207f914(Struct_0207f914*, int, int, int);
extern "C" int UpdateMenuLayoutLoad_0207f9f4(void*);
extern "C" void CenterMenuLayoutText_0208108c(void*, int);
extern "C" Struct_ov003_02174a80* GetMessageWindow_020421a0(void);
extern "C" void OpenShopGoldWindow_ov003_02176798(void*);

extern const char* gItemDataPath_020f2a38;
extern const char* data_020f2a30;
extern char data_ov003_0217fab4[];
extern char data_ov003_02180af4[];
extern char data_ov003_02180b10[];
extern char data_ov003_02180b2c[];
extern const unsigned char data_ov003_0217fa94[];
extern const unsigned char data_ov003_0217fa90[];
extern char data_ov003_02180b3f[];
extern char data_ov003_02180b55[];
extern char data_ov003_02180b6f[];
extern char data_ov003_02180b77[];
extern char data_ov003_02180b8d[];

// USA: LoadShop_ov003_02174a80
extern "C" ARM void LoadShop_ov003_02174a80(Struct_ov003_02174a80_5* shop) {
    Struct_ov003_02174a80_7* allocators;
    BackgroundLoader* backgroundLoader;
    Struct_ov003_02174a80_2* bgLayer;
    int i;
    backgroundLoader = BackgroundLoader::GetInstance();

    if (shop->step_103f_ == 0) {
        backgroundLoader->AddFence();
#if defined(jpn)
        shop->loadTaskId_fec_ = backgroundLoader->QueueLoadGP1(gItemDataPath_020f2a38, 0);
#else
        shop->loadTaskId_fec_ = backgroundLoader->QueueLoadFileInGP2(gItemDataPath_020f2a38, data_020f2a30, 0);
#endif
        shop->step_103f_++;
    } else if (shop->step_103f_ == 1) {
        if (backgroundLoader->GetTaskStatus(shop->loadTaskId_fec_)) {
            void* fileData;
            unsigned int fileSize;
            backgroundLoader->GetLoadedFileByID(shop->loadTaskId_fec_, &fileData, &fileSize);
            SafeAllocator* allocator = &shop->pAllocators_4_->allocators_0_[0];
            allocator->Reset();
            func_020de848((char*)shop + Enum_ov003_02174a80_2164);
            LoadItemTableByCategories_020dea64((char*)shop + Enum_ov003_02174a80_2164, allocator, fileData, fileSize, data_ov003_0217fab4, 9);
            backgroundLoader->RemoveTask(shop->loadTaskId_fec_);
            shop->loadTaskId_fec_ = -1;
            shop->step_103f_++;
        }
    }

    if (shop->step_103f_ == 2) {
        shop->loadTaskId_fec_ = backgroundLoader->QueueLoadFile(data_ov003_02180af4, 0);
        shop->step_103f_++;
    } else if (shop->step_103f_ == 3) {
        if (backgroundLoader->GetTaskStatus(shop->loadTaskId_fec_)) {
            void* fileData;
            unsigned int fileSize;
            Struct_ov003_02174a80_6 shopTable;
            char filename[0x40];
            char innerFilename[0x20];
            Struct_ov003_02174a80_7* allocatorsForShopData;
            backgroundLoader->GetLoadedFileByID(shop->loadTaskId_fec_, &fileData, &fileSize);
            allocatorsForShopData = shop->pAllocators_4_;
            allocatorsForShopData->allocators_0_[1].Reset();
            func_02072488((Struct_02072488*)&shopTable);
            func_0207249c((int)&shopTable, (int)&allocatorsForShopData->allocators_0_[1], (Struct_02013fb4*)((int)fileData), fileSize);
            shop->shopId_1034_ = func_0206f7f4((Struct_0206f7f4*)GetFacilityTags_0206f504(), 0);
            Struct_ov003_02174a80_4* shopRecord = func_020725d8((Struct_020725d8*)&shopTable, shop->shopId_1034_);
            func_ov003_02174408((Struct_ov003_02174114_4*)&shop->unknown_834_);
            shop->unknown_834_ = 0x63;
            shop->itemCount_835_ = 5;
            shop->itemIds_848_[0] = 0x3386;
            shop->itemIds_848_[1] = 0x2fa5;
            shop->itemIds_848_[2] = 0x43f2;
            shop->itemIds_848_[3] = 0x4e36;
            shop->itemIds_848_[4] = 0x4e36 + 0x490;
            if (shopRecord != 0) {
                short itemCount = 0;
                short i = 0;
                for (; i < 0x12; i++) {
                    shop->itemIds_848_[i] = shopRecord->itemIds_4_[i];
                    shop->unknown_836_[i] = 0;
                    if (shop->itemIds_848_[i] <= 0) {
                        shop->itemIds_848_[i] = -1;
                    } else {
                        itemCount++;
                    }
                }
                shop->unknown_834_ = 0x63;
                shop->itemCount_835_ = itemCount;
                shop->stringFileNumber_86e_ = shopRecord->stringFileNumber_2_;
                shop->pricePercent_86c_ = shopRecord->pricePercent_28_;
                shop->shopKind_870_ = shopRecord->shopKind_2a_;
            }
            backgroundLoader->RemoveTask(shop->loadTaskId_fec_);
            shop->loadTaskId_fec_ = -1;
            shop->step_103f_++;
            allocatorsForShopData = shop->pAllocators_4_;
            allocatorsForShopData->allocators_0_[1].Reset();
#if defined(jpn)
            ((StringList*)((char*)shop + 0xc))->LoadFromFileEXT((SafeAllocator*)(&allocatorsForShopData->allocators_0_[1]), (const char*)(data_ov003_0217ed74), (const char*)(0), (short)(shop->stringFileNumber_86e_ - 1), -1);
#else
            sprintf(filename, data_ov003_02180b10, shop->stringFileNumber_86e_ - 1);
            sprintf(innerFilename, data_ov003_02180b2c, shop->stringFileNumber_86e_ - 1);
            ((StringList*)((char*)shop + 0xc))->LoadFromFileEXT((SafeAllocator*)(&allocatorsForShopData->allocators_0_[1]), (const char*)(filename), (const char*)(innerFilename), 0, -1);
#endif
        }
    } else if (shop->step_103f_ == 4) {
        if (((int)((StringList*)((char*)shop + 0xc))->LoadFromFile((const char*)(0), (const char*)(0)))) {
            shop->step_103f_++;
        }
    }

    if (shop->step_103f_ == 5) {
        allocators = shop->pAllocators_4_;
        allocators->allocators_0_[4].Reset();
        for (i = 0; i < 2; i++) {
            bgLayer = &shop->bgLayers_8a0_[i];
            ((BGLayer*)((unsigned char*)bgLayer))->ConfigureTextMode(0);
            bgLayer->isSubScreen_1c_0_ = 0;
            bgLayer->bgIndex_1c_4_ = data_ov003_0217fa94[i];
            ((BGLayer*)(bgLayer))->SetPriority(data_ov003_0217fa90[i]);
            ((BGLayer*)((BGLayer_0204b12c*)bgLayer))->AllocateIndexBuffer((SafeAllocator*)(&allocators->allocators_0_[4]));
            ((BGLayer*)((BGLayer_02020cb8_5*)bgLayer))->SetOffset(0, 0);
        }
        MapVRAMBanksToMainBG(0x10);
        BG1CNT = (BG1CNT & 0x43) | 0x1d00;
        BG2CNT = (BG2CNT & 0x43) | 0x1e00;
        BG3CNT = (BG3CNT & 0x43) | 0x308 | 0x1c00;
        ColorEffect_ConfigureAlphaBlend(0x4000050, 2, 1, 10, 6);
        shop->loadTaskId_fec_ = backgroundLoader->QueueLoadFile(data_ov003_02180b3f, 0);
        shop->step_103f_++;
    } else if (shop->step_103f_ == 6) {
        if (backgroundLoader->GetTaskStatus(shop->loadTaskId_fec_)) {
            int innerName;
            void* fileData;
            unsigned int fileSize;
            void* innerFiles[12];
            int innerLengths[12];
            backgroundLoader->GetLoadedFileByID(shop->loadTaskId_fec_, &fileData, &fileSize);
            int numFiles = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)fileData));
            for (i = 0; i < numFiles; i++) {
                innerFiles[i] = GetFileInPACByIndex((void*)((PacEntry_02020aec*)fileData), i, (const char**)((void**)&innerName), (unsigned int*)(&innerLengths[i]));
            }
            allocators = shop->pAllocators_4_;
            for (i = 0; i < numFiles; i++) {
                if (innerFiles[i] != 0) {
                    ((BGLayer*)(&shop->bgLayers_8a0_[1]))->ProcessGraphicsFile((const void*)innerFiles[i], (SafeAllocator*)(&allocators->allocators_0_[4]), innerLengths[i]);
                }
            }
            backgroundLoader->RemoveTask(shop->loadTaskId_fec_);
            shop->loadTaskId_fec_ = -1;
            bgLayer = &shop->bgLayers_8a0_[1];
            bgLayer->numTileEntries_4_ = 3;
            for (i = 0; i < 2; i++) {
                bgLayer = &shop->bgLayers_8a0_[i];
                ((BGLayer*)(bgLayer))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
                ((BGLayer*)((BGLayer_02020cb8_2*)bgLayer))->CleanCacheAndUploadIndexBuffer((const void*)(0));
            }
            shop->pCharacterData_ff4_ = allocators->allocators_0_[4].Allocate(0x5000);
            for (i = 0; i < 8; i++) {
                Struct_ov003_02174a80_3* window = &shop->textWindows_8e0_[i];
                SetTextWindowBuffers_0204c7a8((TextWindow_0204c7a8*)window, &allocators->allocators_0_[4], (int)shop->pCharacterData_ff4_, 0x4cc);
                window->pBGLayer_4_ = &shop->bgLayers_8a0_[1];
            }
            shop->step_103f_++;
        }
    }

    if (shop->step_103f_ == 7) {
        Struct_ov003_02174a80_7* allocatorsForMenuLayout = shop->pAllocators_4_;
        allocatorsForMenuLayout->allocators_0_[5].Reset();
#if defined(jpn)
        func_02080654(shop->pMenuLayout_89c_, &allocatorsForMenuLayout->allocators_0_[5], data_ov003_0217eda8);
#else
        func_0207f914((Struct_0207f914*)shop->pMenuLayout_89c_, (int)&allocatorsForMenuLayout->allocators_0_[5], (int)data_ov003_02180b55, (int)data_ov003_02180b6f);
#endif
        shop->step_103f_++;
    } else if (shop->step_103f_ == 8) {
        int loadResult = UpdateMenuLayoutLoad_0207f9f4(shop->pMenuLayout_89c_);
        if (loadResult == 0) {
            shop->step_103f_++;
        }
        if (loadResult < 0) {
            shop->state_103e_ = 9;
        }
    }

    if (shop->step_103f_ == 9) {
        void* menuLayout = shop->pMenuLayout_89c_;
        CenterMenuLayoutText_0208108c(menuLayout, 0x21);
        CenterMenuLayoutText_0208108c(menuLayout, 0x2c);
        CenterMenuLayoutText_0208108c(menuLayout, 0x3c);
        CenterMenuLayoutText_0208108c(menuLayout, 0x51);
#if !defined(jpn)
        CenterMenuLayoutText_0208108c(menuLayout, 0x52);
        CenterMenuLayoutText_0208108c(menuLayout, 0x55);
#endif
        CenterMenuLayoutText_0208108c(menuLayout, 0x5c);
        CenterMenuLayoutText_0208108c(menuLayout, 0x5f);
        CenterMenuLayoutText_0208108c(menuLayout, 0x63);
        CenterMenuLayoutText_0208108c(menuLayout, 0x70);
        CenterMenuLayoutText_0208108c(menuLayout, 0x71);
        CenterMenuLayoutText_0208108c(menuLayout, 0x75);
        CenterMenuLayoutText_0208108c(menuLayout, 0xd2);
        BG0CNT = (BG0CNT & ~3) | 3;
        BG1CNT = (BG1CNT & ~3) | 2;
        BG2CNT = (BG2CNT & ~3) | 1;
        BG3CNT = (BG3CNT & ~3) | 0;
        MapVRAMBanksToMainObj(0x20);
        DISPCNT = (DISPCNT & 0xffcfffef) | 0x10;
        DISPCNT = (DISPCNT & ~0x1f00) | 0x1700;
#if defined(jpn)
        shop->loadTaskId_fec_ = backgroundLoader->QueueLoadFile(data_ov003_0217edc6, 0);
#else
        shop->loadTaskId_fec_ = backgroundLoader->QueueLoadFileInGP2(data_ov003_02180b77, data_ov003_02180b8d, 0);
#endif
        shop->step_103f_++;
    } else if (shop->step_103f_ == 10) {
        if (backgroundLoader->GetTaskStatus(shop->loadTaskId_fec_)) {
            int innerName;
            void* fileData;
            unsigned int fileSize;
            int innerLength;
            backgroundLoader->GetLoadedFileByID(shop->loadTaskId_fec_, &fileData, &fileSize);
            int numFiles = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)fileData));
            allocators = shop->pAllocators_4_;
            allocators->allocators_0_[3].Reset();
            for (i = 0; i < numFiles; i++) {
                void* innerFile = GetFileInPACByIndex((void*)((PacEntry_02020aec*)fileData), i, (const char**)((void**)&innerName), (unsigned int*)(&innerLength));
                ((OBJSpriteSet*)((char*)shop + Enum_ov003_02174a80_2008))->LoadFromNitroFile((void*)(innerFile), innerLength, (SafeAllocator*)(&allocators->allocators_0_[3]));
            }
            backgroundLoader->RemoveTask(shop->loadTaskId_fec_);
            shop->loadTaskId_fec_ = -1;
            Struct_ov003_02174a80* messageWindow = GetMessageWindow_020421a0();
            messageWindow->pSpriteSet_2d8_ = (char*)shop + Enum_ov003_02174a80_2008;
            messageWindow->pMetatiles_2dc_ = shop->pMetatiles_830_;
            if (shop->pYesNoWindow_0_ != 0) {
                messageWindow->pSpriteList_2e0_ = shop->pYesNoWindow_0_->pSpriteList_20_;
            }
            messageWindow->cursorSpriteId_2e4_ = 0;
            messageWindow->isAnimationUpdateEnabled_2e6_ = 0;
            shop->step_103f_++;
        }
    }

    if (shop->step_103f_ == 11) {
        if (GetMessageWindow_020421a0()->messageState_9a0_ == 3) {
            shop->flags_1046_ |= 0x40;
            shop->fontLoadStep_1041_ = 0;
            OpenShopGoldWindow_ov003_02176798(shop);
            shop->state_103e_ = 1;
            shop->step_103f_ = 0;
        }
    }
}
