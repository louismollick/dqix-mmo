#include <globaldefs.h>
#include "NitroSDK/Memory/AllocatorUnion.h"

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

struct Struct_ov015_0218b828_3
{
    char* pLabel_0_;
    char* pFileName_4_;
    unsigned short unknown_8_;
    unsigned char unknown_a_;
    unsigned char unknown_b_;
};

struct Struct_ov015_0218b828
{
    char* pFileName_0_;
    unsigned short unknown_4_;
    unsigned char unknown_6_;
    Struct_ov015_0218b828* pNext_8_;
};

struct Struct_ov015_0218b828_2
{
    char* pName_0_;
    Struct_ov015_0218b828* pFirstEntry_4_;
};

struct Struct_ov015_0218b810
{
    Struct_ov015_0218b828_3* unknown_0_;
    Struct_ov015_0218b828_2* unknown_4_;
    int entryCount_8_;
    int presetCount_c_;
};

extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);
extern "C" void func_ov015_0218b810(Struct_ov015_0218b810* arg0);

extern AllocatorUnion gMainHeap_02114e20;

// USA: FreeViewerMenuTables_ov015_0218b828
extern "C" ARM void FreeViewerMenuTables_ov015_0218b828(Struct_ov015_0218b810* menuTables)
{
    for (int i = 0; i < menuTables->entryCount_8_; i++)
    {
        if (menuTables->unknown_0_[i].pLabel_0_ != NULL)
        {
            func_02012da4(&gMainHeap_02114e20, menuTables->unknown_0_[i].pLabel_0_);
            menuTables->unknown_0_[i].pLabel_0_ = NULL;
        }
        if (menuTables->unknown_0_[i].pFileName_4_ != NULL)
        {
            func_02012da4(&gMainHeap_02114e20, menuTables->unknown_0_[i].pFileName_4_);
            menuTables->unknown_0_[i].pFileName_4_ = NULL;
        }
    }
    for (int i = 0; i < menuTables->presetCount_c_; i++)
    {
        if (menuTables->unknown_4_[i].pName_0_ != NULL)
        {
            func_02012da4(&gMainHeap_02114e20, menuTables->unknown_4_[i].pName_0_);
            menuTables->unknown_4_[i].pName_0_ = NULL;
        }
        Struct_ov015_0218b828* presetEntry = menuTables->unknown_4_[i].pFirstEntry_4_;
        while (presetEntry != NULL)
        {
            Struct_ov015_0218b828* nextPresetEntry = presetEntry->pNext_8_;
            if (presetEntry->pFileName_0_ != NULL)
            {
                func_02012da4(&gMainHeap_02114e20, presetEntry->pFileName_0_);
                presetEntry->pFileName_0_ = NULL;
            }
            func_02012da4(&gMainHeap_02114e20, presetEntry);
            presetEntry = nextPresetEntry;
        }
    }
    if (menuTables->unknown_0_ != NULL)
    {
        func_02012da4(&gMainHeap_02114e20, menuTables->unknown_0_);
        menuTables->unknown_0_ = NULL;
    }
    if (menuTables->unknown_4_ != NULL)
    {
        func_02012da4(&gMainHeap_02114e20, menuTables->unknown_4_);
        menuTables->unknown_4_ = NULL;
    }
    func_ov015_0218b810(menuTables);
}
