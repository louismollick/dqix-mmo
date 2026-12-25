#include <globaldefs.h>
#include <std_library_functions.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "NitroSDK/ColorEffects.h"
#include "NitroSDK/Graphics.h"
#include "Graphics/BGLayer.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/PAC.h"
#include "Resource/StringList.h"

#if defined(jpn)
enum { Enum_ov003_021594c4_2152 = 0x868 };
enum { Enum_ov003_021594c4_2160 = 0x870 };
#else
enum { Enum_ov003_021594c4_2456 = 0x998 };
enum { Enum_ov003_021594c4_2464 = 0x9a0 };
#endif

struct Struct_ov003_021594c4 {
    char unknown_0_[0x1c];
    unsigned char isSubScreen_1c_0_ : 4;
    unsigned char bgIndex_1c_4_ : 4;
    unsigned char screenBlockCount_1d_;
    char unknown_1e_[2];
};

struct Struct_ov003_021594c4_3 {
    char unknown_0_[4];
    Struct_ov003_021594c4* pBGLayer_4_;
    char unknown_8_[0xe0 - 8];
};

struct Struct_ov003_021594c4_4 {
    unsigned char unknown_0_[2];
};

struct Struct_ov003_0217f380 {
    Struct_ov003_021594c4_4 priorities_0_;
    Struct_ov003_021594c4_4 bgIndices_2_;
};

struct Struct_0201099c_3;
struct BGLayer_02020cb8_5;
struct BGLayer_0204b12c;
struct PacEntry_02020aec;
struct PacEntry_02020cb8_4;
struct BGLayer_02020cb8_2;
struct TextWindow_0204c7a8;
struct TextWindowManager_0205cf78;
struct TextWindow_0205cf78_2;
struct Struct_ov003_0215917c;

extern "C" int GetMessageWindow_020421a0();
extern "C" void func_ov017_021d243c(int arg0);
extern "C" int ParseDecimal_02005a94(const char* string);
extern "C" void StartChurchMessage_ov003_02159250(void* church, void* text);
extern "C" void UpdateChurchFontLoad_ov003_02159464(void* church);
extern "C" void SetTextWindowBuffers_0204c7a8(TextWindow_0204c7a8* window, SafeAllocator* allocator, int characterData, unsigned int screenDataSize);
extern "C" void SetTextWindowArray_0205cf78(TextWindowManager_0205cf78* windowManager, TextWindow_0205cf78_2* textWindows, unsigned char textWindowCapacity);
extern "C" int CompareStrings_020d3018(const char* left, const char* right);
extern "C" void SetChurchServiceMenuOptions_ov003_0215917c(Struct_ov003_0215917c* church, int optionMask);
extern "C" unsigned char GetOwnPartyOrder_02011494(char* gameState, void* outOwnPartyOrder);

#if defined(jpn)
#include "Filesystem/FileIO.h"
extern char gChurchStringPathFormat_ov003_jpn_0217e649[];
#else
extern char gChurchStringPathFormat_ov003_0217fe2d[];
extern char gChurchStringFileNameFormat_ov003_0217fe48[];
#endif
extern char gPenSpritePath_ov003_0217fe5a[];
extern const Struct_ov003_0217f380 data_ov003_0217f380;
extern char gTopMenuBGPath_ov003_0217fe6b[];
extern char data_ov003_0217fe7e[];

struct Struct_ov003_021594c4_2 {
    SafeAllocator unknown_0_[4];
    char unknown_50_[0x64 - 0x50];
    char stringList_64_[0x7c - 0x64];
    void* pTextBuffer_7c_;
    char unknown_80_[0x98 - 0x80];
    char spriteSet_98_[0xd4 - 0x98];
    int pSpriteList_d4_;
    int pMetatiles_d8_;
    char unknown_dc_[0xe4 - 0xdc];
    short metatileCount_e4_;
    char unknown_e6_[2];
    unsigned char isSubScreen_e8_;
    char unknown_e9_[3];
    int pMetatiles_ec_;
    int pSpriteList_f0_;
    char windowManager_f4_[0x18c - 0xf4];
    Struct_ov003_021594c4* pBGLayers_18c_;
    char unknown_190_[0x1a6 - 0x190];
    unsigned char bgLayerCount_1a6_;
    char unknown_1a7_[0x1b0 - 0x1a7];
    Struct_ov003_021594c4 bgLayers_1b0_[2];
    Struct_ov003_021594c4_3 textWindows_1f0_[4];
    char unknown_570_[0x578 - 0x570];
    int loadTaskId_578_;
    void* pCharacterData_57c_;
    unsigned char step_580_;
    char unknown_581_[0x587 - 0x581];
    unsigned char visitType_587_;
    unsigned char state_588_;
    char unknown_589_[0x590 - 0x589];
    unsigned char memberCount_590_;
    char partyOrder_591_[0x59d - 0x591];
    unsigned char isFontLoading_59d_;
    unsigned char fontLoadStep_59e_;
    char unknown_59f_;
    unsigned char stringFileIndex_5a0_;
    char unknown_5a1_[0x5b1 - 0x5a1];
    unsigned char textSoundType_5b1_;
    unsigned char hasTextSound_5b2_;
    char unknown_5b3_;
    unsigned char isAdventureLogTable_5b4_;
};

// USA: UpdateChurchMenuLoad_ov003_021594c4
extern "C" ARM void UpdateChurchMenuLoad_ov003_021594c4(Struct_ov003_021594c4_2* church) {
#if defined(jpn)
    BackgroundLoader* var0 = BackgroundLoader::GetInstance();
    int var1 = GetMessageWindow_020421a0();
    unsigned char var2 = church->step_580_;

    if (var2 == 0) {
        church->pTextBuffer_7c_ = *(void**)(GetMessageWindow_020421a0() + 0x28);
        func_ov017_021d243c(1);
        church->unknown_0_[2].Reset();
        void* var3 = church->unknown_0_[2].Allocate(0x4000);
        char var4[0x40];
        unsigned int var5;
        sprintf(var4, gChurchStringPathFormat_ov003_jpn_0217e649, church->stringFileIndex_5a0_);
        LoadFileIntoMemory(var4, var3, &var5);
        church->unknown_0_[0].Reset();
        ((StringList*)(church->stringList_64_))->LoadFromMemory((SafeAllocator*)(&church->unknown_0_[0]), (const void*)(var3), var5);
        const char* var6 = ((StringList*)((Struct_0201099c_3*)church->stringList_64_))->GetString(0x32);
        if (var6 != NULL) {
            church->textSoundType_5b1_ = ParseDecimal_02005a94(var6);
        }
        if (church->textSoundType_5b1_ == 3) {
            church->textSoundType_5b1_ = 0;
            church->hasTextSound_5b2_ = 0;
        }
        *(int*)(var1 + Enum_ov003_021594c4_2152) = 1;
        *(unsigned char*)(var1 + 0x17ef) = 1;
        *(unsigned char*)(var1 + 0x17ff) |= 2;
        StartChurchMessage_ov003_02159250(church, church->pTextBuffer_7c_);
        if (church->stringFileIndex_5a0_ == 2 || church->visitType_587_ == 1 || church->visitType_587_ == 2) {
            if (church->stringFileIndex_5a0_ == 2) {
                church->isAdventureLogTable_5b4_ = 1;
                church->step_580_ = 2;
                church->loadTaskId_578_ = var0->QueueLoadFile(gPenSpritePath_ov003_0217fe5a, NULL);
                *(int*)(GetMessageWindow_020421a0() + Enum_ov003_021594c4_2152) = 1;
            } else {
                church->state_588_ = 10;
                church->step_580_ = 0;
            }
            church->isFontLoading_59d_ = 1;
            church->fontLoadStep_59e_ = 0;
            UpdateChurchFontLoad_ov003_02159464(church);
            return;
        }
        Struct_ov003_021594c4_4 var7 = data_ov003_0217f380.bgIndices_2_;
        Struct_ov003_021594c4_4 var8 = data_ov003_0217f380.priorities_0_;
        Struct_ov003_021594c4* var9;
        for (int var10 = 0; var10 < 2; var10++) {
            var9 = &church->bgLayers_1b0_[var10];
            ((BGLayer*)((unsigned char*)var9))->ConfigureTextMode(0);
            var9->isSubScreen_1c_0_ = 0;
            var9->bgIndex_1c_4_ = var7.unknown_0_[var10];
            ((BGLayer*)(var9))->SetPriority(var8.unknown_0_[var10]);
            ((BGLayer*)((BGLayer_0204b12c*)var9))->AllocateIndexBuffer((SafeAllocator*)(&church->unknown_0_[1]));
            ((BGLayer*)((BGLayer_02020cb8_5*)var9))->SetOffset(0, 0);
        }
        BG1CNT = (BG1CNT & 0x43) | 0x1d00;
        BG2CNT = (BG2CNT & 0x43) | 0x1e00;
        ColorEffect_ConfigureAlphaBlend(0x4000050, 2, 1, 10, 6);
        church->loadTaskId_578_ = var0->QueueLoadFile(gTopMenuBGPath_ov003_0217fe6b, NULL);
        church->step_580_++;
    }

    if (var2 == 1) {
        BackgroundLoader* var11 = BackgroundLoader::GetInstance();
        if (var11->GetTaskStatus(church->loadTaskId_578_) != 0) {
            char var12[4];
            void* var13;
            unsigned int var14;
            void* var15[2];
            int var16[2];
            var11->GetLoadedFileByID(church->loadTaskId_578_, &var13, &var14);
            int var17 = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)var13));
            for (int var18 = 0; var18 < var17; var18++) {
                var15[var18] = GetFileInPACByIndex((void*)((PacEntry_02020aec*)var13), var18, (const char**)((void**)var12), (unsigned int*)(&var16[var18]));
            }
            for (int var19 = 0; var19 < var17; var19++) {
                if (var15[var19] != NULL) {
                    ((BGLayer*)(&church->bgLayers_1b0_[1]))->ProcessGraphicsFile((const void*)var15[var19], (SafeAllocator*)(&church->unknown_0_[1]), var16[var19]);
                }
            }
            var11->RemoveTask(church->loadTaskId_578_);
            church->loadTaskId_578_ = -1;
            Struct_ov003_021594c4* var20;
            for (int var21 = 0; var21 < 2; var21++) {
                var20 = &church->bgLayers_1b0_[var21];
                ((BGLayer*)(var20))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
                ((BGLayer*)((BGLayer_02020cb8_2*)var20))->CleanCacheAndUploadIndexBuffer((const void*)(0));
            }
            church->unknown_0_[2].Reset();
            church->pCharacterData_57c_ = church->unknown_0_[2].Allocate(0x4000);
            for (int var22 = 0; var22 < 4; var22++) {
                Struct_ov003_021594c4_3* var23 = &church->textWindows_1f0_[var22];
                SetTextWindowBuffers_0204c7a8((TextWindow_0204c7a8*)var23, &church->unknown_0_[1], (int)church->pCharacterData_57c_, 0x400);
                var23->pBGLayer_4_ = &church->bgLayers_1b0_[1];
            }
            church->pBGLayers_18c_ = &church->bgLayers_1b0_[0];
            church->bgLayerCount_1a6_ = 2;
            SetTextWindowArray_0205cf78((TextWindowManager_0205cf78*)church->windowManager_f4_, (TextWindow_0205cf78_2*)church->textWindows_1f0_, 4);
            church->loadTaskId_578_ = var11->QueueLoadFile(gPenSpritePath_ov003_0217fe5a, NULL);
            church->step_580_++;
        }
    }

    if (var2 == 2) {
        if (var0->GetTaskStatus(church->loadTaskId_578_) != 0) {
            char var24[4];
            void* var25;
            unsigned int var26;
            int var27;
            church->isSubScreen_e8_ = 0;
            church->pMetatiles_d8_ = church->pMetatiles_ec_;
            church->metatileCount_e4_ = 0xe;
            church->pSpriteList_d4_ = church->pSpriteList_f0_;
            var0->GetLoadedFileByID(church->loadTaskId_578_, &var25, &var26);
            int var28 = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)var25));
            church->unknown_0_[3].Reset();
            for (int var29 = 0; var29 < var28; var29++) {
                void* var30 = GetFileInPACByIndex((void*)((PacEntry_02020aec*)var25), var29, (const char**)((void**)var24), (unsigned int*)(&var27));
                ((OBJSpriteSet*)(church->spriteSet_98_))->LoadFromNitroFile((void*)(var30), var27, (SafeAllocator*)(&church->unknown_0_[3]));
            }
            var0->RemoveTask(church->loadTaskId_578_);
            church->loadTaskId_578_ = -1;
            if (church->isAdventureLogTable_5b4_ != 0) {
                church->state_588_ = 3;
                church->step_580_ = 0;
                return;
            }
            church->isFontLoading_59d_ = 1;
            church->fontLoadStep_59e_ = 0;
            UpdateChurchFontLoad_ov003_02159464(church);
            church->step_580_++;
        }
    }

    if (var2 == 3 && *(int*)(var1 + Enum_ov003_021594c4_2160) == 3) {
        church->isFontLoading_59d_ = 1;
        BG0CNT = (BG0CNT & ~3) | 2;
        BG1CNT = (BG1CNT & ~3) | 1;
        BG2CNT = (BG2CNT & ~3);
        BG3CNT = (BG3CNT & ~3) | 3;
        DISPCNT = (DISPCNT & ~0x1f00) | 0x1700;
        unsigned char var31 = 0x3f;
        for (int var32 = 0; var32 < 6; var32++) {
            const char* var33 = ((StringList*)((Struct_0201099c_3*)church->stringList_64_))->GetString((short)var32);
            if (CompareStrings_020d3018(data_ov003_0217fe7e, var33) == 0) {
                var31 &= ~(1 << var32);
            }
        }
        SetChurchServiceMenuOptions_ov003_0215917c((Struct_ov003_0215917c*)church, var31);
        church->memberCount_590_ = GetOwnPartyOrder_02011494((char*)GameState::GetInstance(), church->partyOrder_591_);
        church->state_588_ = 1;
        church->step_580_ = 1;
    }
#else
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    int messageWindow = GetMessageWindow_020421a0();
    unsigned char step = church->step_580_;

    if (step == 0) {
        church->pTextBuffer_7c_ = *(void**)(GetMessageWindow_020421a0() + 0x5c);
        func_ov017_021d243c(1);
        char gp2Path[0x40];
        char innerFileName[0x18];
        sprintf(gp2Path, gChurchStringPathFormat_ov003_0217fe2d, church->stringFileIndex_5a0_);
        sprintf(innerFileName, gChurchStringFileNameFormat_ov003_0217fe48, church->stringFileIndex_5a0_);
        church->loadTaskId_578_ = backgroundLoader->QueueLoadFileInGP2(gp2Path, innerFileName, NULL);
        church->step_580_++;
    }

    if (step == 1) {
        if (backgroundLoader->GetTaskStatus(church->loadTaskId_578_) == 0) return;
        void* stringFile;
        unsigned int stringFileSize;
        backgroundLoader->GetLoadedFileByID(church->loadTaskId_578_, &stringFile, &stringFileSize);
        church->unknown_0_[0].Reset();
        ((StringList*)(church->stringList_64_))->LoadFromMemory((SafeAllocator*)(&church->unknown_0_[0]), (const void*)(stringFile), stringFileSize);
        backgroundLoader->RemoveTask(church->loadTaskId_578_);
        church->loadTaskId_578_ = -1;
        const char* textSoundTypeText = ((StringList*)((Struct_0201099c_3*)church->stringList_64_))->GetString(0x32);
        if (textSoundTypeText != NULL) {
            church->textSoundType_5b1_ = ParseDecimal_02005a94(textSoundTypeText);
        }
        if (church->textSoundType_5b1_ == 3) {
            church->textSoundType_5b1_ = 0;
            church->hasTextSound_5b2_ = 0;
        }
        *(int*)(messageWindow + Enum_ov003_021594c4_2456) = 1;
        *(unsigned char*)(messageWindow + 0x19bf) = 1;
        *(unsigned char*)(messageWindow + 0x19cf) = 1;
        StartChurchMessage_ov003_02159250(church, church->pTextBuffer_7c_);
        if (church->stringFileIndex_5a0_ == 2 || church->visitType_587_ == 1 || church->visitType_587_ == 2) {
            if (church->stringFileIndex_5a0_ == 2) {
                church->isAdventureLogTable_5b4_ = 1;
                church->step_580_ = 3;
                church->loadTaskId_578_ = backgroundLoader->QueueLoadFile(gPenSpritePath_ov003_0217fe5a, NULL);
                *(int*)(GetMessageWindow_020421a0() + Enum_ov003_021594c4_2456) = 1;
            } else {
                church->state_588_ = 10;
                church->step_580_ = 0;
            }
            church->isFontLoading_59d_ = 1;
            church->fontLoadStep_59e_ = 0;
            UpdateChurchFontLoad_ov003_02159464(church);
            return;
        }
        Struct_ov003_021594c4_4 bgIndices = data_ov003_0217f380.bgIndices_2_;
        Struct_ov003_021594c4_4 priorities = data_ov003_0217f380.priorities_0_;
        Struct_ov003_021594c4* bgLayer;
        for (int i = 0; i < 2; i++) {
            bgLayer = &church->bgLayers_1b0_[i];
            ((BGLayer*)((unsigned char*)bgLayer))->ConfigureTextMode(0);
            bgLayer->isSubScreen_1c_0_ = 0;
            bgLayer->bgIndex_1c_4_ = bgIndices.unknown_0_[i];
            ((BGLayer*)(bgLayer))->SetPriority(priorities.unknown_0_[i]);
            ((BGLayer*)((BGLayer_0204b12c*)bgLayer))->AllocateIndexBuffer((SafeAllocator*)(&church->unknown_0_[1]));
            ((BGLayer*)((BGLayer_02020cb8_5*)bgLayer))->SetOffset(0, 0);
        }
        BG1CNT = (BG1CNT & 0x43) | 0x1d00;
        BG2CNT = (BG2CNT & 0x43) | 0x1e00;
        ColorEffect_ConfigureAlphaBlend(0x4000050, 2, 1, 10, 6);
        church->loadTaskId_578_ = backgroundLoader->QueueLoadFile(gTopMenuBGPath_ov003_0217fe6b, NULL);
        church->step_580_++;
    }

    if (step == 2) {
        BackgroundLoader* graphicsLoader = BackgroundLoader::GetInstance();
        if (graphicsLoader->GetTaskStatus(church->loadTaskId_578_) != 0) {
            char innerName[4];
            void* pacFile;
            unsigned int pacFileSize;
            void* innerFiles[2];
            int innerLengths[2];
            graphicsLoader->GetLoadedFileByID(church->loadTaskId_578_, &pacFile, &pacFileSize);
            int fileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)pacFile));
            for (int i = 0; i < fileCount; i++) {
                innerFiles[i] = GetFileInPACByIndex((void*)((PacEntry_02020aec*)pacFile), i, (const char**)((void**)innerName), (unsigned int*)(&innerLengths[i]));
            }
            for (int i = 0; i < fileCount; i++) {
                if (innerFiles[i] != NULL) {
                    ((BGLayer*)(&church->bgLayers_1b0_[1]))->ProcessGraphicsFile((const void*)innerFiles[i], (SafeAllocator*)(&church->unknown_0_[1]), innerLengths[i]);
                }
            }
            graphicsLoader->RemoveTask(church->loadTaskId_578_);
            church->loadTaskId_578_ = -1;
            Struct_ov003_021594c4* bgLayer;
            for (int i = 0; i < 2; i++) {
                bgLayer = &church->bgLayers_1b0_[i];
                ((BGLayer*)(bgLayer))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
                ((BGLayer*)((BGLayer_02020cb8_2*)bgLayer))->CleanCacheAndUploadIndexBuffer((const void*)(0));
            }
            church->unknown_0_[2].Reset();
            church->pCharacterData_57c_ = church->unknown_0_[2].Allocate(0x4000);
            for (int i = 0; i < 4; i++) {
                Struct_ov003_021594c4_3* textWindow = &church->textWindows_1f0_[i];
                SetTextWindowBuffers_0204c7a8((TextWindow_0204c7a8*)textWindow, &church->unknown_0_[1], (int)church->pCharacterData_57c_, 0x400);
                textWindow->pBGLayer_4_ = &church->bgLayers_1b0_[1];
            }
            church->pBGLayers_18c_ = &church->bgLayers_1b0_[0];
            church->bgLayerCount_1a6_ = 2;
            SetTextWindowArray_0205cf78((TextWindowManager_0205cf78*)church->windowManager_f4_, (TextWindow_0205cf78_2*)church->textWindows_1f0_, 4);
            church->loadTaskId_578_ = graphicsLoader->QueueLoadFile(gPenSpritePath_ov003_0217fe5a, NULL);
            church->step_580_++;
        }
    }

    if (step == 3) {
        if (backgroundLoader->GetTaskStatus(church->loadTaskId_578_) != 0) {
            char innerName[4];
            void* pacFile;
            unsigned int pacFileSize;
            int innerLength;
            church->isSubScreen_e8_ = 0;
            church->pMetatiles_d8_ = church->pMetatiles_ec_;
            church->metatileCount_e4_ = 0xe;
            church->pSpriteList_d4_ = church->pSpriteList_f0_;
            backgroundLoader->GetLoadedFileByID(church->loadTaskId_578_, &pacFile, &pacFileSize);
            int fileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)pacFile));
            church->unknown_0_[3].Reset();
            for (int i = 0; i < fileCount; i++) {
                void* innerFile = GetFileInPACByIndex((void*)((PacEntry_02020aec*)pacFile), i, (const char**)((void**)innerName), (unsigned int*)(&innerLength));
                ((OBJSpriteSet*)(church->spriteSet_98_))->LoadFromNitroFile((void*)(innerFile), innerLength, (SafeAllocator*)(&church->unknown_0_[3]));
            }
            backgroundLoader->RemoveTask(church->loadTaskId_578_);
            church->loadTaskId_578_ = -1;
            if (church->isAdventureLogTable_5b4_ != 0) {
                church->state_588_ = 3;
                church->step_580_ = 0;
                return;
            }
            church->isFontLoading_59d_ = 1;
            church->fontLoadStep_59e_ = 0;
            UpdateChurchFontLoad_ov003_02159464(church);
            church->step_580_++;
        }
    }

    if (step == 4 && *(int*)(messageWindow + Enum_ov003_021594c4_2464) == 3) {
        church->isFontLoading_59d_ = 1;
        BG0CNT = (BG0CNT & ~3) | 2;
        BG1CNT = (BG1CNT & ~3) | 1;
        BG2CNT = (BG2CNT & ~3);
        BG3CNT = (BG3CNT & ~3) | 3;
        DISPCNT = (DISPCNT & ~0x1f00) | 0x1700;
        unsigned char optionMask = 0x3f;
        for (int i = 0; i < 6; i++) {
            const char* optionName = ((StringList*)((Struct_0201099c_3*)church->stringList_64_))->GetString((short)i);
            if (CompareStrings_020d3018(data_ov003_0217fe7e, optionName) == 0) {
                optionMask &= ~(1 << i);
            }
        }
        SetChurchServiceMenuOptions_ov003_0215917c((Struct_ov003_0215917c*)church, optionMask);
        church->memberCount_590_ = GetOwnPartyOrder_02011494((char*)GameState::GetInstance(), church->partyOrder_591_);
        church->state_588_ = 1;
        church->step_580_ = 1;
    }
#endif
}
