#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#if defined(jpn)
#define REGION_VALUE(j,u) j
#define data_ov008_0218b400 data_ov008_0218c080
#define data_ov008_0218b328 data_ov008_0218bf60
#define data_ov008_0218b334 data_ov008_0218bf6c
#define data_ov008_0218b31c data_ov008_0218bf78
#define data_ov008_0218b48f data_ov008_0218c0f0
#define func_ov008_02188d74 func_ov008_02189a9c
#define func_ov008_0218712c func_ov008_02188008
#else
#define REGION_VALUE(j,u) u
#endif

#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "GameState/GameState.h"
#include "World/Object3D.h"
#include "Resource/GameResources.h"
#include "Filesystem/FileIO.h"
#include "Graphics/BGLayer.h"
#include "Graphics/OBJSpriteSet.h"
#include "Graphics/TextureArena.h"
#include "Resource/PAC.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif


extern "C" void* memset(void* arg0, int arg1, unsigned int arg2);
extern "C" int sprintf(char* arg0, const char* arg1, ...);
extern "C" void* __clear(void* arg0, int arg1);

extern const char gClearAccoladeScriptPath_ov008_0218b3e4[];
extern const char data_ov008_0218b400[];
extern const char gFallbackAccoladeScriptPath_ov008_0218b41d[];
extern const char gBattleRecordsStringPath_ov008_0218b43c[];
extern const char gBattleRecordsStringFileName_ov008_0218b455[];
extern const char gStringFormat_ov008_0218b3e0[];
extern const char gProfileTitlePathFormat_ov008_0218b465[];
extern const char gProfileTitleFileNameFormat_ov008_0218b47c[];
extern const char data_ov008_0218b48f[];
extern int gMusicManager_02109bf4;

struct Struct_ov008_0218b31c { int unknown_0_; int unknown_4_; int unknown_8_; };
extern const Struct_ov008_0218b31c data_ov008_0218b328;
extern const Struct_ov008_0218b31c data_ov008_0218b334;
extern const Struct_ov008_0218b31c data_ov008_0218b31c;

extern "C" int func_020d2ff0(const char* arg0);

struct Struct_ov008_02184a4c {
    void* unknown_0_;
    short unknown_4_;
    short unknown_6_;
};

struct Struct_ov008_02184a4c_2 {
    char unknown_0_[REGION_VALUE(0x27c, 0x2cc)];
    char textureArena_2cc_[0x87c - REGION_VALUE(0x27c, 0x2cc)];
};

struct Struct_ov008_02184a4c_3 {
    char unknown_0_[0x10];
    unsigned int unknown_10_0_ : 23;
    unsigned int clearAccoladeId_12_7_ : 9;
    char unknown_14_[0xc];
    unsigned int inline_ov008_02184a4c() { return clearAccoladeId_12_7_; }
};
struct Struct_ov008_02184a4c_4 {
    char unknown_0_[0x90];
    Struct_ov008_02184a4c_3 unknown_90_;
    Struct_ov008_02184a4c_3* inline_ov008_02184a4c_2() { return &unknown_90_; }
};

static inline char* inline_ov008_02184a4c_3(GameState* arg0) { return (char*)arg0 + REGION_VALUE(0x2c4, 0x104); }
static inline char* inline_ov008_02184a4c_4(char* arg0) { return arg0 + REGION_VALUE(0x7000, 0x7400); }
static inline Struct_ov008_02184a4c_4* inline_ov008_02184a4c_5(GameState* arg0) {
    return (Struct_ov008_02184a4c_4*)(inline_ov008_02184a4c_4(inline_ov008_02184a4c_3(arg0)) + 0x3c);
}

struct Struct_ov008_02184a4c_5 {
    char unknown_0_[0x68];
    short idCount_68_;
    short ids_6a_[1];
};

struct Struct_ov008_02184a4c_6 {
    unsigned int unknown_0_;
    const char* pText_4_;
    int unknown_8_;
};
struct Struct_ov008_02184a4c_7 {
    unsigned int id_0_0_ : 9;
    unsigned int unknown_1_1_ : 9;
    unsigned int unknown_2_2_ : 9;
    unsigned int unknown_3_3_ : 3;
    unsigned int unknown_3_6_ : 2;
    char* pText_4_;
    int unknown_8_;
    char name_c_[0x38];
    char textBuffer_44_[REGION_VALUE(0x118, 0x200)];

};

struct Struct_ov008_02184a4c_8 { char unknown_0_[0x28]; };

struct Struct_ov008_02184a4c_9 {
    char unknown_0_[0x3c];
    void* pSpriteList_3c_;
    struct Struct_ov008_02184a4c_8* unknown_40_;
    char unknown_44_[0x4c - 0x44];
    short unknown_4c_;
    char unknown_4e_[2];
    unsigned char isSubScreen_50_;
    void inline_ov008_02184a4c_6(struct Struct_ov008_02184a4c_8* arg0, int arg1) {
        unknown_40_ = arg0;
        unknown_4c_ = arg1;
    }
};

struct Struct_ov008_02184a4c_10 {
    char unknown_0_[0xc2];
    short palette_c2_;
};

struct Struct_01ff91ac_35 {
    char unknown_0_[0x49c];
    unsigned char unknown_49c_0_ : 1;
    unsigned char unknown_49c_1_ : 7;
};
struct Struct_ov008_02184a4c_11 {
    char unknown_0_[REGION_VALUE(0x144, 0x150)];
    Struct_01ff91ac_35* unknown_150_;
    int inline_ov008_02184a4c_7() { return unknown_150_->unknown_49c_0_; }
};

struct Struct_01ff91ac_36 {
    char unknown_0_[0x44];
    Struct_ov008_0218b31c unknown_44_;
    void inline_ov008_02184a4c_8(const Struct_ov008_0218b31c* arg0) { *(Vector3i*)&unknown_44_ = *(Vector3i const*)arg0; }
};

struct Struct_ov008_02184a4c_12 {
    SafeAllocator bgAllocator_0_;
#if defined(jpn)
    SafeAllocator unknown_14_;
#else
    char unknown1_14_[0x28 - 0x14];
#endif
    SafeAllocator stringAllocator_28_;
    SafeAllocator spriteAllocator_3c_;
    char unknown_50_[0x64 - 0x50];
    SafeAllocator modelAllocator_64_;
    SafeAllocator workAllocator_78_;
    char accoladeTableAllocator_8c_[0xa0 - 0x8c];
    char stringList_a0_[0xb8 - 0xa0];
    char* pTextBuffer_b8_;
    char accoladeTable_bc_[0xd0 - 0xbc];
    char bgLayer_d0_[0xec - 0xd0];
    unsigned char isSubScreen_ec_0_ : 4;
    unsigned char bgIndex_ec_4_ : 4;
    char unknown_ed_[0x130 - 0xed];
    char windowManager_130_[0x730 - 0x130];
    Struct_ov008_02184a4c_9* pSpriteSet_730_;
    Struct_ov008_02184a4c_8* pMetatiles_734_;
    void* pSpriteList_738_;
    char unknown_73c_[0x790 - 0x73c];
    Struct_01ff91ac_36 obj3D_790_;
    Struct_ov008_0218b31c modelRotation_7e0_;
    char unknown_7ec_[0x83c - 0x7ec];
    char camera_83c_[0xb04 - 0x83c];
    Struct_ov008_02184a4c_5* pSelectionScript_b04_;
    int unknown_b08_;
    Struct_ov008_02184a4c_7* pDisplayEntry_b0c_;
    unsigned char state_b10_;
    unsigned char step_b11_;
    char unknown_b12_[2];
    short commentId_b14_;
    short commentFileId_b16_;
    unsigned int flags_b18_;
    int unknown_b1c_;
    int loadTaskId_b20_;
    int isSubScreenOnly_b24_;

    Struct_01ff91ac_36* inline_ov008_02184a4c_9() { return &obj3D_790_; }
    Struct_ov008_02184a4c_8* inline_ov008_02184a4c_10() { return pMetatiles_734_; }
    Struct_ov008_02184a4c_9* inline_ov008_02184a4c_11() { return pSpriteSet_730_; }
    int inline_ov008_02184a4c_12(unsigned int arg0) volatile { return (flags_b18_ & arg0) != 0; }
};

extern "C" void* func_0202ae18(void);
extern "C" char* func_0205ec34(void);
extern "C" int func_0206dfb0(char* arg0, char* arg1, int arg2);
extern "C" int GetBattleRecords_020ac4c0(void* records);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);
struct StringList_020727d8;
extern "C" void ResetStringList_020727d8(StringList_020727d8*);
extern "C" void LoadStringByIdFromFile_020727f8(void* stringList, const char* path, int stringId, void* destination, unsigned char skippedStringCount);
extern "C" void ResetSelectionScript_0209fe9c(char*);
struct SelectionScript_0209fee4;
extern "C" void LoadSelectionScript_0209fee4(SelectionScript_0209fee4*, SafeAllocator*, int, int);
struct SelectionScript_0209ff64;
extern "C" void QueueSelectionScriptEntry_0209ff64(SelectionScript_0209ff64*, int);
struct SelectionScript_0209ff6c;
extern "C" void UpdateSelectionScript_0209ff6c(SelectionScript_0209ff6c*);
extern "C" int func_ov008_02185964(void* arg0);
struct BGLayer_02020cb8_5;
struct BGLayer_0204b12c;
struct BGLayer_0204af38;
struct Struct_0201099c_3;
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;
struct BGLayer_0204b8d0;
struct BGLayer_02020cb8_2;
extern "C" int LoadBattleRecordsSubScreenBG_ov008_02188a54(Struct_ov008_02184a4c_12* battleRecords, int isClearRecords);
struct Sprite_02043368_2;
struct SpriteAnimationList_02043368;
extern "C" int func_ov008_02188d74(Struct_ov008_02184a4c_12* arg0);
struct TextureVRAMArea_0203d028;
struct ObjectArchiveLoadInfo;
struct Vector3i;
extern "C" void InitFollowCamera_020a2010(void* storage);
struct Camera_0202e5c0;
extern "C" void SetCameraEye_0202e5c0(Camera_0202e5c0*, int, int, int);
extern "C" void SetCameraTarget_0202e5c8(unsigned char*, int, int, int);
extern "C" void DisableCameraFollow_020a27a0(void* camera);
extern "C" void SetCamera_020100c4(GameState*, int);
struct Struct_020a13c4;
extern "C" void ClearAccoladeTable_020a13c4(Struct_020a13c4*);
extern "C" void LoadAccoladeTable_020a13e4(void* table, void* allocator, int idFilter, unsigned short idFilterCount, unsigned char categoryMask);
extern "C" int AwardAccolades_ov023_021ed724(void* table, short* accoladeIds, int idCount);
struct AccoladeTable_020a15bc;
extern "C" Struct_ov008_02184a4c_6* FindAccolade_020a15bc(AccoladeTable_020a15bc*, int);
extern "C" int GetStoryProgress_0201081c(char*);
extern "C" int CompareStrings_020d3018(const char* left, const char* right);
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
extern "C" void func_ov008_0218712c(Struct_ov008_02184a4c_12* arg0, int arg1);
struct Struct_ov008_02184a4c_13;
extern "C" void func_ov008_02187664(Struct_ov008_02184a4c_13*, int);
extern "C" void func_ov008_02187a70(Struct_ov008_02184a4c_12* arg0, int arg1);
extern "C" void OpenListCompletionWindows_ov008_02187f6c(Struct_ov008_02184a4c_12* battleRecords, int clearRecords);
struct TextWindowManager_0205d81c;
extern "C" Struct_ov008_02184a4c_10* FindTextWindow_0205d81c(TextWindowManager_0205d81c*, int);
extern "C" char* GetMessageWindow_020421a0(void);
extern "C" void InitMessageGlyphs_020432c4(char* window);
struct Struct_0209c3b4_2;
extern "C" void PlayMusic_0209c3b4(Struct_0209c3b4_2*, int);
extern "C" void func_ov008_02186964(Struct_ov008_02184a4c_12* arg0);

struct Struct_ov008_02184a4c_14 {
    int unknown_0_;
    const void* pFileData_4_;
    int fileSize_8_;
    SafeAllocator* pAllocator_c_;
    int isCopiedToAllocator_10_;
    int unknown_14_;
    int unknown_18_;
    int packageID_1c_;
};

#if defined(jpn)
extern const char gBattleRecordsStringPath_ov008_jpn_0218c0bc[];
extern const char gProfileTitlePathFormat_ov008_jpn_0218c0d5[];
#endif

// USA: OpenBattleRecords_ov008_02184a4c
extern "C" ARM void OpenBattleRecords_ov008_02184a4c(Struct_ov008_02184a4c_12* battleRecords) {
#if defined(jpn)
    Struct_ov008_02184a4c_2* gameResources;
    GameState* gameState = GameState::GetInstance();
    gameResources = (Struct_ov008_02184a4c_2*)GetGameResources();
#else
    GameState* gameState = GameState::GetInstance();
    Struct_ov008_02184a4c_2* gameResources = (Struct_ov008_02184a4c_2*)GetGameResources();
#endif
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    void* wireless = func_0202ae18();

    unsigned char step = battleRecords->step_b11_;
    if (step == 0) {
        battleRecords->flags_b18_ |= 0x200000;
        char* flagManager = func_0205ec34();
        int isCommenterAway = func_0206dfb0(flagManager, flagManager + 0x8c, 0x113b);
        if (isCommenterAway != 0) {
            battleRecords->flags_b18_ |= 0x80;
            battleRecords->flags_b18_ &= ~1;
        }
        Struct_ov008_02184a4c_4 records;
        GetBattleRecords_020ac4c0(&records);
        Struct_ov008_02184a4c_3* clearRecords = records.inline_ov008_02184a4c_2();
        unsigned int clearTitle = clearRecords->inline_ov008_02184a4c();
        if (clearTitle == 0) {
            if (func_0206dfb0(flagManager, flagManager + 0x8c, 0x796) != 0) {
                if (IsNotLocalWirelessGuest_0202c508(wireless) != 0) {
                    battleRecords->flags_b18_ |= 2;
                }
            }
        } else if (clearTitle != 0) {
            battleRecords->flags_b18_ |= 4;
        }
        if (!battleRecords->inline_ov008_02184a4c_12(1)) {
            if (isCommenterAway == 0) {
                battleRecords->flags_b18_ |= 0x20000;
            }
            battleRecords->step_b11_ = 2;
            if (battleRecords->isSubScreenOnly_b24_ == 1) {
                battleRecords->step_b11_ = 3;
            }
        } else {
            if (battleRecords->inline_ov008_02184a4c_12(2)) {
                battleRecords->loadTaskId_b20_ = backgroundLoader->QueueLoadFile(gClearAccoladeScriptPath_ov008_0218b3e4, NULL);
            } else {
                char filename[0x80];
                __clear(filename, 0x80);
                Struct_ov008_02184a4c stringList;
                ResetStringList_020727d8((StringList_020727d8*)&stringList);
                LoadStringByIdFromFile_020727f8(&stringList, data_ov008_0218b400, 1000, filename, REGION_VALUE(1, 2));
                battleRecords->loadTaskId_b20_ = backgroundLoader->QueueLoadFile(filename, NULL);
                battleRecords->flags_b18_ |= 0x400;
            }
            battleRecords->step_b11_++;
        }
    } else if (step == 1) {
        if (backgroundLoader->GetTaskStatus(battleRecords->loadTaskId_b20_) != 0) {
            void* scriptData;
            unsigned int scriptSize;
            backgroundLoader->GetLoadedFileByID(battleRecords->loadTaskId_b20_, &scriptData, &scriptSize);
            battleRecords->workAllocator_78_.Reset();
            battleRecords->pSelectionScript_b04_ = (Struct_ov008_02184a4c_5*)battleRecords->workAllocator_78_.Allocate(0xd0);
            ResetSelectionScript_0209fe9c((char*)battleRecords->pSelectionScript_b04_);
            LoadSelectionScript_0209fee4((SelectionScript_0209fee4*)battleRecords->pSelectionScript_b04_, &battleRecords->workAllocator_78_, (int)scriptData, scriptSize);
            QueueSelectionScriptEntry_0209ff64((SelectionScript_0209ff64*)battleRecords->pSelectionScript_b04_, 100);
            do {
                UpdateSelectionScript_0209ff6c((SelectionScript_0209ff6c*)battleRecords->pSelectionScript_b04_);
            } while (func_ov008_02185964(battleRecords->pSelectionScript_b04_) == 0);
            backgroundLoader->RemoveTask(battleRecords->loadTaskId_b20_);
            battleRecords->loadTaskId_b20_ = -1;
            battleRecords->step_b11_++;
        }
    } else if (step == 2) {
        if (battleRecords->inline_ov008_02184a4c_12(0x400)) {
            if (battleRecords->pSelectionScript_b04_->idCount_68_ > 0) {
                battleRecords->commentId_b14_ = battleRecords->pSelectionScript_b04_->ids_6a_[0];
                battleRecords->commentFileId_b16_ = 1000;
                battleRecords->workAllocator_78_.Reset();
                battleRecords->pSelectionScript_b04_ = NULL;
                battleRecords->flags_b18_ &= ~1;
                battleRecords->flags_b18_ &= ~0x400;
            } else {
                battleRecords->workAllocator_78_.Reset();
                battleRecords->pSelectionScript_b04_ = NULL;
                battleRecords->flags_b18_ &= ~0x400;
                battleRecords->loadTaskId_b20_ = backgroundLoader->QueueLoadFile(gFallbackAccoladeScriptPath_ov008_0218b41d, NULL);
                battleRecords->step_b11_ = 1;
                return;
            }
        }
        FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
        ClearLoadedFontSets_02094b40(fontLoader);
        RequestFontLoad_02094b34(fontLoader, 0x6b, 0x1fc, 0, 0);
        battleRecords->step_b11_++;
    } else if (step == 3) {
        if (UpdateFontLoad_02094b4c(GetFontLoader_02094a00()) != 0) {
#if defined(jpn)
            battleRecords->unknown_14_.Reset();
            void* var15 = battleRecords->unknown_14_.Allocate(0x2000);
            unsigned int var16;
            LoadFileIntoMemory(gBattleRecordsStringPath_ov008_jpn_0218c0bc, var15, &var16);
            battleRecords->stringAllocator_28_.Reset();
            ((StringList*)(battleRecords->stringList_a0_))->LoadFromMemory((SafeAllocator*)(&battleRecords->stringAllocator_28_), (const void*)(var15), var16);
            battleRecords->unknown_14_.Reset();
#else
            BackgroundLoader::AddLockGlobal();
            BackgroundLoader::FreeAllocationsGlobal();
            unsigned int stringDataLength;
            void* stringData = ExtractFileFromGP2((const char*)(gBattleRecordsStringPath_ov008_0218b43c), (const char*)(gBattleRecordsStringFileName_ov008_0218b455), (unsigned int*)(&stringDataLength));
            battleRecords->stringAllocator_28_.Reset();
            ((StringList*)(battleRecords->stringList_a0_))->LoadFromMemory((SafeAllocator*)(&battleRecords->stringAllocator_28_), (const void*)(stringData), stringDataLength);
            BackgroundLoader::RemoveLockGlobal();
#endif
            if (battleRecords->isSubScreenOnly_b24_ != 0) {
                battleRecords->step_b11_ = 5;
            } else {
                ((BGLayer*)((unsigned char*)battleRecords->bgLayer_d0_))->ConfigureTextMode(0);
                battleRecords->isSubScreen_ec_0_ = 0;
                battleRecords->bgIndex_ec_4_ = 1;
                ((BGLayer*)(battleRecords->bgLayer_d0_))->SetPriority(3);
                ((BGLayer*)((BGLayer_02020cb8_5*)battleRecords->bgLayer_d0_))->SetOffset(0, 0);
                ((BGLayer*)((BGLayer_0204b12c*)battleRecords->bgLayer_d0_))->AllocateIndexBuffer((SafeAllocator*)(&battleRecords->bgAllocator_0_));
                ((BGLayer*)((BGLayer_0204af38*)battleRecords->bgLayer_d0_))->AllocateSprites(1, (SafeAllocator*)(&battleRecords->bgAllocator_0_));
                battleRecords->loadTaskId_b20_ = backgroundLoader->QueueLoadFile(((StringList*)((Struct_0201099c_3*)battleRecords->stringList_a0_))->GetString(0), NULL);
                battleRecords->step_b11_++;
            }
        }
    } else if (step == 4) {
        if (backgroundLoader->GetTaskStatus(battleRecords->loadTaskId_b20_) != 0) {
            void* bgFileName;
            void* bgPacData;
            unsigned int bgPacSize;
            int bgFileSize;
            backgroundLoader->GetLoadedFileByID(battleRecords->loadTaskId_b20_, &bgPacData, &bgPacSize);
            int bgFileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)bgPacData));
            for (int i = 0; i < bgFileCount; i++) {
                void* bgFileData = GetFileInPACByIndex((void*)((PacEntry_02020aec*)bgPacData), i, (const char**)(&bgFileName), (unsigned int*)(&bgFileSize));
                if (bgFileData != NULL) {
                    ((BGLayer*)battleRecords->bgLayer_d0_)->ProcessGraphicsFile((const void*)bgFileData, (SafeAllocator*)(&battleRecords->bgAllocator_0_), bgFileSize);
                }
            }
            backgroundLoader->RemoveTask(battleRecords->loadTaskId_b20_);
            battleRecords->loadTaskId_b20_ = -1;
            ((BGLayer*)((BGLayer_0204b8d0*)battleRecords->bgLayer_d0_))->BlitSpriteByIndex(0, 0, 0, 0, 0, 0x20, 0x18, 0xffff);
            ((BGLayer*)((BGLayer_02020cb8_2*)battleRecords->bgLayer_d0_))->CleanCacheAndUploadIndexBuffer((const void*)(NULL));
            battleRecords->step_b11_++;
        }
    } else if (step == 5) {
        if (LoadBattleRecordsSubScreenBG_ov008_02188a54(battleRecords, 0) != 0) {
            if (battleRecords->isSubScreenOnly_b24_ == 0) {
                ((OBJSpriteSet*)((char*)battleRecords->pSpriteSet_730_))->Reset();
                battleRecords->pSpriteSet_730_->isSubScreen_50_ = 0;
                Struct_ov008_02184a4c_8* metatiles = battleRecords->inline_ov008_02184a4c_10();
                battleRecords->inline_ov008_02184a4c_11()->inline_ov008_02184a4c_6(metatiles, 0x12);
                battleRecords->pSpriteSet_730_->pSpriteList_3c_ = battleRecords->pSpriteList_738_;
                for (int i = 0; i < 0x12; i++) {
                    ((OBJSpriteSet::Metatile*)((Sprite_02043368_2*)&battleRecords->pMetatiles_734_[i]))->Reset();
                }
                ((OBJSpriteSet::List*)((SpriteAnimationList_02043368*)battleRecords->pSpriteList_738_))->Reset();
#if defined(jpn)
                battleRecords->loadTaskId_b20_ = backgroundLoader->QueueLoadFile(((StringList*)((Struct_0201099c_3*)battleRecords->stringList_a0_))->GetString(3), NULL);
#else
                const char* innerFile = ((StringList*)((Struct_0201099c_3*)battleRecords->stringList_a0_))->GetString(6);
                battleRecords->loadTaskId_b20_ = backgroundLoader->QueueLoadFileInGP2(((StringList*)((Struct_0201099c_3*)battleRecords->stringList_a0_))->GetString(5), innerFile, NULL);
#endif
                battleRecords->step_b11_++;
            } else {
                battleRecords->step_b11_ = 0xff;
            }
        }
    } else if (step == 6) {
        if (backgroundLoader->GetTaskStatus(battleRecords->loadTaskId_b20_) != 0) {
            void* spriteFileName;
            void* spritePacData;
            unsigned int spritePacSize;
            int spriteFileSize;
            backgroundLoader->GetLoadedFileByID(battleRecords->loadTaskId_b20_, &spritePacData, &spritePacSize);
            int spriteFileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)spritePacData));
            battleRecords->spriteAllocator_3c_.Reset();
            for (int i = 0; i < spriteFileCount; i++) {
                void* spriteFileData = GetFileInPACByIndex((void*)((PacEntry_02020aec*)spritePacData), i, (const char**)(&spriteFileName), (unsigned int*)(&spriteFileSize));
                if (spriteFileData != NULL) {
                    ((OBJSpriteSet*)(battleRecords->pSpriteSet_730_))->LoadFromNitroFile((void*)(spriteFileData), spriteFileSize, (SafeAllocator*)(&battleRecords->spriteAllocator_3c_));
                }
            }
            battleRecords->flags_b18_ |= 0x80000;
            backgroundLoader->RemoveTask(battleRecords->loadTaskId_b20_);
            battleRecords->loadTaskId_b20_ = -1;
            battleRecords->step_b11_++;
        }
    } else if (step == 7) {
        if (func_ov008_02188d74(battleRecords) != 0) {
            if (battleRecords->inline_ov008_02184a4c_12(0x80)) {
                battleRecords->step_b11_ = 9;
            } else {
                battleRecords->step_b11_++;
            }
        }
    } else if (step == 8) {
        char* textureArena = gameResources->textureArena_2cc_;
        ((TextureArena*)((TextureVRAMArea_0203d028*)(textureArena + 0x230)))->Reset();
        ((TextureArena*)(textureArena + 0x230))->Restore();
        BackgroundLoader::AddLockGlobal();
        unsigned int modelFileLength = 0;
        if (LoadFileIntoMemory(((StringList*)((Struct_0201099c_3*)battleRecords->stringList_a0_))->GetString(10), g_fileScratchSpace, &modelFileLength) != 0) {
            Struct_ov008_02184a4c_14 loadInfo;
            loadInfo.unknown_0_ = 0;
            loadInfo.unknown_14_ = 0;
            loadInfo.unknown_18_ = 0;
            loadInfo.packageID_1c_ = 0;
            loadInfo.pAllocator_c_ = &battleRecords->modelAllocator_64_;
            loadInfo.pFileData_4_ = g_fileScratchSpace;
            loadInfo.fileSize_8_ = modelFileLength;
            loadInfo.isCopiedToAllocator_10_ = 1;
            ((Object3D*)&battleRecords->obj3D_790_)->LoadFromCCHROrCMOTArchive((ObjectArchiveLoadInfo*)&loadInfo, (int (*)(BCFG::AnimationRecord*))NULL);
            Struct_ov008_0218b31c scale = data_ov008_0218b328;
            ((Object3D*)&battleRecords->obj3D_790_)->SetScale((Vector3i const*)&scale);
            Struct_ov008_0218b31c position = data_ov008_0218b334;
            battleRecords->inline_ov008_02184a4c_9()->inline_ov008_02184a4c_8(&position);
            Struct_ov008_0218b31c rotation = data_ov008_0218b31c;
            *(Vector3i*)&battleRecords->modelRotation_7e0_ = *(Vector3i const*)&rotation;
            ((Object3D*)&battleRecords->obj3D_790_)->MaybeSetBCFGAnimation(0, 0);
        }
        BackgroundLoader::RemoveLockGlobal();
        ((TextureArena*)(textureArena + 0x230))->Save();
        InitFollowCamera_020a2010(battleRecords->camera_83c_);
        SetCameraEye_0202e5c0((Camera_0202e5c0*)battleRecords->camera_83c_, 0, 0x8000, 0x40000);
        SetCameraTarget_0202e5c8((unsigned char*)battleRecords->camera_83c_, 0, 0, 0);
        DisableCameraFollow_020a27a0(battleRecords->camera_83c_);
        SetCamera_020100c4(gameState, (int)battleRecords->camera_83c_);
        battleRecords->step_b11_++;
    } else if (step == 9) {
        if (!battleRecords->inline_ov008_02184a4c_12(1)) {
            battleRecords->step_b11_ = 0xff;
        } else if (func_ov008_02185964(battleRecords->pSelectionScript_b04_) != 0) {
            if (battleRecords->pSelectionScript_b04_->idCount_68_ > 0) {
                ClearAccoladeTable_020a13c4((Struct_020a13c4*)battleRecords->accoladeTable_bc_);
                LoadAccoladeTable_020a13e4(battleRecords->accoladeTable_bc_, battleRecords->accoladeTableAllocator_8c_, 0, 0, 1);
                short accoladeIds[50];
                int idCount = battleRecords->pSelectionScript_b04_->idCount_68_;
                for (int i = 0; i < idCount; i++) {
                    accoladeIds[i] = battleRecords->pSelectionScript_b04_->ids_6a_[i];
                }
                if (AwardAccolades_ov023_021ed724(battleRecords->accoladeTable_bc_, accoladeIds, idCount) & 1) {
                    battleRecords->flags_b18_ |= 0x8000;
                }
                if (battleRecords->inline_ov008_02184a4c_12(2)) {
                    inline_ov008_02184a4c_5(gameState)->inline_ov008_02184a4c_2()->clearAccoladeId_12_7_ = accoladeIds[0];
                    battleRecords->flags_b18_ |= 4;
                    battleRecords->commentFileId_b16_ = 0x3e9;
                } else {
                    battleRecords->commentFileId_b16_ = 1000;
                }
                battleRecords->commentId_b14_ = accoladeIds[0];
                battleRecords->workAllocator_78_.Reset();
                battleRecords->pSelectionScript_b04_ = NULL;
                battleRecords->pDisplayEntry_b0c_ = (Struct_ov008_02184a4c_7*)battleRecords->workAllocator_78_.Allocate(REGION_VALUE(0x15c, 0x244));
                Struct_ov008_02184a4c_7* displayEntry = battleRecords->pDisplayEntry_b0c_;
                displayEntry->id_0_0_ = 0;
                displayEntry->unknown_1_1_ = 0;
                displayEntry->unknown_2_2_ = 0;
                displayEntry->unknown_3_3_ = 0;
                displayEntry->unknown_3_6_ = 0;
                displayEntry->pText_4_ = NULL;
                displayEntry->unknown_8_ = 0;
                memset(displayEntry->name_c_, 0, 0x38);
                memset(displayEntry->textBuffer_44_, 0, REGION_VALUE(0x118, 0x200));
                displayEntry->pText_4_ = displayEntry->textBuffer_44_;
                Struct_ov008_02184a4c_6* accolade = FindAccolade_020a15bc((AccoladeTable_020a15bc*)battleRecords->accoladeTable_bc_, accoladeIds[0]);
                displayEntry = battleRecords->pDisplayEntry_b0c_;
                if (accolade != NULL) {
                    *(unsigned int*)displayEntry = accolade->unknown_0_;
                    displayEntry->pText_4_ = (char*)accolade->pText_4_;
                    displayEntry->unknown_8_ = accolade->unknown_8_;
                    displayEntry->pText_4_ = displayEntry->textBuffer_44_;
                    const char* description = accolade->pText_4_;
                    if (description != NULL) {
                        memset(displayEntry->textBuffer_44_, 0, REGION_VALUE(0x118, 0x200));
                        sprintf(displayEntry->textBuffer_44_ + func_020d2ff0(displayEntry->textBuffer_44_), gStringFormat_ov008_0218b3e0, description);
                    }
                }
                Struct_ov008_02184a4c_11* protagonist = (Struct_ov008_02184a4c_11*)GameState::GetInstance()->GetProtagonist();
#if defined(jpn)
                int var49 = protagonist->inline_ov008_02184a4c_7();
                GetStringFromNAT(battleRecords->pDisplayEntry_b0c_->name_c_, gProfileTitlePathFormat_ov008_jpn_0218c0d5, accoladeIds[0], var49, 1);
#else
                BackgroundLoader::AddLockGlobal();
                unsigned int natLength = 0;
                char gp2Path[0x40];
                __clear(gp2Path, 0x40);
                char innerFilePath[0x20];
                __clear(innerFilePath, 0x20);
                int gender = protagonist->inline_ov008_02184a4c_7();
                sprintf(gp2Path, gProfileTitlePathFormat_ov008_0218b465, gender);
                sprintf(innerFilePath, gProfileTitleFileNameFormat_ov008_0218b47c, protagonist->inline_ov008_02184a4c_7());
                void* nat = ExtractFileFromGP2((const char*)(gp2Path), (const char*)(innerFilePath), (unsigned int*)(&natLength));
                if (nat != NULL) {
                    GetStringFromNAT((char*)(battleRecords->pDisplayEntry_b0c_->name_c_), (void*)(nat), natLength, accoladeIds[0]);
                }
                BackgroundLoader::RemoveLockGlobal();
#endif
            } else {
                battleRecords->workAllocator_78_.Reset();
                battleRecords->pSelectionScript_b04_ = NULL;
            }
            if (battleRecords->commentId_b14_ <= 0) {
                int commentFileId = GetStoryProgress_0201081c((char*)gameState);
                if (IsLocalWirelessGuest_0202c540(wireless) != 0) {
                    battleRecords->flags_b18_ |= 0x100;
                    commentFileId = 0x3eb;
                }
                memset(battleRecords->pTextBuffer_b8_, 0, REGION_VALUE(0x800, 0x960));
                Struct_ov008_02184a4c stringList;
                ResetStringList_020727d8((StringList_020727d8*)&stringList);
                LoadStringByIdFromFile_020727f8(&stringList, data_ov008_0218b400, (short)commentFileId, battleRecords->pTextBuffer_b8_, REGION_VALUE(1, 2));
                if (CompareStrings_020d3018(battleRecords->pTextBuffer_b8_, data_ov008_0218b48f) == 0) {
                    battleRecords->step_b11_ = 0xff;
                } else {
                    battleRecords->loadTaskId_b20_ = backgroundLoader->QueueLoadFile(battleRecords->pTextBuffer_b8_, NULL);
                    battleRecords->step_b11_++;
                }
            } else {
                battleRecords->step_b11_ = 0xff;
            }
        }
    } else if (step == 10) {
        if (backgroundLoader->GetTaskStatus(battleRecords->loadTaskId_b20_) != 0) {
            void* commentScriptData;
            unsigned int commentScriptSize;
            backgroundLoader->GetLoadedFileByID(battleRecords->loadTaskId_b20_, &commentScriptData, &commentScriptSize);
            battleRecords->workAllocator_78_.Reset();
            battleRecords->pSelectionScript_b04_ = (Struct_ov008_02184a4c_5*)battleRecords->workAllocator_78_.Allocate(0xd0);
            ResetSelectionScript_0209fe9c((char*)battleRecords->pSelectionScript_b04_);
            LoadSelectionScript_0209fee4((SelectionScript_0209fee4*)battleRecords->pSelectionScript_b04_, &battleRecords->workAllocator_78_, (int)commentScriptData, commentScriptSize);
            QueueSelectionScriptEntry_0209ff64((SelectionScript_0209ff64*)battleRecords->pSelectionScript_b04_, 100);
            do {
                UpdateSelectionScript_0209ff6c((SelectionScript_0209ff6c*)battleRecords->pSelectionScript_b04_);
            } while (func_ov008_02185964(battleRecords->pSelectionScript_b04_) == 0);
            backgroundLoader->RemoveTask(battleRecords->loadTaskId_b20_);
            battleRecords->loadTaskId_b20_ = -1;
            battleRecords->step_b11_++;
        }
    } else if (step == 11) {
        if (battleRecords->pSelectionScript_b04_->idCount_68_ > 0) {
            battleRecords->commentId_b14_ = battleRecords->pSelectionScript_b04_->ids_6a_[0];
            battleRecords->commentFileId_b16_ = GetStoryProgress_0201081c((char*)gameState);
            if (battleRecords->inline_ov008_02184a4c_12(0x100)) {
                battleRecords->flags_b18_ &= ~0x100;
                battleRecords->commentFileId_b16_ = 0x3ea;
                if (IsLocalWirelessGuest_0202c540(wireless) != 0) {
                    battleRecords->commentFileId_b16_ = 0x3eb;
                }
            }
            battleRecords->workAllocator_78_.Reset();
            battleRecords->pSelectionScript_b04_ = NULL;
            battleRecords->step_b11_ = 0xff;
        } else if (battleRecords->inline_ov008_02184a4c_12(0x100)) {
            battleRecords->flags_b18_ &= ~0x100;
            battleRecords->step_b11_ = 0xff;
        } else {
            void* wireless = func_0202ae18();
            int fallbackCommentFileId = 0x3ea;
            if (IsLocalWirelessOn_0202b7d8((int*)wireless) != 0) {
                if (IsLocalWirelessGuest_0202c540(wireless) != 0) {
                    fallbackCommentFileId++;
                }
            }
            memset(battleRecords->pTextBuffer_b8_, 0, REGION_VALUE(0x800, 0x960));
            Struct_ov008_02184a4c stringList;
            ResetStringList_020727d8((StringList_020727d8*)&stringList);
            LoadStringByIdFromFile_020727f8(&stringList, data_ov008_0218b400, fallbackCommentFileId, battleRecords->pTextBuffer_b8_, REGION_VALUE(1, 2));
            battleRecords->loadTaskId_b20_ = backgroundLoader->QueueLoadFile(battleRecords->pTextBuffer_b8_, NULL);
            battleRecords->step_b11_ = 10;
            battleRecords->flags_b18_ |= 0x100;
        }
    } else if (step == 0xff) {
        func_ov008_0218712c(battleRecords, 0);
        func_ov008_02187664((Struct_ov008_02184a4c_13*)battleRecords, 0);
        func_ov008_02187a70(battleRecords, 0);
        OpenListCompletionWindows_ov008_02187f6c(battleRecords, 0);
        for (int i = 0; i < 6; i++) {
            Struct_ov008_02184a4c_10* window = FindTextWindow_0205d81c((TextWindowManager_0205d81c*)battleRecords->windowManager_130_, (unsigned char)i);
            if (window != NULL) {
                if (!(i != 4 && i != 5)) {
                    window->palette_c2_ = 1;
                } else {
                    window->palette_c2_ = 0;
                }
            }
        }
        if (battleRecords->isSubScreenOnly_b24_ == 0) {
            char* textureArena = gameResources->textureArena_2cc_;
            char* messageWindow = GetMessageWindow_020421a0();
            ((TextureArena*)((TextureVRAMArea_0203d028*)(textureArena + 0x5b0)))->Reset();
            ((TextureArena*)(textureArena + 0x5b0))->Restore();
            InitMessageGlyphs_020432c4(messageWindow);
            ((TextureArena*)(textureArena + 0x5b0))->Save();
            PlayMusic_0209c3b4((Struct_0209c3b4_2*)&gMusicManager_02109bf4, 0x29);
            battleRecords->state_b10_ = 3;
            battleRecords->step_b11_ = 0;
            if (battleRecords->pDisplayEntry_b0c_ == NULL) {
                battleRecords->flags_b18_ &= ~0x200000;
                func_ov008_02186964(battleRecords);
            }
        } else {
            battleRecords->flags_b18_ &= ~0x200000;
            battleRecords->state_b10_ = 4;
            battleRecords->step_b11_ = 0;
        }
    }
}
