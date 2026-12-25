#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "Combat/Main/BattleList.h"
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"
#include "World/Object3D.h"
#include "GameState/GameState.h"
#include "Resource/GameResources.h"
#include "Filesystem/FileIO.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_020de848 func_020e01c4
#endif

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif


#if defined(jpn)
#define data_ov003_0217f2e8 data_ov003_0217dfe8
#define data_ov003_0217f2ce data_ov003_0217dfce
extern char gProfileTitlePathFormat_ov003_jpn_0217e5f8;
#endif

struct Struct_ov003_021575dc_3 { unsigned char gender_0_0_ : 1; };

struct Struct_ov003_021575dc_6 {
    unsigned char unknown_0_[0x186];
    unsigned char revocationCounts_186_[0xd];
    unsigned char unknown_193_[0x49c - 0x193];
    Struct_ov003_021575dc_3 unknown_49c_;
#if defined(jpn)
    unsigned char unknown_49d_[0x8b8 - 0x49d];
#else
    unsigned char unknown_49d_[0x950 - 0x49d];
#endif
    int vocation_950_;
};

struct Struct_ov003_021575dc_7 : GameObject {
#if defined(jpn)
    unsigned char unknown_13c_[0x144 - 0x13c];
#else
    unsigned char unknown_13c_[0x150 - 0x13c];
#endif
    Struct_ov003_021575dc_6* pPartyMemberData_150_;
};

struct Struct_ov003_021575dc_5 {
#if defined(jpn)
    unsigned char unknown_0_[0x2a];
#else
    unsigned char unknown_0_[0x36];
#endif
    short cursorTextId_36_;
};

struct Struct_ov003_021575dc {
#if defined(jpn)
    unsigned char unknown_0_[0x15c];
#else
    unsigned char unknown_0_[0x244];
#endif
};

struct Struct_ov003_021575dc_4 {
    char* pAllocators_0_;
    unsigned char unknown_4_[4];
    void* pCursorTextId_8_;
    unsigned char unknown_c_[0x18 - 0xc];
    Struct_ov003_021575dc_5* pMenuLayout_18_;
    unsigned char unknown_1c_[0x80 - 0x1c];
    unsigned char keyRepeat_80_[0x90 - 0x80];
#if defined(jpn)
    unsigned char levelEntries_90_[0x174 - 0x90];
#else
    unsigned char levelEntries_90_[0x178 - 0x90];
#endif
    unsigned char itemTable_178_[0x1d0 - 0x178];
    int taskID_1d0_;
    unsigned char unknown_1d4_[0x1e2 - 0x1d4];
    short memberCursorTextId_1e2_;
    unsigned char unknown_1e4_[2];
    short windowId_1e6_;
    short currentTextId_1e8_;
    short yesNoCursorTextId_1ea_;
    short messageIds_1ec_[2];
    short itemId_1f0_;
    unsigned char partyOrder_1f2_[0x1f7 - 0x1f2];
    signed char memberIndex_1f7_;
    unsigned char state_1f8_;
    unsigned char step_1f9_;
    unsigned char unknown_1fa_[0x200 - 0x1fa];
    Struct_ov003_021575dc* pAccoladeEntries_200_;
    void* pAccoladeDisplay_204_;
    unsigned char unknown_208_[0x280 - 0x208];
    Object3D effect_280_;
    int isEffectVisible_32c_;
    unsigned char unknown_330_[0x338 - 0x330];
    unsigned char isChangeInProgress_338_;
};

extern "C" void* GetParty_02010828(GameState*);

extern "C" int GetMenuLayoutWindowFirstSelectableTextId_02080468(void* menuLayout, int windowId);
struct KeyRepeat_02081f20_2;
extern "C" void ResetKeyRepeat_0208203c(KeyRepeat_02081f20_2*);
struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*, int, int);
struct MenuLayout_0207fe44;
extern "C" void CloseMenuLayoutWindows_0207fe44(MenuLayout_0207fe44*);
extern "C" int func_ov003_02155ffc(void* arg0, int arg1);
extern "C" int IsAbbeyMemberCursed_ov003_02155f88(void* abbey, int memberIndex);
extern "C" void ResetAbbeyEffect_ov003_0215873c(void* abbey);
extern "C" void func_ov003_02158a50(unsigned char*);
struct MusicManager_02109bf4_2;
extern "C" void QueueJingle_0209c830(MusicManager_02109bf4_2*, int);
extern "C" int IsJinglePlaying_0209ca2c(void* manager);
extern "C" void SetFlag_0206df6c(void* flagManager, unsigned char* flags, int flagIndex, int isSet);
extern "C" void* InitItemTable_020de824(void* itemTable);
extern "C" void ResetItemContext_0207cbe8(char* itemContext);
extern "C" void DestroyItemContext_0207cc0c(char* itemContext);
extern "C" int func_ov023_021ed6cc(int arg0);
struct Struct_020a13c4;
extern "C" void ClearAccoladeTable_020a13c4(Struct_020a13c4*);
extern "C" void LoadAccoladeTable_020a13e4(void* table, void* allocator, int idFilter, unsigned short idFilterCount, unsigned char categoryMask);
struct Struct_020a1180;
extern "C" void ClearAccoladeEntry_020a1380(Struct_020a1180*);
extern "C" void func_ov003_021580a0(Struct_ov003_021575dc*);
struct AccoladeTable_020a15bc;
extern "C" void* FindAccolade_020a15bc(AccoladeTable_020a15bc*, int);
struct Struct_ov003_021575dc_2;
extern "C" void func_ov003_02158140(Struct_ov003_021575dc_2*, int);

extern "C" int GetProtagonistObjectIndex_020100a8(GameState*);
extern "C" int func_0206dfb0(int, unsigned char*, int);
extern "C" void func_020de848(void* arg0);
extern "C" ARM int LoadItemTableById_020de980(void* itemTable, void* allocator, void* fileData, int fileSize, int itemId);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void RestartMapDisplay_020dc2d0(int);
struct GameResources;
ARM int IsBrightnessTransitionActive(GameResources*);
extern "C" ARM void* ClearLevelEntries_0208247c(void* levelEntries);

extern "C" void __clear(void* arg0, int arg1);
extern "C" ARM int OpenMenuLayoutWindow_020813ec(void* menuLayout, int windowId);
extern "C" void AddItem_0207d300(void* itemContext, int itemId, int count, int isAliveRequired);
extern "C" void* func_0205ec34(void);
extern "C" void ReadLevelEntries_02082490(void* destination, void* scriptData, int scriptSize, int level, int experience);
extern "C" void func_ov003_02158334(void* arg0);
extern "C" int IsAbbeyConfirmPressed_ov003_021550dc(void* abbey);
extern "C" int IsAbbeyCancelPressed_ov003_02155208(void* abbey);
extern "C" int func_ov003_02155fc0(void* arg0, int arg1);
extern "C" void func_ov003_02155580(void* arg0, int arg1);
extern "C" int UpdateAbbeyYesNoChoice_ov003_02155618(void* abbey);
extern "C" void ApplyAbbeyRevocation_ov003_02155e38(void* abbeyAddress);
extern "C" void func_ov003_021580d8(void* arg0, void* arg1);
extern "C" int UpdateAbbeyEffectLoad_ov003_02158754(void* abbey);
extern "C" int AwardAccolades_ov023_021ed724(void* table, void* accoladeIds, int idCount);
extern "C" void InitAccoladeDisplay_ov023_021eb138(void* display, int kind);
extern "C" void AllocateAccoladeDisplayBuffers_ov023_021eb080(void* display, void* allocator);
extern "C" void SetAccoladeDisplayEntries_ov023_021eb564(void* display, void* entries, int entryCount);
extern "C" void UpdateAccoladeDisplay_ov023_021eb43c(void* display);
extern "C" void DestroyAccoladeDisplay_ov023_021eb26c(void* display);

extern char gSoundEffectManager_02108760;
extern char gVocationLevelDataPathFormat_ov003_0217fdbb;
extern const char* gItemDataPath_020f2a38;
extern const char* data_020f2a30;
extern short data_ov003_0217f2e8[];
extern char gMusicManager_02109bf4;
extern short data_ov003_0217f2ce[];
extern char gProfileTitlePathFormat_ov003_0217fdd0;
extern char gProfileTitleFileNameFormat_ov003_0217fde7;

// USA: UpdateAbbeyRevocation_ov003_021575dc
extern "C" ARM void UpdateAbbeyRevocation_ov003_021575dc(void* abbey) {
    Struct_ov003_021575dc_4* abbeyView = (Struct_ov003_021575dc_4*)abbey;
    GameState* gameState = GameState::GetInstance();
    void* party = GetParty_02010828(gameState);
    unsigned char step = abbeyView->step_1f9_;
    void* allocators;
    short* messageIds = abbeyView->messageIds_1ec_;
    Struct_ov003_021575dc_5* menuLayout = abbeyView->pMenuLayout_18_;

    if (step == 0) {
        abbeyView->windowId_1e6_ = 3;
        unsigned char memberCount = *(unsigned char*)((char*)party + 0xf7c);
        switch (memberCount) {
        case 3: abbeyView->windowId_1e6_ = 4; break;
        case 4: abbeyView->windowId_1e6_ = 5; break;
        }
        if (abbeyView->memberCursorTextId_1e2_ < 0) {
            short firstTextId = (short)GetMenuLayoutWindowFirstSelectableTextId_02080468(menuLayout, abbeyView->windowId_1e6_);
            abbeyView->memberCursorTextId_1e2_ = firstTextId;
            abbeyView->currentTextId_1e8_ = abbeyView->memberCursorTextId_1e2_;
        }
        menuLayout->cursorTextId_36_ = abbeyView->memberCursorTextId_1e2_;
        func_ov003_02158334(abbey);
        ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)abbeyView->keyRepeat_80_);
        abbeyView->pCursorTextId_8_ = 0;
        abbeyView->step_1f9_ = abbeyView->step_1f9_ + 1;
    } else if (step == 1) {
        abbeyView->pCursorTextId_8_ = &abbeyView->memberCursorTextId_1e2_;
        if (IsAbbeyConfirmPressed_ov003_021550dc(abbey) != 0) {
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 1, 0);
            ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)abbeyView->keyRepeat_80_);
            abbeyView->pCursorTextId_8_ = 0;
            int firstTextId = GetMenuLayoutWindowFirstSelectableTextId_02080468(menuLayout, abbeyView->windowId_1e6_);
            short row = abbeyView->memberCursorTextId_1e2_ - firstTextId;
            unsigned char memberIndex = abbeyView->partyOrder_1f2_[row];
            abbeyView->memberIndex_1f7_ = memberIndex;
            abbeyView->step_1f9_ = abbeyView->step_1f9_ + 1;
            CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44*)menuLayout);
        } else if (IsAbbeyCancelPressed_ov003_02155208(abbey) != 0) {
            abbeyView->pCursorTextId_8_ = 0;
            messageIds[0] = 7;
            abbeyView->state_1f8_ = 7;
            CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44*)menuLayout);
        }
    } else if (step == 2) {
        signed char memberIndex = abbeyView->memberIndex_1f7_;
        if (func_ov003_02155ffc(abbey, memberIndex) != 0) {
            messageIds[0] = 0x10;
            abbeyView->state_1f8_ = 7;
            return;
        }
        messageIds[0] = 0x11;
        memberIndex = abbeyView->memberIndex_1f7_;
        if (func_ov003_02155fc0(abbey, memberIndex) != 0) {
            messageIds[1] = 0x41;
            abbeyView->state_1f8_ = 7;
            CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44*)menuLayout);
            return;
        }
        memberIndex = abbeyView->memberIndex_1f7_;
        if (IsAbbeyMemberCursed_ov003_02155f88(abbey, memberIndex) != 0) {
            messageIds[1] = 0x12;
            abbeyView->state_1f8_ = 7;
            CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44*)menuLayout);
            return;
        }
        messageIds[1] = 0x13;
        abbeyView->step_1f9_ = abbeyView->step_1f9_ + 1;
    } else if (step == 3) {
        func_ov003_02155580(abbey, 1);
        abbeyView->currentTextId_1e8_ = abbeyView->yesNoCursorTextId_1ea_ = 7;
        abbeyView->pMenuLayout_18_->cursorTextId_36_ = abbeyView->yesNoCursorTextId_1ea_;
        OpenMenuLayoutWindow_020813ec(abbeyView->pMenuLayout_18_, abbeyView->windowId_1e6_);
        abbeyView->step_1f9_ = abbeyView->step_1f9_ + 1;
    } else if (step == 4) {
        int answer = UpdateAbbeyYesNoChoice_ov003_02155618(abbey);
        if (answer == -1) goto state4_neg1;
        if (answer != 1) goto state4_done;
        messageIds[0] = 0x15;
        abbeyView->step_1f9_ = abbeyView->step_1f9_ + 1;
        goto state4_done;
    state4_neg1:
        messageIds[0] = 0x14;
        abbeyView->state_1f8_ = 7;
    state4_done:;
    } else if (step == 5) {
        BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
        signed char idx = abbeyView->memberIndex_1f7_;
        int vocation = 0;
        Struct_ov003_021575dc_7* partyMember = (Struct_ov003_021575dc_7*)gameState->GetPartyMemberByIndex(idx);
        if (partyMember != 0) {
            Struct_ov003_021575dc_6* partyMemberData = partyMember->pPartyMemberData_150_;
            vocation = partyMemberData->vocation_950_;
        }
        char filename[0x18];
        __clear(filename, 0x18);
        sprintf(filename, &gVocationLevelDataPathFormat_ov003_0217fdbb, vocation);
        abbeyView->taskID_1d0_ = backgroundLoader->QueueLoadFile(filename, (SafeAllocator*)0);
        abbeyView->step_1f9_ = abbeyView->step_1f9_ + 1;
    } else if (step == 6) {
        BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
        if (backgroundLoader->GetTaskStatus(abbeyView->taskID_1d0_) != 0) {
            void* scriptData; unsigned int scriptSize;
            backgroundLoader->GetLoadedFileByID(abbeyView->taskID_1d0_, &scriptData, &scriptSize);
            ClearLevelEntries_0208247c(abbeyView->levelEntries_90_);
            if (scriptData != 0) {
                ReadLevelEntries_02082490(abbeyView->levelEntries_90_, scriptData, scriptSize, 1, 0);
            }
            backgroundLoader->RemoveTask(abbeyView->taskID_1d0_);
            abbeyView->taskID_1d0_ = -1;
            abbeyView->step_1f9_ = abbeyView->step_1f9_ + 1;
        }
    } else if (step == 7) {
        BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
#if defined(jpn)
        abbeyView->taskID_1d0_ = backgroundLoader->QueueLoadGP1(gItemDataPath_020f2a38, (SafeAllocator*)0);
#else
        abbeyView->taskID_1d0_ = backgroundLoader->QueueLoadFileInGP2(gItemDataPath_020f2a38, data_020f2a30, (SafeAllocator*)0);
#endif
        abbeyView->step_1f9_ = abbeyView->step_1f9_ + 1;
    } else if (step == 8) {
        BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
        if (backgroundLoader->GetTaskStatus(abbeyView->taskID_1d0_) != 0) {
            void* fileData; unsigned int fileSize;
            backgroundLoader->GetLoadedFileByID(abbeyView->taskID_1d0_, &fileData, &fileSize);
            ((SafeAllocator*)(abbeyView->pAllocators_0_ + 0x78))->Reset();
            abbeyView->itemId_1f0_ = -1;
            signed char idx = abbeyView->memberIndex_1f7_;
            Struct_ov003_021575dc_7* partyMember = (Struct_ov003_021575dc_7*)gameState->GetPartyMemberByIndex(idx);
            if (partyMember != 0) {
                Struct_ov003_021575dc_6* partyMemberData = partyMember->pPartyMemberData_150_;
                int vocation = partyMemberData->vocation_950_;
                abbeyView->itemId_1f0_ = data_ov003_0217f2e8[vocation];
            }
            backgroundLoader->RemoveTask(abbeyView->taskID_1d0_);
            abbeyView->taskID_1d0_ = -1;
            short itemId = abbeyView->itemId_1f0_;
            func_020de848(abbeyView->itemTable_178_);
            LoadItemTableById_020de980(abbeyView->itemTable_178_, abbeyView->pAllocators_0_ + 0x78, fileData, fileSize, itemId);
            abbeyView->isChangeInProgress_338_ = 1;
            ResetAbbeyEffect_ov003_0215873c(abbey);
            abbeyView->step_1f9_ = 0x32;
        }
    } else if (step == 9) {
        ResetMessageWindow_02043204((char*)GetMessageWindow_020421a0());
        func_ov003_02158a50((unsigned char*)abbey);
        QueueJingle_0209c830((MusicManager_02109bf4_2*)&gMusicManager_02109bf4, 0x34);
        abbeyView->step_1f9_ = abbeyView->step_1f9_ + 1;
    } else if (step == 0xa) {
        if (IsJinglePlaying_0209ca2c(&gMusicManager_02109bf4) != 0) {
            goto tail;
        }
        if (abbeyView->effect_280_.HasAnimationStopped() == 0) {
            goto tail;
        }
        abbeyView->isEffectVisible_32c_ = 0;
        ApplyAbbeyRevocation_ov003_02155e38(abbey);
        signed char idx = abbeyView->memberIndex_1f7_;
        Struct_ov003_021575dc_7* partyMember = (Struct_ov003_021575dc_7*)gameState->GetPartyMemberByIndex(idx);
        int vocation = -1;
        if (partyMember != 0) {
            Struct_ov003_021575dc_6* partyMemberData = partyMember->pPartyMemberData_150_;
            vocation = partyMemberData->vocation_950_;
        }
        if (vocation > 0) {
            void* flagManager = func_0205ec34();
            if (func_0206dfb0((int)flagManager, (unsigned char*)flagManager + 0x8c, vocation + 0x8b + 0x1100) == 0) {
                SetFlag_0206df6c(flagManager, (unsigned char*)flagManager + 0x8c, vocation + 0x8b + 0x1100, 1);
                messageIds[0] = 0x16;
                messageIds[1] = 0x17;
                abbeyView->step_1f9_ = abbeyView->step_1f9_ + 1;

                char itemContext[0x38];
                ((SafeAllocator*)itemContext)->ResetAllocatorPointer();
                InitItemTable_020de824(itemContext + 0x14);
                ResetItemContext_0207cbe8(itemContext);
                ResetItemContext_0207cbe8(itemContext);
                *(void**)(itemContext + 0x2c) = abbeyView->itemTable_178_;
                AddItem_0207d300(itemContext, abbeyView->itemId_1f0_, 1, 0);
                DestroyItemContext_0207cc0c(itemContext);
                return;
            }
        }
        abbeyView->step_1f9_ = 0x64;
    } else if (step == 0xb) {
#if defined(jpn)
        abbeyView->isChangeInProgress_338_ = 0;
#endif
        messageIds[0] = 0x18;
        messageIds[1] = 0x19;
        abbeyView->state_1f8_ = 7;
    } else if (step == 0x64) {
        short idFilter[12];
        __clear(idFilter, 0x18);
        unsigned short idFilterCount = 0;
        int index = GetProtagonistObjectIndex_020100a8(gameState);
        Struct_ov003_021575dc_7* protagonist = (Struct_ov003_021575dc_7*)GetPartyMemberBaseByIndex_0200ff1c(gameState, index);
        for (int i = 1; i < 13; i++) {
            Struct_ov003_021575dc_6* protagonistData = protagonist->pPartyMemberData_150_;
            if (protagonistData->revocationCounts_186_[(unsigned char)i] >= 0xa) {
                short accoladeId = data_ov003_0217f2ce[i];
                if (func_ov023_021ed6cc(accoladeId) == 0) {
                    idFilter[idFilterCount] = accoladeId;
                    idFilterCount++;
                }
            }
        }
        if (idFilterCount == 0) goto emptyResult0x64;
        {
            allocators = abbeyView->pAllocators_0_;
            ((SafeAllocator*)((char*)allocators + 0x64))->Reset();
            char table[0x14];
            ClearAccoladeTable_020a13c4((Struct_020a13c4*)table);
            LoadAccoladeTable_020a13e4(table, (char*)allocators + 0x64, (int)idFilter, idFilterCount, 8);

            Struct_ov003_021575dc entries[12];
            Struct_ov003_021575dc* entry = entries;
            do {
                ClearAccoladeEntry_020a1380((Struct_020a1180*)entry);
                func_ov003_021580a0(entry);
                entry++;
            } while (entry < entries + 12);

            short accoladeIds[12];
            __clear(accoladeIds, 0x18);
            int idCount = 0;
            for (int i = 0; i < idFilterCount; i++) {
                short accoladeId = idFilter[i];
                void* accolade = FindAccolade_020a15bc((AccoladeTable_020a15bc*)table, accoladeId);
                if (accolade != 0) {
                    func_ov003_021580a0(&entries[idCount]);
                    func_ov003_021580d8(&entries[idCount], accolade);
                    char buffer[0x38];
                    __clear(buffer, 0x38);
#if defined(jpn)
                    GetStringFromNAT(buffer, &gProfileTitlePathFormat_ov003_jpn_0217e5f8, idFilter[i], protagonist->pPartyMemberData_150_->unknown_49c_.gender_0_0_, true);
#else
                    BackgroundLoader::AddLockGlobal();
                    unsigned int natLength = 0;
                    char gp2Path[0x40];
                    __clear(gp2Path, 0x40);
                    char innerFilePath[0x20];
                    __clear(innerFilePath, 0x20);
                    int gender = protagonist->pPartyMemberData_150_->unknown_49c_.gender_0_0_;
                    sprintf(gp2Path, &gProfileTitlePathFormat_ov003_0217fdd0, gender);
                    int innerFileGender = protagonist->pPartyMemberData_150_->unknown_49c_.gender_0_0_;
                    sprintf(innerFilePath, &gProfileTitleFileNameFormat_ov003_0217fde7, innerFileGender);
                    void* nat = ExtractFileFromGP2((const char*)(gp2Path), (const char*)(innerFilePath), (unsigned int*)(&natLength));
                    if (nat != 0) {
                        GetStringFromNAT((char*)(buffer), (void*)(nat), natLength, idFilter[i]);
                    }
                    BackgroundLoader::RemoveLockGlobal();
#endif
                    func_ov003_02158140((Struct_ov003_021575dc_2*)&entries[idCount], (int)buffer);
                    accoladeIds[idCount++] = idFilter[i];
                }
            }
            if (idCount <= 0) goto emptyResult0x64;
            {
                int resultFlags = AwardAccolades_ov023_021ed724(table, accoladeIds, idCount);
                ((SafeAllocator*)((char*)allocators + 0x64))->Reset();
                abbeyView->pAccoladeEntries_200_ = (Struct_ov003_021575dc*)((SafeAllocator*)((char*)allocators + 0x64))->Allocate(idCount * sizeof(Struct_ov003_021575dc));
                for (int i = 0; i < idCount; i++) {
                    Struct_ov003_021575dc* sourceEntry = &entries[i];
                    Struct_ov003_021575dc* displayEntry = &abbeyView->pAccoladeEntries_200_[i];
                    func_ov003_021580a0(displayEntry);
                    func_ov003_021580d8(displayEntry, sourceEntry);
                    func_ov003_02158140((Struct_ov003_021575dc_2*)displayEntry, (int)((char*)sourceEntry + 0xc));
                }
                void* display = ((SafeAllocator*)((char*)allocators + 0x64))->Allocate(1100);
                abbeyView->pAccoladeDisplay_204_ = display;
                InitAccoladeDisplay_ov023_021eb138(display, 6);
                AllocateAccoladeDisplayBuffers_ov023_021eb080(abbeyView->pAccoladeDisplay_204_, (char*)allocators + 0x64);
                SetAccoladeDisplayEntries_ov023_021eb564(abbeyView->pAccoladeDisplay_204_, abbeyView->pAccoladeEntries_200_, idFilterCount);
                char* awardDisplayBytes = (char*)abbeyView->pAccoladeDisplay_204_;
                if (resultFlags & 1) {
                    *(unsigned short*)(awardDisplayBytes + 0x438) |= 0x400;
                } else {
                    *(unsigned short*)(awardDisplayBytes + 0x438) &= ~0x400;
                }
                char* displayBytes = (char*)abbeyView->pAccoladeDisplay_204_;
                unsigned short* flags;
                displayBytes += 0x400;
                flags = (unsigned short*)(displayBytes + 0x38);
                *flags = *flags | 0x10;
                abbeyView->step_1f9_ = abbeyView->step_1f9_ + 1;
                return;
            }
        }
        goto stateEnd;
    emptyResult0x64:
        abbeyView->isChangeInProgress_338_ = 0;
        messageIds[0] = 0x16;
        messageIds[1] = 0x19;
        abbeyView->state_1f8_ = 7;
    stateEnd:;
    } else if (step == 0x65) {
        if (abbeyView->pAccoladeDisplay_204_ != 0) {
            UpdateAccoladeDisplay_ov023_021eb43c(abbeyView->pAccoladeDisplay_204_);
            if (*(unsigned short*)((char*)abbeyView->pAccoladeDisplay_204_ + 0x438) & 4) {
                DestroyAccoladeDisplay_ov023_021eb26c(abbeyView->pAccoladeDisplay_204_);
                ((SafeAllocator*)(abbeyView->pAllocators_0_ + 0x64))->Reset();
                abbeyView->pAccoladeEntries_200_ = 0;
                abbeyView->pAccoladeDisplay_204_ = 0;
                abbeyView->step_1f9_ = abbeyView->step_1f9_ + 1;
            }
        }
    } else if (step == 0x66) {
        FontLoader_0208cb08* loader = GetFontLoader_02094a00();
        ClearLoadedFontSets_02094b40(loader);
        RequestFontLoad_02094b34(loader, 0x66, 501, 0, 0);
        abbeyView->step_1f9_ = abbeyView->step_1f9_ + 1;
    } else if (step == 0x67) {
        if (UpdateFontLoad_02094b4c(GetFontLoader_02094a00()) != 0) {
            RestartMapDisplay_020dc2d0(0);
            abbeyView->step_1f9_ = abbeyView->step_1f9_ + 1;
        }
    } else if (step == 0x68) {
        GameResources* resources = GetGameResources();
        if (IsBrightnessTransitionActive(resources) != 0) {
            return;
        }
        abbeyView->isChangeInProgress_338_ = 0;
        messageIds[0] = 0x16;
        messageIds[1] = 0x19;
        abbeyView->state_1f8_ = 7;
    }

tail:
    if (abbeyView->step_1f9_ == 0x32) {
        if (UpdateAbbeyEffectLoad_ov003_02158754(abbey) != 0) {
            abbeyView->step_1f9_ = 9;
        }
    }
}
