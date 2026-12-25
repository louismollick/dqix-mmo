#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "Combat/Main/CopyRecord0200fbb4.h"
#include "GameState/GameState.h"

#if defined(jpn)
extern "C" char data_ov017_021d7c0c[];
extern "C" void func_0205dfa8(void* arg0);
enum { Enum_ov017_021a86d0_5120 = 0x1000, Enum_ov017_021a86d0_736 = 0x230, Enum_ov017_021a86d0_14076 = 0x34ec, Enum_ov017_021a86d0_14092 = 0x34fc, Enum_ov017_021a86d0_14132 = 0x3524, Enum_ov017_021a86d0_612 = 0x1f4, Enum_ov017_021a86d0_607 = 0x1ef, Enum_ov017_021a86d0_2456 = 0x868, Enum_ov017_021a86d0_2464 = 0x870, Enum_ov017_021a86d0_2324 = 0x7e4, Enum_ov017_021a86d0_2328 = 0x7e8, Enum_ov017_021a86d0_2326 = 0x7e6, Enum_ov017_021a86d0_6574 = 0x17de, Enum_ov017_021a86d0_10164 = 0x27f4, Enum_ov017_021a86d0_10271 = 0x285f };
#else
enum { Enum_ov017_021a86d0_5120 = 0x1400, Enum_ov017_021a86d0_736 = 0x2e0, Enum_ov017_021a86d0_14076 = 0x36fc, Enum_ov017_021a86d0_14092 = 0x370c, Enum_ov017_021a86d0_14132 = 0x3734, Enum_ov017_021a86d0_612 = 0x264, Enum_ov017_021a86d0_607 = 0x25f, Enum_ov017_021a86d0_2456 = 0x998, Enum_ov017_021a86d0_2464 = 0x9a0, Enum_ov017_021a86d0_2324 = 0x914, Enum_ov017_021a86d0_2328 = 0x918, Enum_ov017_021a86d0_2326 = 0x916, Enum_ov017_021a86d0_6574 = 0x19ae, Enum_ov017_021a86d0_10164 = 0x27b4, Enum_ov017_021a86d0_10271 = 0x281f };
#endif

struct Struct_ov017_021a86d0_2 {
    char unknown_0_[0x4];
    unsigned char unknown_4_[0x1c];
    unsigned char touchMenuCursor_20_[0x50];
    unsigned char keyMenuCursor_70_[0x40];
    unsigned char isTouchMenuCursorEnabled_b0_;
    unsigned char isKeyMenuCursorEnabled_b1_;
    char unknown_b2_[2];
    short x_b4_;
    short y_b6_;
    short width_b8_;
    short height_ba_;
    char unknown_bc_[Enum_ov017_021a86d0_607 - 0xe8];
    unsigned char isVisible_233_;
    unsigned char isEnabled_234_;
    char unknown_235_[3];
};

struct Struct_ov017_021a86d0 {
    char unknown_0_;
    unsigned char isFinished_1_;
    char unknown_2_[6];
    int step_8_;
    int currentStopId_c_;
    int selectedStopId_10_;
    int isSterling_14_;
    unsigned char stopIds_18_[5];
    char unknown_1d_[3];
    int stopCount_20_;
    int savedMainScreenLayers_24_;
    int loadTaskId_28_;
    unsigned char choiceList_2c_[Enum_ov017_021a86d0_612 - 0x2c];
    unsigned char allocator_264_[0x14];
    unsigned char stringList_278_[0x10];
};

extern "C" char* GetMessageWindow_020421a0(void);
extern "C" char* GetZone3D_02012fe4(void);
extern "C" void UpdateChoiceList_0205c904(unsigned char* choiceList, int ticks);
extern "C" void* GetTimedMessageQueue_020d7a50(void);
struct TimedMessageQueue_020d7aa0_2;
extern "C" void ClearTimedMessageQueue_020d7aa0(TimedMessageQueue_020d7aa0_2*);
struct Struct_02018300_3;
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3*, int);
extern "C" void ColorEffect_ConfigureAlphaBlend(void* reg, int plane1, int plane2, int ev1, int ev2);
extern "C" void* GetNPCManager_0203cf4c(void);
extern "C" void* FindNPCById_0203df78(void* npcManager, int id);
extern "C" Vector3fix GetNPCPosition_020406f8(void* outPosition);
extern "C" int fix32_Atan2(int arg0, int arg1);
#include "Combat/EntryGetterTypes.h"
#include "Filesystem/BackgroundLoader.h"
#include "Input/Input.h"
#include "Resource/Brightness.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

struct AllocatorUnion;
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion*, unsigned int);
struct Struct_02046574_2;
extern "C" void SetMessageString_02046574(Struct_02046574_2*, int, char*);
struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*, int, int);
extern "C" void func_ov017_021a933c(void* arg0, int arg1);
extern "C" void InitChoiceList_0205c790(char*);
struct MenuCursor_0205ba68;
extern "C" void SetMenuCursorGrid_0205ba68(MenuCursor_0205ba68*, int, int, int);
struct MenuCursor_0205bacc;
extern "C" void SetMenuCursorItemCount_0205bacc(MenuCursor_0205bacc*, int);
struct Struct_0201099c_3;
extern "C" void AddChoiceListEntry_0205cb74(char*, int);
extern "C" void func_0205cc50(void* arg0, int arg1, int arg2);
struct MenuCursor_0205bcdc;
extern "C" void SetTouchMenuCursorIndex_0205bcdc(MenuCursor_0205bcdc*, int);
extern "C" void SetMenuCursorIndex_0205bb04(void* cursor, int index);
struct Struct_0205c77c;
extern "C" void func_0205c77c(Struct_0205c77c*, int);
extern "C" void OpenChoiceList_0205cd28(unsigned char* choiceList);
struct SpriteAnimationList_0205a330;
extern "C" int GetChoiceListEntryTouchedAgain_0205cecc(void* choiceList);
extern "C" int GetChoiceListCursorIndex_0205cb64(void* choiceList);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void func_0205ce50(unsigned char* arg0);
extern "C" int GetMessageChoice_020457e0(char* window);
extern "C" unsigned char* func_0205ec34(void);
extern "C" unsigned char* GetZoneEntry_0200fd0c(GameState*);
extern "C" void VectorizedMemset(void* arg0, int arg1, unsigned int arg2);
extern "C" void DisableInputForDuration_020e1154(void* durationMs);
extern "C" void SetStarflightStop_ov017_021d1c2c(unsigned char, unsigned short);
extern "C" void SendStarflightDestination_ov017_021d1dc0(unsigned short, int, int*, int, int);
extern "C" void ResetZoneLoadTask_ov017_0219e310(unsigned char* task, int isFullReset);
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
extern "C" void AppendToQueue_020469b4(Queue_0201bdac_2*, QueueNode_0201bdac*);
extern "C" void QueueArrivalEffectTask_ov017_021a65c4(void* gameResources, unsigned char arrivalKind, int isBattleManagerKept);
extern "C" void ResetEventTask_ov017_021baedc(unsigned char* node, int isRestart);
extern "C" int GetStoryChapter_0201079c(char*);
extern "C" int GetStoryStep_020107d0(char*);
extern "C" int GetStorySubStep_02010804(char*);
extern "C" int func_0206dfb0(int, unsigned char*, int);
extern "C" int func_ov017_021a01b4(char* arg0, int arg1);
extern "C" void func_ov017_021bbbf8(void*, unsigned short);
extern "C" void EnablePlayerControl_020397c0(void* object);
extern "C" void func_ov017_021a92a0(Struct_ov017_021a86d0* arg0);

extern char data_ov017_021d77f0[];
extern char data_ov017_021d780a[];
extern char gMainHeap_02114e20[];
extern char gSoundEffectManager_02108760[];

static inline unsigned int inline_ov017_021a86d0(void) {
    return (*(volatile unsigned int*)0x4000000 & 0x1f00) >> 8;
}

static inline void inline_ov017_021a86d0_2(unsigned int arg0) {
    *(volatile unsigned int*)0x4000000 = (*(volatile unsigned int*)0x4000000 & ~0x1f00) | (arg0 << 8);
}

// USA: UpdateStarflightStopMenuTask_ov017_021a86d0
extern "C" ARM void UpdateStarflightStopMenuTask_ov017_021a86d0(Struct_ov017_021a86d0* task, void* queue) {
    GameState* gameState = GameState::GetInstance();
    char* messageWindow = GetMessageWindow_020421a0();
    char* zone3D = GetZone3D_02012fe4();
    Struct_ov017_021a86d0_2* choiceList = (Struct_ov017_021a86d0_2*)task->choiceList_2c_;
    UpdateChoiceList_0205c904(task->choiceList_2c_, gameState->GetTickCount());

    if (task->step_8_ == 0) {
        ClearTimedMessageQueue_020d7aa0((TimedMessageQueue_020d7aa0_2*)GetTimedMessageQueue_020d7a50());
        task->savedMainScreenLayers_24_ = inline_ov017_021a86d0();
        inline_ov017_021a86d0_2(0x11);
        DisablePlayerControl_020397cc((Struct_02018300_3*)gameState->GetProtagonist(), 1);
        SetFlags04(GetGameResources(), 0x40);
        ColorEffect_ConfigureAlphaBlend((void*)0x4000050, 0x10, 1, 0x1f, 0);
        void* npcManager = GetNPCManager_0203cf4c();
        void* npc = NULL;
        if (task->isSterling_14_ == 0) {
            npc = FindNPCById_0203df78(npcManager, 2);
        } else if (task->isSterling_14_ == 1) {
            npc = FindNPCById_0203df78(npcManager, 0xcb);
        }
        if (npc != NULL) {
            GameObject* currentLeader = gameState->GetUnknownGameObject();
            Vector3fix npcPosition = GetNPCPosition_020406f8(npc);
            Vector3fix directionToLeader;
            Vector3fix_Subtract(&currentLeader->obj3D_.position_, &npcPosition, &directionToLeader);
            Vector3fix_Normalize(&directionToLeader, &directionToLeader);
            int angle = fix32_Atan2(directionToLeader.x, directionToLeader.z);
            if (angle < 0) {
                angle += 0x6488;
            }
            SetNPCFacing_02040af0((NPC_0203dce4*)npc, angle);
        }
        FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
        RequestSingleFontLoad_02094b30(fontLoader, 0x205, 0);
        if (UpdateFontLoad_02094b4c(fontLoader)) {
#if defined(jpn)
            task->loadTaskId_28_ = ((BackgroundLoader*)BackgroundLoader::GetInstance())->QueueLoadFile(data_ov017_021d7c0c, (SafeAllocator*)NULL);
#else
            task->loadTaskId_28_ = BackgroundLoader::GetInstance()->QueueLoadFileInGP2(data_ov017_021d77f0, data_ov017_021d780a, NULL);
#endif
            ((SafeAllocator*)task->allocator_264_)->CreateTypeA(AllocateRoundedSize_02012d88((AllocatorUnion*)gMainHeap_02114e20, Enum_ov017_021a86d0_5120), Enum_ov017_021a86d0_5120);
            task->step_8_ = 1;
        }
    } else if (task->step_8_ == 1) {
        void* backgroundLoader = BackgroundLoader::GetInstance();
        if (((BackgroundLoader*)backgroundLoader)->GetTaskStatus(task->loadTaskId_28_)) {
            void* fileData;
            unsigned int fileSize;
            ((BackgroundLoader*)backgroundLoader)->GetLoadedFileByID(task->loadTaskId_28_, &fileData, &fileSize);
            ((SafeAllocator*)task->allocator_264_)->Reset();
            ((StringList*)(task->stringList_278_))->LoadFromMemory((SafeAllocator*)(task->allocator_264_), (const void*)(fileData), fileSize);
            ((BackgroundLoader*)backgroundLoader)->RemoveTask(task->loadTaskId_28_);
            task->loadTaskId_28_ = -1;
            SetMessageString_02046574((Struct_02046574_2*)messageWindow, 0, *(char**)((char*)gameState->GetProtagonist() + 0x134));
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
            func_ov017_021a933c(task, 0x64);
            *(int*)(messageWindow + Enum_ov017_021a86d0_2456) = 1;
            task->step_8_ = 2;
        }
    } else if (task->step_8_ == 2) {
        if (*(int*)(messageWindow + Enum_ov017_021a86d0_2464) == 3) {
            task->stopCount_20_ = 0;
            for (int i = 0; i < 5; i++) {
                if (task->stopIds_18_[i]) {
                    task->stopCount_20_++;
                }
            }
            InitChoiceList_0205c790((char*)task->choiceList_2c_);
            choiceList->isKeyMenuCursorEnabled_b1_ = 1;
            choiceList->isTouchMenuCursorEnabled_b0_ = 1;
            int stopCount = task->stopCount_20_;
            SetMenuCursorGrid_0205ba68((MenuCursor_0205ba68*)choiceList->touchMenuCursor_20_, 1, stopCount + 1, 0);
            SetMenuCursorGrid_0205ba68((MenuCursor_0205ba68*)choiceList->keyMenuCursor_70_, 1, stopCount + 1, 0);
            SetMenuCursorItemCount_0205bacc((MenuCursor_0205bacc*)choiceList->touchMenuCursor_20_, stopCount + 1);
            SetMenuCursorItemCount_0205bacc((MenuCursor_0205bacc*)choiceList->keyMenuCursor_70_, stopCount + 1);
            int xOffset = 0;
            for (int i = 0; i < task->stopCount_20_; i++) {
                if (task->stopIds_18_[i] == 4) {
                    xOffset = 0xc;
                }
                AddChoiceListEntry_0205cb74((char*)task->choiceList_2c_, (int)(((void*)((StringList*)((Struct_0201099c_3*)task->stringList_278_))->GetString(task->stopIds_18_[i]))));
            }
            AddChoiceListEntry_0205cb74((char*)task->choiceList_2c_, (int)(((void*)((StringList*)((Struct_0201099c_3*)task->stringList_278_))->GetString(6))));
            int layoutStopCount = task->stopCount_20_;
            int listY = 0x60 - (layoutStopCount + 1) * 0xe;
            if (layoutStopCount == 2) {
                listY = 0x38;
            }
            if (layoutStopCount == 4) {
                listY = 0x18;
            }
            choiceList->x_b4_ = 0x9e - xOffset;
            choiceList->y_b6_ = listY;
#if defined(jpn)
            func_0205dfa8(task->choiceList_2c_);
#else
            func_0205cc50(task->choiceList_2c_, 0, -4);
#endif
            short windowX = *(short*)(messageWindow + Enum_ov017_021a86d0_2324);
            short windowWidth = *(short*)(messageWindow + Enum_ov017_021a86d0_2328);
            short windowY = *(short*)(messageWindow + Enum_ov017_021a86d0_2326);
            short listWidth = choiceList->width_b8_;
            short listHeight = choiceList->height_ba_;
            choiceList->x_b4_ = windowX + windowWidth - listWidth;
            choiceList->y_b6_ = windowY - listHeight;
#if defined(jpn)
            func_0205dfa8(task->choiceList_2c_);
#else
            func_0205cc50(task->choiceList_2c_, 0, -4);
#endif
            SetTouchMenuCursorIndex_0205bcdc((MenuCursor_0205bcdc*)choiceList->touchMenuCursor_20_, 0);
            SetMenuCursorIndex_0205bb04(choiceList->keyMenuCursor_70_, 0);
            choiceList->isEnabled_234_ = 1;
            func_0205c77c((Struct_0205c77c*)choiceList->unknown_4_, 1);
            choiceList->isVisible_233_ = 1;
            choiceList->isEnabled_234_ = 1;
            func_0205c77c((Struct_0205c77c*)choiceList->unknown_4_, 1);
            OpenChoiceList_0205cd28(task->choiceList_2c_);
            task->step_8_ = 3;
        }
    } else if (task->step_8_ == 3) {
        void* spriteList = *(void**)(messageWindow + Enum_ov017_021a86d0_736);
        ((OBJSpriteSet::List*)((SpriteAnimationList_0205a330*)spriteList))->UpdateAll(gameState->GetTickCount());
        messageWindow[Enum_ov017_021a86d0_6574] = 0;
        int choice = GetChoiceListEntryTouchedAgain_0205cecc(task->choiceList_2c_);
        if (g_keyManager.TestKeysPressed(1)) {
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
            choice = GetChoiceListCursorIndex_0205cb64(task->choiceList_2c_);
        } else if (g_keyManager.TestKeysPressed(2)) {
            choice = -2;
        }
        if (task->stopCount_20_ > choice && choice >= 0) {
            task->selectedStopId_10_ = task->stopIds_18_[choice];
            task->step_8_ = 5;
        } else if (choice != -1) {
            task->step_8_ = 4;
        }
    } else if (task->step_8_ == 4) {
        ResetMessageWindow_02043204(messageWindow);
        task->step_8_ = 100;
    } else if (task->step_8_ == 5) {
        task->currentStopId_c_ = *(unsigned short*)(zone3D + Enum_ov017_021a86d0_10164);
        if (task->selectedStopId_10_ == task->currentStopId_c_) {
            *(int*)(messageWindow + Enum_ov017_021a86d0_2456) = 1;
            func_ov017_021a933c(task, 0x65);
            func_0205ce50(task->choiceList_2c_);
            task->step_8_ = 6;
        } else {
            task->step_8_ = 99;
            UpdateStarflightStopMenuTask_ov017_021a86d0(task, queue);
        }
    } else if (task->step_8_ == 6) {
        if (*(int*)(messageWindow + Enum_ov017_021a86d0_2464) == 0) {
            *(int*)(messageWindow + Enum_ov017_021a86d0_2456) = 1;
            if (GetMessageChoice_020457e0(messageWindow) == 0) {
                func_ov017_021a933c(task, 0x66);
                task->step_8_ = 7;
            } else if (GetMessageChoice_020457e0(messageWindow) == 1) {
                func_ov017_021a933c(task, 0x67);
                task->step_8_ = 2;
            }
        }
    } else if (task->step_8_ == 7) {
        messageWindow[Enum_ov017_021a86d0_6574] = 0;
        if (*(int*)(messageWindow + Enum_ov017_021a86d0_2464) == 0) {
            task->step_8_ = 99;
            UpdateStarflightStopMenuTask_ov017_021a86d0(task, queue);
        }
    } else if (task->step_8_ == 99) {
        int storyChapter;
        int storyStep;
        unsigned char* flagManager = func_0205ec34();
        char* gameResources = (char*)GetGameResources();
        void* queueFromGameResources = *(void**)(gameResources + Enum_ov017_021a86d0_14076);
        unsigned char* zoneEntry = GetZoneEntry_0200fd0c(gameState);
        VectorizedMemset(zoneEntry, 0, 0x70);
        zoneEntry[4] = 1;
        zoneEntry[8] = 1;
        zoneEntry[9] = 1;
        ((signed char*)zoneEntry)[0xb] = -1;
        *(int*)(zoneEntry + 0x20) = -1;
        *(int*)(zoneEntry + 0x24) = -1;
        *(int*)(zoneEntry + 0x28) = -1;
        *(int*)(zoneEntry + 0x2c) = -1;
        *(short*)(zoneEntry + 0x1e) = -1;
        zoneEntry[0xc] = 0;
        *(short*)(zoneEntry + 0x6c) = -1;
        zoneEntry[7] = 1;
        DisableInputForDuration_020e1154((void*)0x1f4);
        if (task->currentStopId_c_ == task->selectedStopId_10_) {
            int isFieldStop = 1;
            switch (task->selectedStopId_10_) {
            case 0:
                break;
            case 1:
                isFieldStop = 0;
                *(unsigned short*)zoneEntry = 0x1198;
                *(short*)(zoneEntry + 0x1c) = 0;
                *(int*)(zoneEntry + 0x10) = -0xd000;
                *(int*)(zoneEntry + 0x14) = 0x4333;
                *(int*)(zoneEntry + 0x18) = -0xd000;
                break;
            case 2:
                *(unsigned short*)zoneEntry = 0x4e27;
                *(short*)(zoneEntry + 0x1c) = 0;
                *(int*)(zoneEntry + 0x10) = -0x2b000;
                *(int*)(zoneEntry + 0x14) = 0x14cc;
                *(int*)(zoneEntry + 0x18) = -0x22000;
                break;
            case 4:
                *(unsigned short*)zoneEntry = 0x4e42;
                *(short*)(zoneEntry + 0x1c) = 0;
                *(int*)(zoneEntry + 0x10) = 0x4000;
                *(int*)(zoneEntry + 0x14) = 0x14cc;
                *(int*)(zoneEntry + 0x18) = 0x41000;
                break;
            case 3:
                *(unsigned short*)zoneEntry = 0x10cd;
                *(short*)(zoneEntry + 0x1c) = 0x3244;
                isFieldStop = 0;
                *(int*)(zoneEntry + 0x10) = 0;
                *(int*)(zoneEntry + 0x14) = -0x6ccc;
                *(int*)(zoneEntry + 0x18) = 0;
                break;
            case 5:
                *(unsigned short*)zoneEntry = 0x1130;
                *(short*)(zoneEntry + 0x1c) = 0x3244;
                isFieldStop = 0;
                *(int*)(zoneEntry + 0x10) = 0;
                *(int*)(zoneEntry + 0x14) = -0x5ccc;
                *(int*)(zoneEntry + 0x18) = 0x1000;
                break;
            }
            int position[3];
            SetStarflightStop_ov017_021d1c2c(task->selectedStopId_10_, 0);
            SendStarflightDestination_ov017_021d1dc0(task->selectedStopId_10_, 0, position, 0, 0);
            SetZoneEntry_0200fcfc(gameState, zoneEntry);
            unsigned char* zoneLoadTask = *(unsigned char**)(gameResources + Enum_ov017_021a86d0_14092);
            ResetZoneLoadTask_ov017_0219e310(zoneLoadTask, 0);
            AppendToQueue_020469b4((Queue_0201bdac_2*)queueFromGameResources, (QueueNode_0201bdac*)zoneLoadTask);
            if (isFieldStop) {
                QueueArrivalEffectTask_ov017_021a65c4(gameResources, 1, 0);
            }
        } else {
            unsigned char* eventTask = *(unsigned char**)(gameResources + Enum_ov017_021a86d0_14132);
            ResetEventTask_ov017_021baedc(eventTask, 1);
            int firstEventId = 0;
            int secondEventId = 0;
            switch (task->currentStopId_c_) {
            case 0:
                break;
            case 2:
                if (task->selectedStopId_10_ == 4) {
                    firstEventId = 0x733c;
                } else {
                    firstEventId = 0x734b;
                }
                break;
            case 4:
                if (task->selectedStopId_10_ == 2) {
                    firstEventId = 0x733f;
                } else {
                    firstEventId = 0x734c;
                }
                break;
            case 1:
                zone3D[Enum_ov017_021a86d0_10271] = 1;
                firstEventId = 0x7342;
                break;
            case 3:
                zone3D[Enum_ov017_021a86d0_10271] = 1;
                firstEventId = 0x7345;
                break;
            case 5:
                zone3D[Enum_ov017_021a86d0_10271] = 1;
                firstEventId = 0x7348;
                break;
            }
            switch (task->selectedStopId_10_) {
            case 0:
                break;
            case 2:
                secondEventId = 0x733d;
                break;
            case 4:
                secondEventId = 0x7340;
                break;
            case 1:
                secondEventId = 0x7343;
                break;
            case 3:
                secondEventId = 0x7346;
                break;
            case 5:
                secondEventId = 0x7349;
                break;
            }
            storyChapter = GetStoryChapter_0201079c((char*)gameState);
            storyStep = GetStoryStep_020107d0((char*)gameState);
            int storySubStep = GetStorySubStep_02010804((char*)gameState);
            if (storyChapter == 10 && storyStep == 8 && storySubStep == 1) {
                if (task->isSterling_14_ == 0 && task->selectedStopId_10_ == 1 &&
                    func_0206dfb0((int)flagManager, flagManager + 0x8c, 4) &&
                    func_0206dfb0((int)flagManager, flagManager + 0x8c, 5) &&
                    func_0206dfb0((int)flagManager, flagManager + 0x8c, 6) &&
                    func_0206dfb0((int)flagManager, flagManager + 0x8c, 7) &&
                    func_0206dfb0((int)flagManager, flagManager + 0x8c, 8) &&
                    func_0206dfb0((int)flagManager, flagManager + 0x8c, 9) &&
                    func_0206dfb0((int)flagManager, flagManager + 0x8c, 10)) {
                    secondEventId = 0x7080;
                }
            } else if (storyChapter == 0x11 && storyStep == 1 && storySubStep == 1 && task->isSterling_14_ == 1 && task->selectedStopId_10_ == 3) {
                if (func_0206dfb0((int)flagManager, flagManager + 0x8c, 0x15)) {
                    secondEventId = 0x721a;
                }
            }
            if (firstEventId == 0) {
                firstEventId = secondEventId;
                secondEventId = 0;
            }
            if (func_ov017_021a01b4(gameResources, firstEventId)) {
                zone3D[Enum_ov017_021a86d0_10271] = 1;
            }
            *(unsigned short*)(eventTask + 8) = firstEventId;
            func_ov017_021bbbf8(eventTask, secondEventId);
            AppendToQueue_020469b4((Queue_0201bdac_2*)queueFromGameResources, (QueueNode_0201bdac*)eventTask);
            int position[3];
            SetStarflightStop_ov017_021d1c2c(task->selectedStopId_10_, 0);
            SendStarflightDestination_ov017_021d1dc0(task->selectedStopId_10_, 0, position, firstEventId, secondEventId);
        }
        task->step_8_ = 100;
        ResetMessageWindow_02043204(messageWindow);
    } else if (task->step_8_ == 100 && *(int*)(messageWindow + Enum_ov017_021a86d0_2464) == 0) {
        ResetMessageWindow_02043204(messageWindow);
        func_0205ce50(task->choiceList_2c_);
        EnablePlayerControl_020397c0(gameState->GetProtagonist());
        func_ov017_021a92a0(task);
        task->isFinished_1_ = 1;
    }
}
