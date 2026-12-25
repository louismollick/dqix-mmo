#if defined(jpn)
#define R(j,u) (j)
#define data_ov014_02189692 data_ov014_0218a4a3
#define data_ov014_021896a7 data_ov014_0218a4b8
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Graphics/LightingManager.h"
#include "Resource/Brightness.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/PAC.h"

#if defined(jpn)
#define func_020c54a4 func_020c6f70
#endif

#define BG0CNT (*(volatile unsigned short*)(0x04000008))
#define BG1CNT (*(volatile unsigned short*)(0x0400000a))
#define BG2CNT (*(volatile unsigned short*)(0x0400000c))
#define BG3CNT (*(volatile unsigned short*)(0x0400000e))
#define DISPCNT (*(volatile unsigned int*)0x04000000)
#define BGCNT_MASK_PRIORITY 3
#define BGCNT_MASK_MOSAIC 0x40

struct Struct_ov006_0215b7e8 {
    short unknown_0_;
    unsigned short unknown_2_;
    short* unknown_4_;
    short unknown_8_;
    short unknown_a_;
    short unknown_c_;
    short unknown_e_;
    short unknown_10_;
    short unknown_12_;
    short unknown_14_;
    unsigned char flags_16_;
    unsigned char unknown_17_;
};

struct Struct_ov006_021580b8 {
    char unknown_0_[0x14];
    int positionX_14_;
    int positionY_18_;
    char unknown_1c_[6];
    unsigned char unknown_22_;
    char unknown_23_[2];
    unsigned char unknown_25_;
    unsigned char unknown_26_;
    char unknown_27_;
};

struct Struct_ov008_02188d74;
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;

struct Struct_ov014_02184dcc {
    void** unknown_0_;
    Struct_ov008_02188d74* pSpriteSet_4_;
    Struct_ov006_021580b8* pButtonIcons_8_;
    char unknown_c_[0x3c - 0xc];
    SafeAllocator* unknown_3c_;
    void* pModelObject_40_;
    void* pCamera_44_;
    char unknown_48_[0x58 - 0x48];
    void* pLayout_58_;
    char unknown_5c_[0x6c - 0x5c];
    int loadTaskId_6c_;
    int unknown_70_;
    int animationIndex_74_;
    int unknown_78_;
    unsigned char state_7c_;
    unsigned char loadStep_7d_;
    unsigned char unknown_7e_;
    unsigned char step_7f_;
    unsigned char textPage_80_;
    unsigned char flags_81_;
};

struct Struct_ov014_02189800 {
    char unknown_0_[0xc];
    void* pPreviousCamera_c_;
};
extern Struct_ov014_02189800 data_ov014_02189800;
extern char data_ov014_02189692[];
extern char data_ov014_021896a7[];

extern "C" void ResetLayout_ov023_021e20c0(void* layout);
extern "C" int LoadLayout_ov023_021e20f0(void* layout, SafeAllocator* allocator, void* fileData, unsigned int fileSize);
extern "C" Struct_ov006_0215b7e8* func_ov014_021842a0(void* arg0, short arg1);
extern "C" void GetLayoutGroupFirstElementPosition_ov023_021e2bdc(void* layout, int groupId, short* outX, short* outY);
extern "C" void* GetFollowCamera_020100f8(char* gameState);
extern "C" void InitFollowCamera_020a2010(void* storage);
extern "C" void SetCameraTarget_0202e5c8(unsigned char* camera, int x, int y, int z);
extern "C" void SetCameraOrbit_0202e5d8(void* camera, int angle, int height, int distance);
extern "C" void UpdateCamera_0202e0a4(void* camera);
extern "C" void DisableCameraFollow_020a27a0(void* camera);
extern "C" void SetCamera_020100c4(GameState* gameState, int camera);
extern "C" void func_020c54a4(int, unsigned int, unsigned int, unsigned short);
extern "C" void Set3DClearColorAndDepth_020c5588(int, int, int, int, int);

#define HIDE_ELEMENT(layout, id)                                        \
    {                                                                   \
        Struct_ov006_0215b7e8* element = func_ov014_021842a0(layout, id);       \
        if (element != NULL)                                            \
            element->flags_16_ &= ~1;                                      \
    }

// USA: LoadMonsterPageGraphics_ov014_0218580c
extern "C" ARM void LoadMonsterPageGraphics_ov014_0218580c(Struct_ov014_02184dcc* monsterPage) {
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    if (monsterPage->loadStep_7d_ == 0) {
        BG1CNT = (BG1CNT & (BGCNT_MASK_PRIORITY | BGCNT_MASK_MOSAIC)) | (0x1f << 8);
        monsterPage->flags_81_ |= 0x10;
        monsterPage->loadStep_7d_++;
    }

    if (monsterPage->loadStep_7d_ == 1) {
        ResetLayout_ov023_021e20c0(monsterPage->pLayout_58_);
        monsterPage->loadTaskId_6c_ = backgroundLoader->QueueLoadFile(data_ov014_02189692, NULL);
        monsterPage->loadStep_7d_++;
    }

    if (monsterPage->loadStep_7d_ == 2 && backgroundLoader->GetTaskStatus(monsterPage->loadTaskId_6c_)) {
        void* layoutFile;
        unsigned int layoutFileSize;
        backgroundLoader->GetLoadedFileByID(monsterPage->loadTaskId_6c_, &layoutFile, &layoutFileSize);
        if (layoutFile != NULL) {
            SafeAllocator* allocators = monsterPage->unknown_3c_;
            allocators[3].Reset();
            LoadLayout_ov023_021e20f0(monsterPage->pLayout_58_, &allocators[3], layoutFile, layoutFileSize);
            HIDE_ELEMENT(monsterPage->pLayout_58_, 1);
        }
        backgroundLoader->RemoveTask(monsterPage->loadTaskId_6c_);
        monsterPage->loadTaskId_6c_ = -1;
        monsterPage->loadTaskId_6c_ = backgroundLoader->QueueLoadFile(data_ov014_021896a7, NULL);
        monsterPage->loadStep_7d_++;
    }

    if (monsterPage->loadStep_7d_ == 3 && backgroundLoader->GetTaskStatus(monsterPage->loadTaskId_6c_)) {
        void* spriteFileName;
        void* spritePac;
        unsigned int spritePacSize;
        int spriteFileSize;
        backgroundLoader->GetLoadedFileByID(monsterPage->loadTaskId_6c_, &spritePac, &spritePacSize);
        int spriteFileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)spritePac));
        monsterPage->unknown_3c_[5].Reset();
        for (int i = 0; i < spriteFileCount; i++) {
            void* spriteFile = GetFileInPACByIndex((void*)((PacEntry_02020aec*)spritePac), i, (const char**)(&spriteFileName), (unsigned int*)(&spriteFileSize));
            if (spriteFile != NULL)
                ((OBJSpriteSet*)(monsterPage->pSpriteSet_4_))->LoadFromNitroFile((void*)(spriteFile), spriteFileSize, (SafeAllocator*)(&monsterPage->unknown_3c_[5]));
        }

        short elementX = 0;
        short elementY = 0;
        Struct_ov006_021580b8* buttonIcon;
        HIDE_ELEMENT(monsterPage->pLayout_58_, 0x1a);
        GetLayoutGroupFirstElementPosition_ov023_021e2bdc(monsterPage->pLayout_58_, 0x1a, &elementX, &elementY);
        buttonIcon = &monsterPage->pButtonIcons_8_[0];
        buttonIcon->positionX_14_ = elementX << 12;
        buttonIcon->positionY_18_ = elementY << 12;
        buttonIcon->unknown_22_ = 0x21;
        buttonIcon->unknown_26_ = 0;
        HIDE_ELEMENT(monsterPage->pLayout_58_, 0x1b);
        GetLayoutGroupFirstElementPosition_ov023_021e2bdc(monsterPage->pLayout_58_, 0x1b, &elementX, &elementY);
        buttonIcon = &monsterPage->pButtonIcons_8_[1];
        buttonIcon->positionX_14_ = elementX << 12;
        buttonIcon->positionY_18_ = elementY << 12;
        buttonIcon->unknown_22_ = 0x22;
        buttonIcon->unknown_26_ = 0;
        GetLayoutGroupFirstElementPosition_ov023_021e2bdc(monsterPage->pLayout_58_, 0x14, &elementX, &elementY);
        buttonIcon = &monsterPage->pButtonIcons_8_[2];
        buttonIcon->positionX_14_ = elementX << 12;
        buttonIcon->positionY_18_ = elementY << 12;
        buttonIcon->unknown_22_ = 0x20;
        buttonIcon->unknown_26_ = 0;
        backgroundLoader->RemoveTask(monsterPage->loadTaskId_6c_);
        monsterPage->loadTaskId_6c_ = -1;
        monsterPage->loadStep_7d_++;
    }

    if (monsterPage->loadStep_7d_ == 4) {
        BG0CNT = (BG0CNT & ~BGCNT_MASK_PRIORITY);
        BG1CNT = (BG1CNT & ~BGCNT_MASK_PRIORITY) | 1;
        BG2CNT = (BG2CNT & ~BGCNT_MASK_PRIORITY) | 2;
        BG3CNT = (BG3CNT & ~BGCNT_MASK_PRIORITY) | 3;
        DISPCNT = (DISPCNT & ~0x1f00) | (0x13 << 8);
        GameState* gameState = GameState::GetInstance();
        data_ov014_02189800.pPreviousCamera_c_ = GetFollowCamera_020100f8((char*)gameState);
        InitFollowCamera_020a2010(monsterPage->pCamera_44_);
        SetCameraTarget_0202e5c8((unsigned char*)monsterPage->pCamera_44_, 0, 0, 0);
        SetCameraOrbit_0202e5d8(monsterPage->pCamera_44_, 0, 0, 0xa000);
        UpdateCamera_0202e0a4(monsterPage->pCamera_44_);
        DisableCameraFollow_020a27a0(monsterPage->pCamera_44_);
        SetCamera_020100c4(gameState, (int)monsterPage->pCamera_44_);
        GameResources* gameResources = GetGameResources();
        SetFlags04(gameResources, 0x6093e);
        ClearFlags04(gameResources, 0x20);
        func_020c54a4(0, 0, 0, 0);
        Set3DClearColorAndDepth_020c5588(0, 0, 0x7fff, 0, 0);
        LightingManager::GetInstance()->fogEnabled_ = false;
        monsterPage->state_7c_ = 1;
        monsterPage->loadStep_7d_ = 0;
    }
}
