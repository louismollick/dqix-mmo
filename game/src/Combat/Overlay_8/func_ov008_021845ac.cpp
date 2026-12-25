#if defined(jpn)
#define R(j,u) (j)
#define data_ov008_0218b490 data_ov008_0218c0f1
#define data_ov014_021896d4 data_ov014_0218a4e4
#define data_ov014_0218981c data_ov014_0218a5fc
#define data_ov015_02193d20 data_ov015_02194850
#define data_ov015_02193fe0 data_ov015_02194b20
#define data_ov015_02194052 data_ov015_02194b92
#define data_ov015_02194078 data_ov015_02194bb8
#define data_ov015_0219415c data_ov015_02194c9c
#define data_ov015_02194160 data_ov015_02194ca0
#define data_ov015_02194167 data_ov015_02194ca7
#define func_ov008_0218aee4 func_ov008_0218bb50
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include <Memory/SafeAllocator.h>
#include <World/Object3D.h>
#include <Filesystem/BackgroundLoader.h>
#include "Graphics/BGLayer.h"
#include "Graphics/OBJSpriteSet.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_020ca458 func_020cbf24
#endif

struct Struct_01ff8b48_26 {
    unsigned short unknown_0_;
    unsigned char unknown_2_;
    unsigned char unknown_3_;
};

struct Struct_01ff8b48_13 {
    char unknown_0_[0x18];
};

struct Struct_ov003_021594c4 {
    char unknown_0_[0x20];
};

struct Struct_02081870_2 {
    char unknown_0_[0xbc];
};

struct Struct_ov006_02158478 {
    char unknown_0_[0xe0];
};

struct Struct_ov009_02186e00_2 {
    int unknown_0_[0x10];
};

struct Struct_ov008_021842a0_2 {
    SafeAllocator unknown_0_;
    SafeAllocator subBGAllocator_14_;
    SafeAllocator unknown_28_;
    SafeAllocator spriteAllocator_3c_;
    SafeAllocator subSpriteAllocator_50_;
    SafeAllocator unknown_64_;
    SafeAllocator workAllocator_78_;
    SafeAllocator accoladeTableAllocator_8c_;
    Struct_01ff8b48_13 unknown_a0_;
    char* unknown_b8_;
    char unknown_bc_[0x14];
    Struct_ov003_021594c4 unknown_d0_[3];
    Struct_02081870_2 unknown_130_;
    Struct_ov006_02158478 unknown_1ec_[6];
    void* unknown_72c_;
    void* unknown_730_;
    void* unknown_734_;
    void* unknown_738_;
    void* unknown_73c_;
    void* unknown_740_;
    unsigned char unknown_744_[8];
    unsigned char entryCount_74c_;
    Struct_ov009_02186e00_2 unknown_750_;
    Object3D obj3D_790_;
    char camera_83c_[0x2c8];
    void* pSelectionScript_b04_;
    void* pAccoladeDisplay_b08_;
    void* pDisplayEntry_b0c_;
    signed char state_b10_;
    unsigned char step_b11_;
    unsigned char loadStep_b12_;
    unsigned char unknown_b13_;
    short commentId_b14_;
    short commentFileId_b16_;
    int flags_b18_;
    int unknown_b1c_;
    int loadTaskId_b20_;
    int isSubScreenOnly_b24_;
    unsigned char listId_b28_;
    unsigned char firstVisibleIndex_b29_;
    unsigned char isHostDisconnectHandled_b2a_;
    int unknown_b2c_;
    const void* unknown_b30_;
    void* pRecordsSummary_b34_;
    void* unknown_b38_;
    void* pAccoladeNames_b3c_;
    Struct_01ff8b48_26 unknown_b40_[2];
};

struct MessageWindow_02021b84 {
    char unknown_0_[R(0x228, 0x2d8)];
    void* pSpriteSet_2d8_;
    void* pMetatiles_2dc_;
    void* pSpriteList_2e0_;
};

struct MessageWindow_02045cac;
struct BGLayer_0204b010;
struct BGLayer_02020cb8_3;
struct GlobalFlags_02038598_4;

extern "C" MessageWindow_02021b84* GetMessageWindow_020421a0();
extern "C" void ClearMessageGlyphs_02045cac(MessageWindow_02045cac* window);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void RequestBMDJEntryVisibilityRestore_02017d68(void* zone);
extern "C" void* func_020d6c00();
extern "C" void ClearGlobalFlags_020466f4(GlobalFlags_02038598_4* globalFlags, unsigned int mask);

extern "C" {
void DestroyAccoladeDisplay_ov023_021eb26c(void* display);
void CloseMessageWindow_02043124(MessageWindow_02021b84* window);
unsigned int GetMainBGAssignedVRAMSize();
void func_020ca458(int arg0, void* arg1, unsigned int arg2);
void ResetTextWindowManager_0205d048(Struct_02081870_2* windowManager);
void* GetZone3D_02012fe4();
}

// USA: DestroyBattleRecords_ov008_021845ac
extern "C" ARM void DestroyBattleRecords_ov008_021845ac(Struct_ov008_021842a0_2* battleRecords)
{
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    if (battleRecords->loadTaskId_b20_ >= 0)
    {
        backgroundLoader->RemoveTask(battleRecords->loadTaskId_b20_);
        battleRecords->loadTaskId_b20_ = -1;
    }
    if (battleRecords->unknown_730_ != NULL)
        ((OBJSpriteSet*)(battleRecords->unknown_730_))->Destroy();
    if (battleRecords->unknown_73c_ != NULL)
        ((OBJSpriteSet*)(battleRecords->unknown_73c_))->Destroy();
    if (battleRecords->pAccoladeDisplay_b08_ != NULL)
        DestroyAccoladeDisplay_ov023_021eb26c(battleRecords->pAccoladeDisplay_b08_);
    MessageWindow_02021b84* messageWindow = GetMessageWindow_020421a0();
    ClearMessageGlyphs_02045cac((MessageWindow_02045cac*)messageWindow);
    ResetMessageWindow_02043204((char*)messageWindow);
    CloseMessageWindow_02043124(messageWindow);
    messageWindow->pSpriteSet_2d8_ = NULL;
    messageWindow->pMetatiles_2dc_ = NULL;
    messageWindow->pSpriteList_2e0_ = NULL;
    Struct_ov003_021594c4* bgLayers[3] = {&battleRecords->unknown_d0_[0], &battleRecords->unknown_d0_[1], &battleRecords->unknown_d0_[2]};
    for (int i = 0; i < 3; i++)
    {
        Struct_ov003_021594c4* bgLayer = bgLayers[i];
        ((BGLayer*)((BGLayer_0204b010*)bgLayer))->PrepareIndexBuffer((void*)(0));
        ((BGLayer*)(bgLayer))->CleanIndexBufferCache((const void*)(0));
        ((BGLayer*)(bgLayer))->UploadIndexBuffer((const void*)(0));
        ((BGLayer*)((BGLayer_02020cb8_3*)bgLayer))->MaybeDestroy();
    }
    func_020ca458(0, (void*)0x06000000, GetMainBGAssignedVRAMSize());
    ResetTextWindowManager_0205d048(&battleRecords->unknown_130_);
    battleRecords->obj3D_790_.Destroy();
    battleRecords->unknown_b8_ = NULL;
    battleRecords->unknown_72c_ = NULL;
    SafeAllocator* allocators[8] = {&battleRecords->unknown_0_,      &battleRecords->subBGAllocator_14_, &battleRecords->unknown_28_,
                                    &battleRecords->spriteAllocator_3c_, &battleRecords->subSpriteAllocator_50_,       &battleRecords->unknown_64_,
                                    &battleRecords->workAllocator_78_,  &battleRecords->accoladeTableAllocator_8c_};
    for (int i = 0; i < 7; i++)
        allocators[i]->Destroy();
    if (battleRecords->unknown_b13_ == 0)
    {
        if (battleRecords->isSubScreenOnly_b24_ == 0)
        {
            RequestBMDJEntryVisibilityRestore_02017d68(GetZone3D_02012fe4());
        }
        ClearGlobalFlags_020466f4((GlobalFlags_02038598_4*)func_020d6c00(), 0xf);
    }
}
