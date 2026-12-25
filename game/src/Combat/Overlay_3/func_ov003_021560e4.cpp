#include "Combat/MenuNodeChain.h"
#include "Combat/MapDisplay.h"
#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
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
enum { Enum_ov003_021560e4_464 = 0x1cc, Enum_ov003_021560e4_1820 = 0x50c, Enum_ov003_021560e4_2456 = 0x868, Enum_ov003_021560e4_32 = 0x20, Enum_ov003_021560e4_44 = 0x2c, Enum_ov003_021560e4_46 = 0x2e };
extern "C" void SetMessageString_02046574(void*, int, char*);
extern "C" void StartMessage_0204500c(void*, void*, int);
extern "C" void func_02080654(void*, void*, const char*);
extern const char data_ov003_0217e554[];
extern const char data_ov003_0217e56e[];
extern const char data_ov003_0217e595[];
extern const char data_ov003_0217e5b3[];
extern const char data_ov003_0217e5c9[];
#else
enum { Enum_ov003_021560e4_464 = 0x1d0, Enum_ov003_021560e4_1820 = 0x71c, Enum_ov003_021560e4_2456 = 0x998, Enum_ov003_021560e4_44_2 = 0x2c, Enum_ov003_021560e4_56 = 0x38, Enum_ov003_021560e4_58 = 0x3a };
#endif

extern "C" {
void ColorEffect_ConfigureAlphaBlend(int, int, int, int, int);
int GetProtagonistObjectIndex_020100a8(void*);
int func_0206dfb0(void*, void*, int);
void ResetLayout_ov023_021e20c0(void*);
void SetTextWindowBuffers_0204c7a8(void*, void*, int, int);
void ClearMenuLayoutBGScreenData_0207fcb8(void*);
void SetMenuLayoutWindowPosition_020807fc(void*, int, int, int);
void* GetTimedMessageQueue_020d7a50(void);
void* GetMessageWindow_020421a0(void);
void GetMenuLayoutTextOffset_02080828(void*, short, short*, short*);
void GetMenuLayoutWindowSize_02080878(void*, int, short*, short*);
void SetMenuLayoutTextOffset_02080854(void*, short, int, int);
void SetMenuLayoutWindowSize_020808a4(void*, int, int, int);
void FlushMenuLayoutBGScreenData_0207fd44(void*);
void CopyMenuLayoutBGScreenDataToVRAM_0207fd88(void*);
void CloseMenuLayoutWindows_0207fe44(void*);
int CountAbbeyVocations_ov003_0215570c(void*);
int FindMenuLayoutTextStringIdString_02081010(void*, int);
void ClearTimedMessageQueue_020d7aa0(void*);
void InitPartyMemberNoun_020e4bf4(void*, int);
void func_020807c4(void*, int, short*, short*);
void func_0207f914(void*, void*, const char*, const char*);
int IsAbbeyMemberCursed_ov003_02155f88(void*, int);
void _ZN13SafeAllocator5ResetEv(void*);
int func_020420e8(int, int);
#if !defined(jpn)
void StartMessage_0204500c(void*, void*, int, int);
#endif
void ClearMessageParams_02046380(void*);
void* func_0205ec34(void);
int UpdateMenuLayoutLoad_0207f9f4(void*);
void BuildAbbeyVocationList_ov003_02156054(void*);
void LoadLayout_ov023_021e20f0(void*, void*, void*, unsigned int);
}

extern const char data_ov003_0217fce4[];
extern const char data_ov003_0217fcfe[];
extern const char data_ov003_0217fd0f[];
extern const char data_ov003_0217fd23[];
extern const char data_ov003_0217fd33[];
extern const char data_ov003_0217fd46[];
extern const char data_ov003_0217fd60[];
extern const char data_ov003_0217fd68[];
extern const char data_ov003_0217fd7e[];
extern const char data_ov003_0217fd90[];
extern const char data_ov003_0217fdaa[];
struct Struct_ov003_0217f29c {
    unsigned char layerSettings_0_[2];
};
extern const Struct_ov003_0217f29c data_ov003_0217f29c[];
extern const short data_ov003_0217f2a0[];
extern const short data_ov003_0217f2ae[];

struct Struct_02000c9c_82 {
    unsigned char unknown_0_0_ : 4;
    unsigned char unknown_0_4_ : 4;
};

struct Struct_ov003_021560e4 {
    void* pAllocators_0_;
    char unknown_4_[0xc - 4];
    int pCharacterData_c_;
    BGLayer_02020cb8* pBGLayers_10_;
    TextWindow_0207f7f0_2* pWindows_14_;
    MenuLayout_0207f7f0* pMenuLayout_18_;
    void* pYesNoWindow_1c_;
    char unknown_20_[4];
    int pMetatiles_24_;
    char unknown_28_[4];
    char spriteSet_2c_[0x68 - 0x2c];
    int pSpriteList_68_;
    int pMetatiles_6c_;
    char unknown_70_[0x78 - 0x70];
    short metatileCount_78_;
    char unknown_7a_[2];
    char isSubScreen_7c_;
    char unknown_7d_[0xe4 - 0x7d];
    char messages_e4_[0xfc - 0xe4];
    char vocationTexts_fc_[0x114 - 0xfc];
    char layout_114_[Enum_ov003_021560e4_464 - 0x114];
    int taskID_1d0_;
    char unknown_1d4_[0x1ec - 0x1d4];
    short messageId_1ec_;
    short nextMessageId_1ee_;
    char unknown_1f0_[2];
    unsigned char partyOrder_1f2_;
    char unknown_1f3_[4];
    char memberIndex_1f7_;
    unsigned char state_1f8_;
    unsigned char step_1f9_;
    char unknown_1fa_;
    unsigned char hasCompanions_1fb_;
    unsigned int menuFlags_1fc_;
};

// USA: UpdateAbbeyMenuLoad_ov003_021560e4
extern "C" ARM void UpdateAbbeyMenuLoad_ov003_021560e4(Struct_ov003_021560e4* abbey) {
    char* allocators;
    int step;
    BackgroundLoader* backgroundLoader;
    backgroundLoader = BackgroundLoader::GetInstance();
    step = abbey->step_1f9_;

    if (step == 0) {
        if (abbey->menuFlags_1fc_ & 1) {
            ClearTimedMessageQueue_020d7aa0(GetTimedMessageQueue_020d7a50());
        }
        BuildAbbeyVocationList_ov003_02156054(abbey);
        FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
        CancelFontLoad_02094ab0(fontLoader);
        RequestFontLoad_02094b34(fontLoader, 0x66, 0x1f5, 0, 0);
        abbey->step_1f9_ = abbey->step_1f9_ + 1;
    } else if (step == 1) {
        if (UpdateFontLoad_02094b4c(GetFontLoader_02094a00())) {
#if defined(jpn)
            abbey->taskID_1d0_ = backgroundLoader->QueueLoadFile(data_ov003_0217e554, 0);
#else
            abbey->taskID_1d0_ = backgroundLoader->QueueLoadFileInGP2(data_ov003_0217fce4, data_ov003_0217fcfe, 0);
#endif
            abbey->step_1f9_ = abbey->step_1f9_ + 1;
        }
    } else if (step == 2) {
        if (backgroundLoader->GetTaskStatus(abbey->taskID_1d0_)) {
            int noun[3];
            void* fileData;
            unsigned int fileSize;
            backgroundLoader->GetLoadedFileByID(abbey->taskID_1d0_, &fileData, &fileSize);
            void* alloc = abbey->pAllocators_0_;
            _ZN13SafeAllocator5ResetEv(alloc);
            ((StringList*)(abbey->messages_e4_))->Reset();
            ((StringList*)(abbey->messages_e4_))->LoadFromMemory((SafeAllocator*)(alloc), (const void*)(fileData), fileSize);
            backgroundLoader->RemoveTask(abbey->taskID_1d0_);
            abbey->taskID_1d0_ = -1;
            char* messageWindow = (char*)GetMessageWindow_020421a0();
            int idx = -1;
            if (abbey->menuFlags_1fc_ & 1) {
                idx = 0x1a;
                char* resources = (char*)GetGameResources();
                int partyMemberIndex = *(short*)(*(char**)(resources + 0x3000 + Enum_ov003_021560e4_1820) + 0x22);
                GameState* gameState = GameState::GetInstance();
                GameObject* partyMember = gameState->GetPartyMemberByIndex(partyMemberIndex);
                if (partyMember == 0) {
                    partyMember = gameState->GetPartyMemberByIndex(GetProtagonistObjectIndex_020100a8(gameState));
                }
                ClearMessageParams_02046380(messageWindow);
#if defined(jpn)
                if (partyMember != 0) {
                    SetMessageString_02046574(messageWindow, 0, *(char**)((char*)partyMember + 0x134));
                }
#else
                InitPartyMemberNoun_020e4bf4(noun, partyMember->obj3D_.unknown_4_);
                *(void**)messageWindow = noun;
#endif
            } else {
                char* flagManager = (char*)func_0205ec34();
                if (func_0206dfb0(flagManager, flagManager + 0x8c, 0x799)) {
                    idx = 0;
                } else {
                    abbey->messageId_1ec_ = 0;
                    abbey->nextMessageId_1ee_ = 1;
                    abbey->state_1f8_ = 7;
                }
            }
            void* text = ((void*)((StringList*)(abbey->messages_e4_))->GetString(idx));
            if (text) {
#if defined(jpn)
                StartMessage_0204500c(messageWindow, text, 0);
#else
                StartMessage_0204500c(messageWindow, text, 0, 0xe3);
#endif
                *(int*)(messageWindow + Enum_ov003_021560e4_2456) = 1;
                *(int*)(messageWindow + Enum_ov003_021560e4_2456 + 4) = 1;
            }
            ((OBJSpriteSet*)(abbey->spriteSet_2c_))->Reset();
            abbey->isSubScreen_7c_ = 0;
            abbey->pMetatiles_6c_ = abbey->pMetatiles_24_;
            abbey->metatileCount_78_ = 10;
            if (abbey->pYesNoWindow_1c_) {
                abbey->pSpriteList_68_ = *(int*)((char*)abbey->pYesNoWindow_1c_ + 0x20);
            }
#if defined(jpn)
            abbey->taskID_1d0_ = backgroundLoader->QueueLoadFile(data_ov003_0217e56e, 0);
#else
            abbey->taskID_1d0_ = backgroundLoader->QueueLoadFileInGP2(data_ov003_0217fd0f, data_ov003_0217fd23, 0);
#endif
            abbey->step_1f9_ = abbey->step_1f9_ + 1;
        }
    } else if (step == 3) {
        if (backgroundLoader->GetTaskStatus(abbey->taskID_1d0_)) {
            void* spriteFilename;
            void* pac;
            unsigned int spritePacSize;
            int length;
            backgroundLoader->GetLoadedFileByID(abbey->taskID_1d0_, &pac, &spritePacSize);
            int spriteFileCount = GetNumFilesInPAC((const void*)(pac));
            allocators = (char*)abbey->pAllocators_0_;
            _ZN13SafeAllocator5ResetEv(allocators + 0x3c);
            for (int i = 0; i < spriteFileCount; i++) {
                void* fileData = (void*)GetFileInPACByIndex((void*)(pac), i, (const char**)(&spriteFilename), (unsigned int*)(&length));
                ((OBJSpriteSet*)(abbey->spriteSet_2c_))->LoadFromNitroFile((void*)(fileData), length, (SafeAllocator*)(allocators + 0x3c));
            }
            backgroundLoader->RemoveTask(abbey->taskID_1d0_);
            abbey->taskID_1d0_ = -1;
            allocators = (char*)abbey->pAllocators_0_;
            _ZN13SafeAllocator5ResetEv(allocators + 0x14);
            Struct_ov003_0217f29c bgIndices = data_ov003_0217f29c[0];
            Struct_ov003_0217f29c priorities = data_ov003_0217f29c[1];
            for (unsigned char i = 0; i < 2; i++) {
                BGLayer_02020cb8* bgLayer = abbey->pBGLayers_10_ + i;
                ((BGLayer*)(bgLayer))->ConfigureTextMode(0);
                bgLayer->isSubScreen_1c_0_ = 0;
                bgLayer->bgIndex_1c_4_ = bgIndices.layerSettings_0_[i];
                ((BGLayer*)(bgLayer))->SetPriority(priorities.layerSettings_0_[i]);
                ((BGLayer*)(bgLayer))->AllocateIndexBuffer((SafeAllocator*)(allocators + 0x14));
                ((BGLayer*)(bgLayer))->SetOffset(0, 0);
            }
            *(volatile unsigned short*)0x400000a = (*(volatile unsigned short*)0x400000a & 0x43) | 0x1e00;
            *(volatile unsigned short*)0x400000c = (*(volatile unsigned short*)0x400000c & 0x43) | 0x1f00;
            ColorEffect_ConfigureAlphaBlend(0x4000050, 4, 1, 10, 6);
            abbey->taskID_1d0_ = backgroundLoader->QueueLoadFile(data_ov003_0217fd33, 0);
            abbey->step_1f9_ = abbey->step_1f9_ + 1;
        }
    } else if (step == 4) {
        if (backgroundLoader->GetTaskStatus(abbey->taskID_1d0_)) {
            void* bgFilename;
            void* pac;
            unsigned int bgPacSize;
            int bgFileSize;
            backgroundLoader->GetLoadedFileByID(abbey->taskID_1d0_, &pac, &bgPacSize);
            int bgFileCount = GetNumFilesInPAC((const void*)(pac));
            BGLayer_02020cb8* bgLayers = abbey->pBGLayers_10_;
            for (int i = 0; i < bgFileCount; i++) {
                void* fileData = (void*)GetFileInPACByIndex((void*)(pac), i, (const char**)(&bgFilename), (unsigned int*)(&bgFileSize));
                ((BGLayer*)bgLayers)->ProcessGraphicsFile((const void*)fileData, (SafeAllocator*)0, bgFileSize);
            }
            backgroundLoader->RemoveTask(abbey->taskID_1d0_);
            abbey->taskID_1d0_ = -1;
            char* allocators = (char*)abbey->pAllocators_0_;
            for (unsigned char i = 0; i < 3; i++) {
                TextWindow_0207f7f0_2* window = abbey->pWindows_14_ + i;
                SetTextWindowBuffers_0204c7a8(window, allocators + 0x14, abbey->pCharacterData_c_, 0x4cc);
                window->pBGLayer_4_ = abbey->pBGLayers_10_;
            }
            allocators = (char*)abbey->pAllocators_0_;
            _ZN13SafeAllocator5ResetEv(allocators + 0x28);
#if defined(jpn)
            func_02080654(abbey->pMenuLayout_18_, allocators + 0x28, data_ov003_0217e595);
#else
            func_0207f914(abbey->pMenuLayout_18_, allocators + 0x28, data_ov003_0217fd46, data_ov003_0217fd60);
#endif
            abbey->step_1f9_ = abbey->step_1f9_ + 1;
        }
    } else if (step == 5) {
        int loadResult = UpdateMenuLayoutLoad_0207f9f4(abbey->pMenuLayout_18_);
        if (loadResult == 0) {
            abbey->step_1f9_ = abbey->step_1f9_ + 1;
        }
        if (loadResult < 0) {
            abbey->state_1f8_ = 7;
        }
    } else if (step == 6) {
        void* menuLayout = abbey->pMenuLayout_18_;
#if !defined(jpn)
        short windowX, windowY, width, height;
        func_020807c4(menuLayout, 2, &windowX, &windowY);
        GetMenuLayoutWindowSize_02080878(menuLayout, 2, &width, &height);
        int maxTextWidth = 0;
        for (int i = 0; i < 2; i++) {
            int textWidth = func_020420e8(FindMenuLayoutTextStringIdString_02081010(menuLayout, data_ov003_0217f2a0[i]), 0);
            if (maxTextWidth < textWidth) maxTextWidth = textWidth;
        }
        width = (maxTextWidth + 0x1b) & ~7;
        width = width >> 3;
        if (width & 1) width = width + 1;
        windowX = (0x20 - width) >> 1;
        windowX = windowX << 3;
        SetMenuLayoutWindowPosition_020807fc(menuLayout, 2, windowX, windowY);
        SetMenuLayoutWindowSize_020808a4(menuLayout, 2, width, height);
#endif
        if (CountAbbeyVocations_ov003_0215570c(abbey) >= 9) {
            for (unsigned char i = 0; i < 12; i++) {
                for (int j = 0; j < 3; j++) {
                    int textId = i + data_ov003_0217f2ae[j];
                    short textX, textY;
                    GetMenuLayoutTextOffset_02080828(menuLayout, textId, &textX, &textY);
                    SetMenuLayoutTextOffset_02080854(menuLayout, textId, textX, (short)(textY - 1));
                }
            }
        }
#if defined(jpn)
            abbey->taskID_1d0_ = backgroundLoader->QueueLoadFile(data_ov003_0217e5b3, 0);
#else
        abbey->taskID_1d0_ = backgroundLoader->QueueLoadFileInGP2(data_ov003_0217fd68, data_ov003_0217fd7e, 0);
#endif
        abbey->step_1f9_ = abbey->step_1f9_ + 1;
    } else if (step == 7) {
        if (backgroundLoader->GetTaskStatus(abbey->taskID_1d0_)) {
            void* fileData;
            unsigned int fileSize;
            backgroundLoader->GetLoadedFileByID(abbey->taskID_1d0_, &fileData, &fileSize);
            if (fileData) {
                char* allocators = (char*)abbey->pAllocators_0_;
                _ZN13SafeAllocator5ResetEv(allocators + 0x50);
                ResetLayout_ov023_021e20c0(abbey->layout_114_);
                LoadLayout_ov023_021e20f0(abbey->layout_114_, allocators + 0x50, fileData, fileSize);
            }
            backgroundLoader->RemoveTask(abbey->taskID_1d0_);
            abbey->taskID_1d0_ = -1;
#if defined(jpn)
            abbey->taskID_1d0_ = backgroundLoader->QueueLoadFile(data_ov003_0217e5c9, 0);
#else
            abbey->taskID_1d0_ = backgroundLoader->QueueLoadFileInGP2(data_ov003_0217fd90, data_ov003_0217fdaa, 0);
#endif
            abbey->step_1f9_ = abbey->step_1f9_ + 1;
        }
    } else if (step == 8) {
        if (backgroundLoader->GetTaskStatus(abbey->taskID_1d0_)) {
            void* fileData;
            unsigned int fileSize;
            backgroundLoader->GetLoadedFileByID(abbey->taskID_1d0_, &fileData, &fileSize);
            if (fileData) {
                void* alloc = abbey->pAllocators_0_;
                ((StringList*)(abbey->vocationTexts_fc_))->Reset();
                ((StringList*)(abbey->vocationTexts_fc_))->LoadFromMemory((SafeAllocator*)(alloc), (const void*)(fileData), fileSize);
            }
            backgroundLoader->RemoveTask(abbey->taskID_1d0_);
            abbey->taskID_1d0_ = -1;
            abbey->step_1f9_ = abbey->step_1f9_ + 1;
        }
    } else if (step == 9) {
        char* messageWindow = (char*)GetMessageWindow_020421a0();
        if (*(int*)(messageWindow + Enum_ov003_021560e4_2456 + 8) == 3) {
            MenuLayout_0207f7f0* menuLayout = abbey->pMenuLayout_18_;
            menuLayout->pBGLayers_2c_ = abbey->pBGLayers_10_;
            menuLayout->bgLayerCount_38_ = 2;
            SetMenuLayoutWindowArray_0207f7f0(menuLayout, abbey->pWindows_14_, 3);
            menuLayout->windowBGIndex_3a_ = 1;
            ClearMenuLayoutBGScreenData_0207fcb8(menuLayout);
            FlushMenuLayoutBGScreenData_0207fd44(menuLayout);
            CopyMenuLayoutBGScreenDataToVRAM_0207fd88(menuLayout);
            volatile unsigned short* controlRegisters = (volatile unsigned short*)0x4000008;
            controlRegisters[0] = (controlRegisters[0] & ~3) | 2;
            controlRegisters[1] = controlRegisters[1] & ~3;
            controlRegisters[2] = (controlRegisters[2] & ~3) | 1;
            controlRegisters[3] = (controlRegisters[3] & ~3) | 3;
            *(volatile unsigned int*)0x4000000 = (*(volatile unsigned int*)0x4000000 & ~0x1f00) | 0x1700;
            abbey->state_1f8_ = 7;
            abbey->step_1f9_ = 0;
            if (abbey->menuFlags_1fc_ & 1) {
                GameState* gameState = GameState::GetInstance();
                if (abbey->hasCompanions_1fb_ == 0) {
                    abbey->memberIndex_1f7_ = GetProtagonistObjectIndex_020100a8(gameState);
                    abbey->step_1f9_ = 0;
                    if (IsAbbeyMemberCursed_ov003_02155f88(abbey, abbey->memberIndex_1f7_)) {
                        abbey->messageId_1ec_ = 8;
                        abbey->state_1f8_ = 7;
                        CloseMenuLayoutWindows_0207fe44(menuLayout);
                    } else {
                        abbey->menuFlags_1fc_ = abbey->menuFlags_1fc_ | 2;
                        abbey->messageId_1ec_ = 9;
                        abbey->state_1f8_ = 3;
                        abbey->step_1f9_ = 0;
                    }
                } else {
                    abbey->memberIndex_1f7_ = abbey->partyOrder_1f2_;
                    abbey->messageId_1ec_ = 6;
                    abbey->state_1f8_ = 2;
                    abbey->step_1f9_ = 2;
                }
            } else {
                char* flagManager = (char*)func_0205ec34();
                if (func_0206dfb0(flagManager, flagManager + 0x8c, 0x796)) {
                    abbey->messageId_1ec_ = 4;
                    abbey->state_1f8_ = 1;
                } else {
                    abbey->messageId_1ec_ = 2;
                    abbey->state_1f8_ = 2;
                }
            }
        }
    }
}
