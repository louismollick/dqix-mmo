#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Filesystem/BackgroundLoader.h"
#include "NitroSDK/Graphics.h"
#include "NitroSDK/ColorEffects.h"
#include "Graphics/BGLayer.h"
#include "Resource/PAC.h"

#if defined(jpn)
#define data_ov012_0218af75 data_ov012_0218bcec
#define data_ov012_0218af78 data_ov012_0218bcef
enum { Enum_ov012_02185f74_4988 = 0x134c, Enum_ov012_02185f74_5004 = 0x1358 };
#else
enum { Enum_ov012_02185f74_4988 = 0x137c, Enum_ov012_02185f74_5004 = 0x138c };
#endif

struct Struct_ov012_02185f74_3
{
    char unknown_0_[0x1c];
    unsigned char isSubScreen_1c_0_ : 4;
    unsigned char bgIndex_1c_4_ : 4;
    unsigned char unknown_1d_;
    char unknown_1e_[2];
};

struct Struct_ov012_02185f74_4
{
    void* unknown_0_;
    Struct_ov012_02185f74_3* pBGLayer_4_;
    char unknown_8_[0xe0 - 8];
};

struct Struct_02000c9c_44
{
    int unknown_0_, unknown_4_, unknown_8_, unknown_c_;
    unsigned char unknown_10_;
    int unknown_14_, unknown_18_, unknown_1c_, unknown_20_, unknown_24_, unknown_28_, unknown_2c_;
};

struct Struct_02000c9c_45
{
    Struct_02000c9c_44 unknown_0_;
    int unknown_30_, unknown_34_;
    short unknown_38_, unknown_3a_;
    int unknown_3c_, unknown_40_, unknown_44_, unknown_48_;
    unsigned char unknown_4c_, unknown_4d_, unknown_4e_;
};

struct Struct_02000c9c_42
{
    Struct_02000c9c_44 unknown_0_;
    int unknown_30_;
    short unknown_34_;
    unsigned char unknown_36_, unknown_37_, unknown_38_, unknown_39_, unknown_3a_;
    unsigned char unknown_3b_, unknown_3c_, unknown_3d_;
};

struct Struct_ov012_02185f74
{
    unsigned int unknown_0_;
    Struct_02000c9c_45 unknown_4_;
    Struct_02000c9c_42 unknown_54_;
    unsigned char unknown_94_, unknown_95_;
    Struct_ov012_02185f74_3* pBGLayers_98_;
    Struct_ov012_02185f74_4* unknown_9c_;
    unsigned short unknown_a0_, unknown_a2_, unknown_a4_, unknown_a6_;
    unsigned short unknown_a8_, unknown_aa_, unknown_ac_, unknown_ae_;
    unsigned char unknown_b0_, unknown_b1_, bgLayerCount_b2_, unknown_b3_;
    unsigned char unknown_b4_, unknown_b5_, unknown_b6_, unknown_b7_, unknown_b8_;
};

struct Struct_ov012_02185f74_2
{
#if !defined(jpn)
    void* unknown_0_;
    void* unknown_4_;
#endif
    struct Struct_02000c9c_43 {
        unsigned short unknown_0_;
        unsigned short unknown_2_;
    } unknown_8_[4];
    unsigned char unknown_18_;
    unsigned char unknown_19_;
    unsigned short unknown_1a_;
    unsigned int unknown_1c_;
#if defined(jpn)
    SafeAllocator allocators_20_[6];
#else
    SafeAllocator allocators_20_[7];
#endif
    Struct_ov012_02185f74 windowManager_ac_;
    Struct_ov012_02185f74_3 bgLayers_168_[3];
    Struct_ov012_02185f74_4 textWindows_1c8_[13];
};

struct BGLayer_0204b12c;
struct BGLayer_02020cb8_5;
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;
struct BGLayer_02020cb8_2;
struct TextWindow_0204c7a8;
struct TextWindowManager_0205cf78;
struct TextWindow_0205cf78_2;

extern "C" void SetTextWindowBuffers_0204c7a8(TextWindow_0204c7a8* window, SafeAllocator* allocator, int characterData, unsigned int screenDataSize);
extern "C" void SetTextWindowArray_0205cf78(TextWindowManager_0205cf78* windowManager, TextWindow_0205cf78_2* textWindows, unsigned char textWindowCapacity);

extern "C" const unsigned char data_ov012_0218af75[3];
extern "C" const unsigned char data_ov012_0218af78[3];

// USA: LoadProfileMenuWindows_ov012_02185f74
extern "C" ARM void LoadProfileMenuWindows_ov012_02185f74(Struct_ov012_02185f74_2* profileMenu)
{
    Struct_ov012_02185f74_3* bgLayer;
    int innerFileCount;
    BackgroundLoader* backgroundLoader;
    Struct_ov012_02185f74_4* textWindow;
    void* innerFileName;
    void* pacFile;
    unsigned int pacFileSize;
    int innerFileSize;
    backgroundLoader = BackgroundLoader::GetInstance();
    profileMenu->allocators_20_[0].Reset();
    for (int i = 0; i < 3; i++)
    {
        bgLayer = &profileMenu->bgLayers_168_[i];
        ((BGLayer*)((unsigned char*)bgLayer))->ConfigureTextMode(0);
        bgLayer->isSubScreen_1c_0_ = 0;
        bgLayer->bgIndex_1c_4_ = data_ov012_0218af75[i];
        ((BGLayer*)(bgLayer))->SetPriority(data_ov012_0218af78[i]);
        ((BGLayer*)((BGLayer_0204b12c*)bgLayer))->AllocateIndexBuffer((SafeAllocator*)(&profileMenu->allocators_20_[0]));
        ((BGLayer*)((BGLayer_02020cb8_5*)bgLayer))->SetOffset(0, 0);
    }
    BG1CNT = (BG1CNT & 0x43) | 0x1d00;
    BG2CNT = (BG2CNT & 0x43) | 0x1e00;
    BG3CNT = (BG3CNT & 0x43) | 0x1f08;
    ColorEffect_ConfigureAlphaBlend(0x4000050, 2, 1, 10, 6);

    backgroundLoader->GetLoadedFileByID(*(int*)((char*)profileMenu + Enum_ov012_02185f74_5004), &pacFile, &pacFileSize);
    innerFileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)pacFile));
    for (int i = 0; i < innerFileCount; i++)
    {
        void* innerFile = GetFileInPACByIndex((void*)((PacEntry_02020aec*)pacFile), i, (const char**)(&innerFileName), (unsigned int*)(&innerFileSize));
        if (innerFile != 0)
        {
            ((BGLayer*)(&profileMenu->bgLayers_168_[1]))->ProcessGraphicsFile((const void*)innerFile, (SafeAllocator*)(&profileMenu->allocators_20_[0]), innerFileSize);
            ((BGLayer*)(&profileMenu->bgLayers_168_[2]))->ProcessGraphicsFile((const void*)innerFile, (SafeAllocator*)(&profileMenu->allocators_20_[0]), innerFileSize);
        }
    }
    for (int i = 0; i < 3; i++)
    {
        bgLayer = &profileMenu->bgLayers_168_[i];
        ((BGLayer*)(bgLayer))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
        ((BGLayer*)((BGLayer_02020cb8_2*)bgLayer))->CleanCacheAndUploadIndexBuffer((const void*)(0));
    }
    char* profileMenuBytes = (char*)profileMenu;
    *(void**)(profileMenuBytes + Enum_ov012_02185f74_4988) = profileMenu->allocators_20_[0].Allocate(0x7800);
    for (int i = 0; i < 13; i++)
    {
        textWindow = &profileMenu->textWindows_1c8_[i];
        SetTextWindowBuffers_0204c7a8((TextWindow_0204c7a8*)textWindow, &profileMenu->allocators_20_[0], (int)*(void**)(profileMenuBytes + Enum_ov012_02185f74_4988), 0x800);
        textWindow->pBGLayer_4_ = &profileMenu->bgLayers_168_[1];
    }
    profileMenu->windowManager_ac_.pBGLayers_98_ = profileMenu->bgLayers_168_;
    profileMenu->windowManager_ac_.bgLayerCount_b2_ = 3;
    SetTextWindowArray_0205cf78((TextWindowManager_0205cf78*)&profileMenu->windowManager_ac_, (TextWindow_0205cf78_2*)profileMenu->textWindows_1c8_, 13);
    backgroundLoader->RemoveTask(*(int*)((char*)profileMenu + Enum_ov012_02185f74_5004));
    *(int*)((char*)profileMenu + Enum_ov012_02185f74_5004) = -1;
}
