#if defined(jpn)
#define R(j,u) (j)
#define data_ov006_0215ffb4 data_ov006_02161318
#define data_ov006_0215ffc0 data_ov006_0216131b
#define data_ov006_0215ffc4 data_ov006_02161328
#define data_ov006_0215ffca data_ov006_02161336
#define data_ov006_0215ffe2 data_ov006_0216132e
#define data_ov006_0215fff4 data_ov006_02161346
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Filesystem/BackgroundLoader.h"

struct Struct_ov006_021536e0;
struct Struct_ov006_02154614;

extern "C" void func_ov006_021547c8(Struct_ov006_02154614*);
extern "C" void func_ov006_02153730(Struct_ov006_021536e0*);
extern "C" char* GetMessageWindow_020421a0();

struct KrakPotMenu_ov006_02157a60 {
#if !defined(jpn)
    int unknown_0_;
    char** pRowNames_4_;
#endif
    void* unknown_8_;
    SafeAllocator* pAllocators_c_;
    Struct_ov006_02154614* unknown_10_;
    void* unknown_14_;
    void* unknown_18_;
    void* unknown_1c_;
    void* pTextWindows_20_;
    void* pMetatiles_24_;
    void* pSpriteList_28_;
    void* pFirstRecipe_2c_;
    void* pPageFirstRecipe_30_;
    void* pRecipe_34_;
    void* unknown_38_;
    char unknown_3c_[8];
    short* pCursorTextId_44_;
    short** unknown_48_;
    unsigned char** unknown_4c_;
    unsigned short* pEntryCounts_50_;
    int unknown_54_[0x20 / 4];
    int unknown_74_[0x28 / 4];
    int unknown_9c_[0xc / 4];
    unsigned short repeatedKey_a8_;
    unsigned char unknown_aa_;
    int spriteSet_ac_[0x54 / 4];
    int unknown_100_[0x4c / 4];
    int unknown_14c_[0xc / 4];
    int stringList_158_[0x18 / 4];
    char itemNames_170_[0xc];
    int unknown_17c_[4][0x74 / 4];
#if defined(jpn)
    char unknown_344_[8];
#endif
    int unknown_34c_;
    int cursorFlags_350_;
    int loadTaskId_354_;
    int unknown_358_;
};

// USA: ReleaseKrakPotMenu_ov006_02157cc0
extern "C" ARM void ReleaseKrakPotMenu_ov006_02157cc0(KrakPotMenu_ov006_02157a60* menu)
{
    if (menu->unknown_10_ != 0)
    {
        func_ov006_021547c8(menu->unknown_10_);
        menu->unknown_10_ = 0;
    }
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    if (menu->loadTaskId_354_ >= 0)
    {
        backgroundLoader->RemoveTask(menu->loadTaskId_354_);
        menu->loadTaskId_354_ = -1;
    }
    if (menu->unknown_358_ >= 0)
    {
        backgroundLoader->RemoveTask(menu->unknown_358_);
        menu->unknown_358_ = -1;
    }
    func_ov006_02153730((Struct_ov006_021536e0*)menu->unknown_74_);
    *(int*)(GetMessageWindow_020421a0() + R(0x228, 0x2d8)) = 0;
    if (menu->pAllocators_c_ == 0)
        return;
    for (unsigned char i = 0; i < 10; i++)
    {
        if (menu->pAllocators_c_[i].GetSignedAllocator() != 0)
            menu->pAllocators_c_[i].Destroy();
    }
}
