#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Graphics.h"
#include "NitroSDK/Interrupts.h"
#include "NitroSDK/VRAM.h"
#include "Graphics/BGLayer.h"
#include "Resource/PAC.h"




#define SUB_BG0_SCROLL (*(volatile unsigned int*)0x04001010)

struct Struct_ov003_021594c4 {
    unsigned char unknown_0_[0x1c];
    unsigned char isSubScreen_1c_0_ : 4;
    unsigned char bgIndex_1c_4_ : 4;
    unsigned char screenBlockCount_1d_;
    unsigned char unknown_1e_[2];
};

struct BGLayer_02020cb8;
struct BGLayer_0204b12c;
struct BGLayer_0204af38;
struct PacEntry_02020aec;
struct PacEntry_02020cb8_4;
struct BGLayer_0204b8d0;
struct BGLayer_02020cb8_2;
struct Struct_02000c9c_8;

extern "C" void SetSubBGMode_020c3984(unsigned int);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion*, unsigned int);
extern "C" void func_02012da4(AllocatorUnion*, void*);
extern "C" int func_0200fb08(Struct_02000c9c_8*);
extern "C" void func_020ca458(unsigned int, void*, unsigned int);

extern AllocatorUnion gMainHeap_02114e20;
extern const char gTitleBGPath_ov016_0219d030[];

/** The buttons below the title's movie, in the player's language. */
// USA: func_ov016_0218caa8
extern "C" void ShowTitleButtons_ov016_0218caa8()
{
    MapVRAMBanksToLCDC(0x1ff);
    func_020ca458(0, (void*)0x06800000, 0xa4000);
    func_020ca458(0xc0, (void*)0x07000000, 0x400);
    func_020ca458(0, (void*)0x05000000, 0x400);
    func_020ca458(0xc0, (void*)0x07000400, 0x400);
    func_020ca458(0, (void*)0x05000400, 0x400);
    MapVRAMBanksToLCDC(3);
    MapVRAMBanksToSubBG(0x80);
    SetSubBGMode_020c3984(0);
    DISPCNTSUB = (DISPCNTSUB & ~0x1f00) | 0x100;
    BG0CNTSUB &= ~3;
    unsigned short var15 = BG0CNTSUB;
    var15 &= 0x43;
    var15 |= 0xf00;
    BG0CNTSUB = var15;
    SUB_BG0_SCROLL = 0;

    void* var16 = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x2000);
    SafeAllocator var17;
    var17.ResetAllocatorPointer();
    var17.CreateTypeA(var16, 0x2000);
    Struct_ov003_021594c4 var18;
    ((BGLayer*)((BGLayer_02020cb8*)&var18))->Reset();
    var18.isSubScreen_1c_0_ = 1;
    var18.bgIndex_1c_4_ = 0;
    ((BGLayer*)(&var18))->SetPriority(0);
    ((BGLayer*)((unsigned char*)&var18))->ConfigureTextMode(0);
    ((BGLayer*)((BGLayer_0204b12c*)&var18))->AllocateIndexBuffer((SafeAllocator*)(&var17));
    ((BGLayer*)((BGLayer_0204af38*)&var18))->AllocateSprites(5, (SafeAllocator*)(&var17));
    int var19;
    BackgroundLoader* var20 = BackgroundLoader::GetInstance();
    var20->MaybeReset();
    var19 = var20->QueueLoadFile(gTitleBGPath_ov016_0219d030, NULL);
    void* var21;
    void* var22;
    unsigned int var23;
    for (;;)
    {
        if (var20->GetTaskStatus(var19) != 0)
        {
            var20->GetLoadedFileByID(var19, &var22, &var23);
            int var24 = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)var22));
            for (int var25 = 0; var25 < var24; var25++)
            {
                int var26;
                void* var27 = GetFileInPACByIndex((void*)((PacEntry_02020aec*)var22), var25, (const char**)(&var21), (unsigned int*)(&var26));
                if (var27 != NULL)
                {
                    ((BGLayer*)(&var18))->ProcessGraphicsFile((const void*)var27, (SafeAllocator*)(&var17), var26);
                }
            }
            var20->RemoveTask(var19);
            int var28 = 0;
            switch (func_0200fb08((Struct_02000c9c_8*)GameState::GetInstance()))
            {
            case 2:
                var28 = 1;
                break;
            case 3:
                var28 = 3;
                break;
            case 4:
                var28 = 2;
                break;
            case 5:
                var28 = 4;
                break;
            }
            ((BGLayer*)((BGLayer_0204b8d0*)&var18))->BlitSpriteByIndex(0, 0, 0, 0, 0, 32, 25, 0xffff);
            if (var28 > 0)
            {
                ((BGLayer*)((BGLayer_0204b8d0*)&var18))->BlitSpriteByIndex((unsigned char)var28, 0, 0, 0, 17, 32, 25, 0xffff);
            }
            ((BGLayer*)((BGLayer_02020cb8_2*)&var18))->CleanCacheAndUploadIndexBuffer((const void*)(NULL));
            break;
        }
        var20->RemoveAllLocks();
    }
    if (var17.GetSignedAllocator() != NULL)
    {
        var17.Destroy();
    }
    if (var16 != NULL)
    {
        func_02012da4(&gMainHeap_02114e20, var16);
    }
}
