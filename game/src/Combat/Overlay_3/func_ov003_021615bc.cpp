#include "Combat/MenuNodeChain.h"
#include "Combat/MapDisplay.h"
#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Graphics.h"
#include "Resource/GameResources.h"
#include "Graphics/BGLayer.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/PAC.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif



#if defined(jpn)
enum { Enum_ov003_021615bc_4 = 3, Enum_ov003_021615bc_205 = 0xc9 };
enum { Enum_ov003_021615bc_552 = 0x110, Enum_ov003_021615bc_200 = 8, Enum_ov003_021615bc_2456 = 0x868, Enum_ov003_021615bc_32 = 0x20, Enum_ov003_021615bc_120 = 0x48, Enum_ov003_021615bc_64 = 0x34, Enum_ov003_021615bc_1844 = 0x524 };
extern "C" void func_02080654(void*, void*, const char*);
extern "C" int func_02081b80(void*, const char*);
extern const char data_ov003_0217e7e0[];
extern const char data_ov003_0217e7fa[];
extern const char data_ov003_0217e814[];
extern const char data_ov003_0217e82a[];
extern const char data_ov003_0217e862[];
extern const char data_ov003_0217e865[];
#else
enum { Enum_ov003_021615bc_4 = 4, Enum_ov003_021615bc_205 = 0xcd };
enum { Enum_ov003_021615bc_552 = 0x228, Enum_ov003_021615bc_200 = 0x464 - 0x39c, Enum_ov003_021615bc_2456 = 0x998, Enum_ov003_021615bc_44 = 0x2c, Enum_ov003_021615bc_120 = 0x78, Enum_ov003_021615bc_64 = 0x40, Enum_ov003_021615bc_1844 = 0x734 };
#endif

extern "C" void func_ov003_021602bc(void* arg0);
extern "C" void func_ov003_021672e4(void* arg0, int arg1, int arg2);
struct Struct_0205563c;
extern "C" void InitBeffEffect_0205563c(Struct_0205563c*);
extern "C" void InitGameObject_02032e58(void* object);
extern "C" void InitTextWindow_0204c684(void* textWindow);
extern "C" int UpdateMenuLayoutLoad_0207f9f4(void* menuLayout);
extern "C" void func_02081224(void* arg0, int arg1);
extern "C" void* func_0205ec34();
struct BGLayer_02020cb8;
struct BGLayer_0204b12c;
struct BGLayer_02020cb8_5;
struct BGLayer_0204af38;
struct TextWindow_0204c7a8;
extern "C" void SetTextWindowBuffers_0204c7a8(TextWindow_0204c7a8*, SafeAllocator*, int, unsigned int);
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;
struct Struct_0207f914;
extern "C" void func_0207f914(Struct_0207f914*, int, int, int);
extern "C" void* GetMessageWindow_020421a0();
extern "C" void CenterMenuLayoutText_0208108c(void* menuLayout, int textId);
extern "C" void SetMenuLayoutTextWrap_02081058(void* menuLayout, int textId, int wrapWidth);
extern "C" void SetMenuLayoutTextAlignment_02080798(void* menuLayout, int textId, int alignment);
struct Sprite_02043368_2;
struct SpriteAnimationList_02043368;
struct YesNoWindow_020e2490;
extern "C" void InitYesNoWindow_020e2490(YesNoWindow_020e2490*, int, int, void*, SafeAllocator*, int, unsigned char);
struct BGLayer_02020cb8_2;
struct MenuLayout_0207f7f0;
struct TextWindow_0207f7f0_2;
extern "C" void SetMenuLayoutWindowArray_0207f7f0(MenuLayout_0207f7f0*, TextWindow_0207f7f0_2*, int);
extern "C" unsigned char func_ov003_02160b50(void* arg0);
extern "C" int func_0206dfb0(int, unsigned char*, int);
extern "C" void SetFlag_0206df6c(void*, unsigned char*, int, int);
extern "C" void ColorEffect_ConfigureAlphaBlend(unsigned int* out, unsigned char a, unsigned char b, unsigned char c, int d);

extern char data_ov003_0217fff0[];
extern char data_ov003_0218000a[];
extern char data_ov003_0218001b[];
extern char data_ov003_02180035[];
extern int data_ov003_0217f454[];
extern int data_ov003_0217f460[];
extern char data_ov003_02180046[];
extern char data_ov003_0218005a[];
extern char data_ov003_0218006a[];
extern char data_ov003_02180083[];
extern short data_ov003_0217f46c[];
extern char data_ov003_0218008a[];

struct Struct_ov003_021615bc {
    char unknown_0_[0x28];
};

struct Struct_ov003_021615bc_2 {
    char unknown_0_[Enum_ov003_021615bc_2456];
    int isOpen_998_;
    char unknown_99c_[4];
    int messageState_9a0_;
};

struct Struct_ov003_021615bc_3 {
    char unknown_0_[Enum_ov003_021615bc_552];
    SafeAllocator objectAllocator_228_;
    char unknown_23c_[0x264 - 0x228 - sizeof(SafeAllocator)];
    SafeAllocator bgAllocator_264_;
    SafeAllocator textWindowAllocator_278_;
    SafeAllocator menuLayoutAllocator_28c_;
    SafeAllocator spriteAllocator_2a0_;
    SafeAllocator stringAllocator_2b4_;
    SafeAllocator yesNoWindowAllocator_2c8_;
    char stringList_2dc_[0x3c];
    void* pMemberInfoPanel_318_;
    void* unknown_31c_;
    void* unknown_320_;
    MenuLayout_0207f7f0* pMenuLayout_324_;
    BGLayer_02020cb8* pBGLayers_328_;
    TextWindow_0207f7f0_2* pTextWindows_32c_;
    char unknown_330_[4];
    char spriteSet_334_[0x3c];
    void* pSpriteList_370_;
    void* pMetatiles_374_;
    char unknown_378_[0x380 - 0x378];
    unsigned short metatileCount_380_;
    char unknown_382_[2];
    unsigned char isSubScreen_384_;
    char unknown_385_[3];
    Struct_ov003_021615bc* pAllocatedMetatiles_388_;
    void* pAllocatedSpriteList_38c_;
    void* pYesNoWindow_390_;
    void** pMemberNames_394_;
    void* pCharacterData_398_;
    char unknown_39c_[Enum_ov003_021615bc_200];
    unsigned int flags_464_;
    char unknown_468_[4];
    int loadTaskId_46c_;
    char unknown_470_[0xc];
    short unknown_47c_;
    short unknown_47e_;
    short unknown_480_;
    short partyMemberIndex_482_;
    short messageId_484_;
    short nextMessageId_486_;
    char unknown_488_[0x49e - 0x488];
    unsigned char multiplayerRole_49e_;
    char unknown_49f_[2];
    unsigned char entryKind_4a1_;
    char unknown_4a2_;
    unsigned char state_4a3_;
    unsigned char step_4a4_;
    unsigned char messageStep_4a5_;
    char unknown_4a6_;
    unsigned char fontLoadStep_4a7_;
};

// USA: UpdatePattyPavoMenuLoad_ov003_021615bc
extern "C" ARM void UpdatePattyPavoMenuLoad_ov003_021615bc(Struct_ov003_021615bc_3* pattyMenu) {
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    BGLayer_02020cb8* bgLayer;
    int i;
    int greetingMessageId;
    int bgIndex;
    if (pattyMenu->step_4a4_ == 0) {
        pattyMenu->objectAllocator_228_.Reset();
        pattyMenu->pMemberInfoPanel_318_ = pattyMenu->objectAllocator_228_.Allocate(Enum_ov003_021615bc_120);
        pattyMenu->unknown_31c_ = pattyMenu->objectAllocator_228_.Allocate(0x1c);
        pattyMenu->unknown_320_ = pattyMenu->objectAllocator_228_.Allocate(0x130);
        pattyMenu->pMenuLayout_324_ = (MenuLayout_0207f7f0*)pattyMenu->objectAllocator_228_.Allocate(Enum_ov003_021615bc_64);
        pattyMenu->pBGLayers_328_ = (BGLayer_02020cb8*)pattyMenu->objectAllocator_228_.Allocate(0x60);
        pattyMenu->pTextWindows_32c_ = (TextWindow_0207f7f0_2*)pattyMenu->objectAllocator_228_.Allocate(0x380);
        pattyMenu->pMemberNames_394_ = (void**)pattyMenu->objectAllocator_228_.Allocate(0x10);
        func_ov003_021602bc(pattyMenu);
        func_ov003_021672e4(pattyMenu->pMemberInfoPanel_318_, 0, -1);
        InitBeffEffect_0205563c((Struct_0205563c*)pattyMenu->unknown_31c_);
        InitGameObject_02032e58(pattyMenu->unknown_320_);
        ResetMenuLayout_0207f84c(pattyMenu->pMenuLayout_324_);
        for (int i = 0; i < 3; i++) {
            ((BGLayer*)((BGLayer_02020cb8*)(pattyMenu->pBGLayers_328_ + i)))->Reset();
        }
        for (int i = 0; i < 4; i++) {
            InitTextWindow_0204c684(pattyMenu->pTextWindows_32c_ + i);
        }
        if (pattyMenu->flags_464_ & 0x10000) {
#if defined(jpn)
            pattyMenu->loadTaskId_46c_ = backgroundLoader->QueueLoadFile(data_ov003_0217e7e0, NULL);
#else
            pattyMenu->loadTaskId_46c_ = backgroundLoader->QueueLoadFileInGP2(data_ov003_0217fff0, data_ov003_0218000a, NULL);
#endif
        } else {
#if defined(jpn)
            pattyMenu->loadTaskId_46c_ = backgroundLoader->QueueLoadFile(data_ov003_0217e7fa, NULL);
#else
            pattyMenu->loadTaskId_46c_ = backgroundLoader->QueueLoadFileInGP2(data_ov003_0218001b, data_ov003_02180035, NULL);
#endif
        }
        pattyMenu->step_4a4_ = pattyMenu->step_4a4_ + 1;
    }
    if (pattyMenu->step_4a4_ == 1) {
        if (backgroundLoader->GetTaskStatus(pattyMenu->loadTaskId_46c_) != 0) {
            void* stringFile;
            unsigned int stringFileSize;
            backgroundLoader->GetLoadedFileByID(pattyMenu->loadTaskId_46c_, &stringFile, &stringFileSize);
            pattyMenu->stringAllocator_2b4_.Reset();
            ((StringList*)(pattyMenu->stringList_2dc_))->LoadFromMemory((SafeAllocator*)(&pattyMenu->stringAllocator_2b4_), (const void*)(stringFile), stringFileSize);
            backgroundLoader->RemoveTask(pattyMenu->loadTaskId_46c_);
            pattyMenu->loadTaskId_46c_ = -1;
            pattyMenu->step_4a4_ = pattyMenu->step_4a4_ + 1;
        }
    }
    if (pattyMenu->step_4a4_ == 2) {
        pattyMenu->bgAllocator_264_.Reset();
        for (i = 0; i < 3; i++) {
            bgLayer = pattyMenu->pBGLayers_328_ + i;
            ((BGLayer*)((unsigned char*)bgLayer))->ConfigureTextMode(0);
            bgIndex = data_ov003_0217f454[i];
            bgLayer->isSubScreen_1c_0_ = 0;
            bgLayer->bgIndex_1c_4_ = bgIndex;
            ((BGLayer*)(bgLayer))->SetPriority(data_ov003_0217f460[i]);
            ((BGLayer*)((BGLayer_0204b12c*)bgLayer))->AllocateIndexBuffer((SafeAllocator*)((SafeAllocator*)&pattyMenu->bgAllocator_264_));
            ((BGLayer*)((BGLayer_02020cb8_5*)bgLayer))->SetOffset(0, 0);
            if (bgIndex == 3) {
                ((BGLayer*)((BGLayer_0204af38*)bgLayer))->AllocateSprites(5, (SafeAllocator*)((SafeAllocator*)&pattyMenu->bgAllocator_264_));
            }
        }
        BG1CNT = (BG1CNT & 0x43) | 0x1e00;
        BG2CNT = (BG2CNT & 0x43) | 0x1f00;
        BG3CNT = (BG3CNT & 0x43) | 0x1d08;
        ColorEffect_ConfigureAlphaBlend((unsigned int*)0x4000050, 2, 9, 0xa, 6);
#if defined(jpn)
            pattyMenu->loadTaskId_46c_ = backgroundLoader->QueueLoadFile(data_ov003_0217e814, NULL);
#else
        pattyMenu->loadTaskId_46c_ = backgroundLoader->QueueLoadFileInGP2(data_ov003_02180046, data_ov003_0218005a, NULL);
#endif
        pattyMenu->step_4a4_ = pattyMenu->step_4a4_ + 1;
    }
    if (pattyMenu->step_4a4_ == 3) {
        if (backgroundLoader->GetTaskStatus(pattyMenu->loadTaskId_46c_) != 0) {
            void* bgFiles[8];
            int bgFileSizes[8];
            void* bgFileName;
            void* bgPacFile;
            unsigned int bgPacFileSize;
            backgroundLoader->GetLoadedFileByID(pattyMenu->loadTaskId_46c_, &bgPacFile, &bgPacFileSize);
            int numFiles = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)bgPacFile));
            for (int i = 0; i < numFiles; i++) {
                bgFiles[i] = GetFileInPACByIndex((void*)((PacEntry_02020aec*)bgPacFile), i, (const char**)(&bgFileName), (unsigned int*)(&bgFileSizes[i]));
            }
            for (int i = 0; i < numFiles; i++) {
                if (bgFiles[i] != NULL) {
                    if (i == 0) {
                        ((BGLayer*)(pattyMenu->pBGLayers_328_ + 1))->ProcessGraphicsFile((const void*)bgFiles[i], (SafeAllocator*)(&pattyMenu->bgAllocator_264_), bgFileSizes[i]);
                    } else {
                        ((BGLayer*)(pattyMenu->pBGLayers_328_ + 2))->ProcessGraphicsFile((const void*)bgFiles[i], (SafeAllocator*)(&pattyMenu->bgAllocator_264_), bgFileSizes[i]);
                    }
                }
            }
            backgroundLoader->RemoveTask(pattyMenu->loadTaskId_46c_);
            pattyMenu->loadTaskId_46c_ = -1;
            BGLayer_02020cb8* clearedBGLayer;
            for (int i = 0; i < 3; i++) {
                clearedBGLayer = pattyMenu->pBGLayers_328_ + i;
                ((BGLayer*)(clearedBGLayer))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
                ((BGLayer*)((BGLayer_02020cb8_2*)clearedBGLayer))->CleanCacheAndUploadIndexBuffer((const void*)(NULL));
            }
            pattyMenu->textWindowAllocator_278_.Reset();
            pattyMenu->pCharacterData_398_ = pattyMenu->textWindowAllocator_278_.Allocate(0x6000);
            TextWindow_0207f7f0_2* textWindow;
            for (int i = 0; i < 4; i++) {
                textWindow = pattyMenu->pTextWindows_32c_ + i;
                SetTextWindowBuffers_0204c7a8((TextWindow_0204c7a8*)textWindow, (SafeAllocator*)&pattyMenu->textWindowAllocator_278_, (int)pattyMenu->pCharacterData_398_, 0x400);
                textWindow->pBGLayer_4_ = pattyMenu->pBGLayers_328_ + 1;
            }
            pattyMenu->step_4a4_ = pattyMenu->step_4a4_ + 1;
        }
    }
    if (pattyMenu->step_4a4_ == 4) {
        pattyMenu->menuLayoutAllocator_28c_.Reset();
#if defined(jpn)
        func_02080654(pattyMenu->pMenuLayout_324_, &pattyMenu->menuLayoutAllocator_28c_, data_ov003_0217e82a);
#else
        func_0207f914((Struct_0207f914*)pattyMenu->pMenuLayout_324_, (int)&pattyMenu->menuLayoutAllocator_28c_, (int)data_ov003_0218006a, (int)data_ov003_02180083);
#endif
        pattyMenu->step_4a4_ = pattyMenu->step_4a4_ + 1;
    }
    if (pattyMenu->step_4a4_ == 5) {
        int loadStatus = UpdateMenuLayoutLoad_0207f9f4(pattyMenu->pMenuLayout_324_);
        if (loadStatus == 0) {
            pattyMenu->step_4a4_ = pattyMenu->step_4a4_ + 1;
        }
        if (loadStatus < 0) {
            pattyMenu->state_4a3_ = 0x10;
        }
    }
    if (pattyMenu->step_4a4_ == 6) {
#if defined(jpn)
        MenuLayout_0207f7f0* var22 = pattyMenu->pMenuLayout_324_;
        var22->pageArrowWidth_3b_ = 0x12;
        var22->pageArrowHeight_3c_ = 0x10;
#endif
        if (pattyMenu->flags_464_ & 0x20000) {
            Struct_ov003_021615bc_2* messageWindow = (Struct_ov003_021615bc_2*)GetMessageWindow_020421a0();
            if (messageWindow->isOpen_998_ != 0 && messageWindow->messageState_9a0_ != 3) {
                return;
            }
            pattyMenu->flags_464_ &= ~0x20000;
        }
#if !defined(jpn)
        MenuLayout_0207f7f0* menuLayout = pattyMenu->pMenuLayout_324_;
        menuLayout->pageArrowWidth_3b_ = 0x12;
        menuLayout->pageArrowHeight_3c_ = 0x10;
        CenterMenuLayoutText_0208108c(menuLayout, 0);
        CenterMenuLayoutText_0208108c(menuLayout, 1);
        short* nextTextId = data_ov003_0217f46c;
        for (;;) {
            if (*nextTextId < 0) {
                break;
            }
            SetMenuLayoutTextWrap_02081058(menuLayout, *nextTextId, 0x90);
            nextTextId++;
        }
        SetMenuLayoutTextWrap_02081058(menuLayout, 0xc1, 0x9c);
        SetMenuLayoutTextWrap_02081058(menuLayout, 0xc2, 0x9c);
        SetMenuLayoutTextWrap_02081058(menuLayout, 0xc3, 0x9c);
        short textId = 0x64;
        for (int i = 0; i < 8; i++) {
            SetMenuLayoutTextAlignment_02080798(menuLayout, textId, 1);
            textId++;
        }
#endif
        pattyMenu->spriteAllocator_2a0_.Reset();
        pattyMenu->pAllocatedMetatiles_388_ = (Struct_ov003_021615bc*)pattyMenu->spriteAllocator_2a0_.Allocate(0x3e8);
        pattyMenu->pAllocatedSpriteList_38c_ = pattyMenu->spriteAllocator_2a0_.Allocate(8);
        for (int i = 0; i < 0x19; i++) {
            ((OBJSpriteSet::Metatile*)((Sprite_02043368_2*)(pattyMenu->pAllocatedMetatiles_388_ + i)))->Reset();
        }
        ((OBJSpriteSet::List*)((SpriteAnimationList_02043368*)pattyMenu->pAllocatedSpriteList_38c_))->Reset();
        pattyMenu->isSubScreen_384_ = 0;
        pattyMenu->pMetatiles_374_ = pattyMenu->pAllocatedMetatiles_388_;
        pattyMenu->metatileCount_380_ = 0x19;
        pattyMenu->pSpriteList_370_ = pattyMenu->pAllocatedSpriteList_38c_;
        pattyMenu->yesNoWindowAllocator_2c8_.Reset();
        pattyMenu->pYesNoWindow_390_ = pattyMenu->yesNoWindowAllocator_2c8_.Allocate(0x24);
        InitYesNoWindow_020e2490((YesNoWindow_020e2490*)pattyMenu->pYesNoWindow_390_, 0, 1, pattyMenu->pAllocatedSpriteList_38c_, &pattyMenu->yesNoWindowAllocator_2c8_, Enum_ov003_021615bc_4, 0x40);
        pattyMenu->loadTaskId_46c_ = backgroundLoader->QueueLoadFile(data_ov003_0218008a, NULL);
        pattyMenu->step_4a4_ = pattyMenu->step_4a4_ + 1;
    }
    if (pattyMenu->step_4a4_ == 7) {
        if (backgroundLoader->GetTaskStatus(pattyMenu->loadTaskId_46c_) != 0) {
            void* spriteFileName;
            void* spritePacFile;
            unsigned int spritePacFileSize;
            int spriteFileSize;
            backgroundLoader->GetLoadedFileByID(pattyMenu->loadTaskId_46c_, &spritePacFile, &spritePacFileSize);
            int numSpriteFiles = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)spritePacFile));
            for (int i = 0; i < numSpriteFiles; i++) {
                void* spriteFile = GetFileInPACByIndex((void*)((PacEntry_02020aec*)spritePacFile), i, (const char**)(&spriteFileName), (unsigned int*)(&spriteFileSize));
                ((OBJSpriteSet*)(pattyMenu->spriteSet_334_))->LoadFromNitroFile((void*)(spriteFile), spriteFileSize, (SafeAllocator*)(&pattyMenu->spriteAllocator_2a0_));
            }
            ((OBJSpriteSet*)(pattyMenu->spriteSet_334_))->AssignOBJIndices((OBJSpriteSet::Metatile*)((char*)pattyMenu->pAllocatedMetatiles_388_), 0x19, 0x40);
            backgroundLoader->RemoveTask(pattyMenu->loadTaskId_46c_);
            pattyMenu->loadTaskId_46c_ = -1;
            pattyMenu->step_4a4_ = pattyMenu->step_4a4_ + 1;
        }
    }
    if (pattyMenu->step_4a4_ == 8) {
        MenuLayout_0207f7f0* menuLayout = pattyMenu->pMenuLayout_324_;
#if defined(jpn)
        pattyMenu->unknown_47c_ = func_02081b80(menuLayout, data_ov003_0217e862);
        pattyMenu->unknown_47e_ = func_02081b80(menuLayout, data_ov003_0217e865);
#endif
        BG0CNT = (BG0CNT & ~3) | 3;
        BG1CNT = (BG1CNT & ~3) | 1;
        BG2CNT = (BG2CNT & ~3);
        BG3CNT = (BG3CNT & ~3) | 2;
        DISPCNT = (DISPCNT & ~0x1f00) | 0x1f00;
        ColorEffect_ConfigureAlphaBlend((unsigned int*)0x4000050, 2, 9, 0xa, 6);
        menuLayout->pBGLayers_2c_ = pattyMenu->pBGLayers_328_;
        menuLayout->bgLayerCount_38_ = 2;
        SetMenuLayoutWindowArray_0207f7f0(menuLayout, pattyMenu->pTextWindows_32c_, 4);
        menuLayout->windowBGIndex_3a_ = 2;
#if !defined(jpn)
        func_02081224(menuLayout, 0x19);
        func_02081224(menuLayout, 0x1a);
        func_02081224(menuLayout, 0x1b);
        pattyMenu->multiplayerRole_49e_ = func_ov003_02160b50(pattyMenu);
#endif
        char* flagManager = (char*)func_0205ec34();
        if (pattyMenu->flags_464_ & 0x10000) {
            pattyMenu->state_4a3_ = 0xa;
            pattyMenu->step_4a4_ = 0;
        } else if (pattyMenu->entryKind_4a1_ == 1) {
            pattyMenu->state_4a3_ = 4;
            pattyMenu->step_4a4_ = 2;
        } else if (pattyMenu->entryKind_4a1_ == 2) {
            pattyMenu->state_4a3_ = 4;
            pattyMenu->step_4a4_ = 0;
        } else if (pattyMenu->entryKind_4a1_ == 3) {
            pattyMenu->messageId_484_ = 0x50;
            pattyMenu->nextMessageId_486_ = 2;
            pattyMenu->step_4a4_ = 0;
            pattyMenu->messageStep_4a5_ = 0;
            pattyMenu->state_4a3_ = 1;
            pattyMenu->flags_464_ |= 0x10;
            char* gameResources = (char*)GetGameResources();
            pattyMenu->partyMemberIndex_482_ = *(unsigned char*)(*(char**)(gameResources + 0x3000 + Enum_ov003_021615bc_1844) + Enum_ov003_021615bc_205);
        } else if (pattyMenu->entryKind_4a1_ == 4) {
            pattyMenu->messageId_484_ = 0xd;
            pattyMenu->nextMessageId_486_ = 2;
            pattyMenu->step_4a4_ = 0;
            pattyMenu->messageStep_4a5_ = 0;
            pattyMenu->state_4a3_ = 1;
            pattyMenu->flags_464_ |= 8;
        } else {
#if defined(jpn)
            pattyMenu->multiplayerRole_49e_ = func_ov003_02160b50(pattyMenu);
#endif
            if (pattyMenu->multiplayerRole_49e_ != 0 && pattyMenu->multiplayerRole_49e_ != 1) {
                if (pattyMenu->multiplayerRole_49e_ == 2) {
                    greetingMessageId = 3;
                }
            } else {
                greetingMessageId = 0;
            }
            pattyMenu->messageId_484_ = greetingMessageId;
            pattyMenu->nextMessageId_486_ = -1;
            int isFirstVisitMessageAllowed = 1;
            GameObject* protagonist = GameState::GetInstance()->GetProtagonist();
            if (protagonist != NULL && (**(unsigned int**)((char*)protagonist + 0x130) & 1)) {
                pattyMenu->messageId_484_ = 3;
                pattyMenu->nextMessageId_486_ = -1;
                isFirstVisitMessageAllowed = 0;
            }
            if (isFirstVisitMessageAllowed != 0 && pattyMenu->multiplayerRole_49e_ != 2) {
                if (func_0206dfb0((int)flagManager, (unsigned char*)(flagManager + 0x8c), 0x77e) == 0) {
                    SetFlag_0206df6c(flagManager, (unsigned char*)(flagManager + 0x8c), 0x77e, 1);
                    pattyMenu->messageId_484_ = 0x4b;
                    pattyMenu->nextMessageId_486_ = greetingMessageId;
                }
            }
            pattyMenu->state_4a3_ = 1;
            pattyMenu->step_4a4_ = 0;
            pattyMenu->messageStep_4a5_ = 0;
        }
        pattyMenu->flags_464_ |= 0x1000;
        pattyMenu->fontLoadStep_4a7_ = 0;
    }
}
