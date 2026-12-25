#include <globaldefs.h>
extern unsigned char g_fileScratchSpace[0x30000];

#if defined(jpn)
enum { Enum_ov017_0219bfb4_9196 = 0x240c, Enum_ov017_0219bfb4_610 = 0x282, Enum_ov017_0219bfb4_10118 = 0x27c6, Enum_ov017_0219bfb4_10116 = 0x27c4, Enum_ov017_0219bfb4_10120 = 0x27c8, Enum_ov017_0219bfb4_10100 = 0x27b4, Enum_ov017_0219bfb4_10164 = 0x27f4, Enum_ov017_0219bfb4_10166 = 0x27f6, Enum_ov017_0219bfb4_92 = 0x28, Enum_ov017_0219bfb4_2400 = 0x800 };
#else
enum { Enum_ov017_0219bfb4_9196 = 0x23ec, Enum_ov017_0219bfb4_610 = 0x262, Enum_ov017_0219bfb4_10118 = 0x2786, Enum_ov017_0219bfb4_10116 = 0x2784, Enum_ov017_0219bfb4_10120 = 0x2788, Enum_ov017_0219bfb4_10100 = 0x2774, Enum_ov017_0219bfb4_10164 = 0x27b4, Enum_ov017_0219bfb4_10166 = 0x27b6, Enum_ov017_0219bfb4_92 = 0x5c, Enum_ov017_0219bfb4_2400 = 0x960 };
#endif

#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Resource/GameResources.h"
#include "NitroSDK/OverlayId.h"
#include "World/Object3D.h"
#include "Filesystem/FileIO.h"

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif


struct Struct_02013fb4;
struct Struct_020a8170;
struct Struct_020a83fc;
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
struct StringList_020727d8;
struct MenuTask_0206f81c_2;
struct Struct_0206f81c_3;
struct Struct_0206f81c_4;
struct Struct_0206f81c_5;
struct Struct_ov017_0219bfb4;

struct Struct_020a83fc_2 {
    char unknown_0_[0x1a];
    unsigned short shipZoneId_1a_;
    unsigned short shipFeatureId_1c_;
    char unknown_1e_[2];
    int shipX_20_;
    int shipZ_24_;
};

extern "C" void* func_0202ae18(void);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" void* func_0205ec34(void);
extern "C" void* GetParty_02010828(GameState* gameState);
extern "C" void* GetZoneEntry_0200fd0c(GameState* gameState);
extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);
extern "C" int func_0206e558(void* arg0);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);
extern "C" void __clear(void* arg0, unsigned int arg1);
extern "C" void func_020a8170(Struct_020a8170* arg0);
extern "C" void func_020a818c(void* arg0, SafeAllocator* arg1);
extern "C" void func_020a8304(void* arg0);
extern "C" Struct_020a83fc_2* func_020a83fc(Struct_020a83fc* arg0, int arg1);
extern "C" void QueueShipPositionPacket_ov017_021d1a18(short shipZoneId, short shipFeatureId, int isShipAtSea, int arg3);
extern "C" void SetStarflightStop_ov017_021d1c2c(unsigned char starflightStop, unsigned short arg1);
extern "C" void InitZoneEntry_02070378(char* zoneEntry);
extern "C" void ResetZoneLoadTask_ov017_0219e310(unsigned char* task, int isFullReset);
extern "C" void AppendToQueue_020469b4(Queue_0201bdac_2* queue, QueueNode_0201bdac* node);
extern "C" void func_02017d7c(void* arg0);
extern "C" void ClearFadeInOnMove_02039d58(unsigned char* object);
extern "C" void SetFadeInOnMove_02039d48(unsigned char* object);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" int SendPartyToTemple_ov017_0219ff58(void* gameResources, int isFieldTravel, int isLoadQueued, int isPartyRestored);
extern "C" void ResetMenuTask_ov017_021b2174(unsigned char* node);
extern "C" void SetMenuTaskFileName_ov017_021b2ba0(MenuTask_0206f81c_2* menuTask, char* fileName);
extern "C" void SetMenuTaskSetupFunction_ov017_021b2bd0(void* menuTask, int setupFunction, int overlayId);
extern "C" void SetMenuTaskFadeOutSkipped_ov017_021b2bf4(Struct_0206f81c_3* menuTask, unsigned int isFadeOutSkipped);
extern "C" void SetMenuTaskFieldHideSkipped_ov017_021b2c0c(Struct_0206f81c_4* menuTask, unsigned int isFieldHideSkipped);
extern "C" void SetMenuTaskScreenResetOnClose_ov017_021b2bdc(Struct_0206f81c_5* menuTask, unsigned int isScreenReset);
extern "C" void ResetStringList_020727d8(StringList_020727d8* stringList);
extern "C" int GetStoryChapter_0201079c(char* gameState);
extern "C" void LoadStringById_02072928(void* stringList, Struct_02013fb4* scriptData, int scriptSize, int stringId, void* destination, unsigned char skippedStringCount);
extern "C" int CompareStrings_020d3018(const char* left, const char* right);
extern "C" int ParseDecimal_02005a94(signed char* string);
extern "C" void func_ov017_021ba90c(Struct_ov017_0219bfb4* arg0);
extern "C" void func_ov004_021689d8(SafeAllocator* arg0, void* arg1);

extern char data_ov017_021d75d0;
extern char data_ov017_021d75dc;
extern char data_ov017_021d75fa;

static inline unsigned char inline_ov017_0219bfb4(int arg0, int arg1) {
    return arg0 * 4 + arg1;
}

// USA: SendPartyToReturnZone_ov017_0219bfb4
extern "C" ARM void SendPartyToReturnZone_ov017_0219bfb4(int visitType, unsigned short zoneId) {
    GameResources* gameResources = GetGameResources();
    GameState* gameState = GameState::GetInstance();
    char* party = (char*)GetParty_02010828(gameState);
    char* zoneEntry = (char*)GetZoneEntry_0200fd0c(gameState);
    void* wireless = func_0202ae18();
    char* zone = (char*)GetZone3D_02012fe4();
    unsigned char* flagManager = (unsigned char*)func_0205ec34();
    char* activeGrotto = zone + Enum_ov017_0219bfb4_9196;
    Queue_0201bdac_2* queue = (Queue_0201bdac_2*)gameResources->unknown_ptr_array_36fc[0];
    unsigned char* zoneLoadTask = (unsigned char*)gameResources->unknown_ptr_array_36fc[4];
    unsigned char* churchTask = (unsigned char*)gameResources->unknown_ptr_array_371c[4];
    BackgroundLoader::GetInstance()->MaybeFreeAllocations();

    unsigned short returnZoneId = zoneId;
    if (zoneId == 0) {
        returnZoneId = *(int*)(party + 0x2c94);
    }

    if (IsLocalWirelessGuest_0202c540(wireless)) {
        func_0206e558(flagManager);
    }
    if (visitType == 2) {
        activeGrotto[Enum_ov017_0219bfb4_610] = 0;
    }
    if (visitType == 2 && IsNotLocalWirelessGuest_0202c508(wireless)) {
        if (func_0206dfb0((int)flagManager, flagManager + 0x8c, 0x2b)) {
            char buffer[0x533];
            __clear(buffer, 0x533);
            SafeAllocator allocator;
            allocator.ResetAllocatorPointer();
            allocator.CreateTypeA(buffer, 0x533);
            char zoomDestinations[0x10];
            func_020a8170((Struct_020a8170*)zoomDestinations);
            func_020a818c(zoomDestinations, &allocator);
            func_020a8304(zoomDestinations);
            Struct_020a83fc_2* zoomDestination = func_020a83fc((Struct_020a83fc*)zoomDestinations, returnZoneId);
            if (zoomDestination) {
                *(unsigned short*)(zone + Enum_ov017_0219bfb4_10118) = zoomDestination->shipZoneId_1a_;
                *(unsigned short*)(zone + Enum_ov017_0219bfb4_10116) = zoomDestination->shipFeatureId_1c_;
                zone[Enum_ov017_0219bfb4_10120] = 0;
                Vector3i shipPosition = *(Vector3i*)(zone + Enum_ov017_0219bfb4_10100);
                shipPosition.x = zoomDestination->shipX_20_;
                shipPosition.z = zoomDestination->shipZ_24_;
                *(Vector3i*)((int*)(zone + Enum_ov017_0219bfb4_10100)) = *(Vector3i const*)((int*)&shipPosition);
                QueueShipPositionPacket_ov017_021d1a18(zoomDestination->shipZoneId_1a_, zoomDestination->shipFeatureId_1c_, 0, 1);
            }
            allocator.Destroy();
        }
        if (returnZoneId == 0x119a) {
            *(unsigned short*)(zone + Enum_ov017_0219bfb4_10164) = 1;
            *(unsigned short*)(zone + Enum_ov017_0219bfb4_10166) = 0;
            SetStarflightStop_ov017_021d1c2c(1, 0);
        }
    }

    if (zoneLoadTask[2] == 0) {
        InitZoneEntry_02070378(zoneEntry);
        *(unsigned short*)zoneEntry = returnZoneId;
        zoneEntry[0xc] = 0;
        ResetZoneLoadTask_ov017_0219e310(zoneLoadTask, 0);
        AppendToQueue_020469b4(queue, (QueueNode_0201bdac*)zoneLoadTask);
    } else if (zoneLoadTask[3] == 0) {
        InitZoneEntry_02070378(zoneEntry);
        *(unsigned short*)zoneEntry = returnZoneId;
        zoneEntry[0xc] = 0;
    }

    func_02017d7c(zone);
    ((unsigned char*)zoneEntry)[0x6e] |= 0x20;
    for (int i = 0; i < *(unsigned char*)(party + 0xf7c); i++) {
        GameObject* member = gameState->GetPartyMemberByIndex(*(unsigned char*)(party + i + 0xf78));
        if (member) {
            if (i == 0) {
                ClearFadeInOnMove_02039d58((unsigned char*)member);
                member->obj3D_.SetInheritedAlpha(0x1f);
            } else {
                SetFadeInOnMove_02039d48((unsigned char*)member);
                member->obj3D_.SetInheritedAlpha(0);
            }
        }
    }

    if (churchTask[2] != 0) {
        return;
    }

    char* messageWindow = (char*)GetMessageWindow_020421a0();
    memset(*(void**)(messageWindow + Enum_ov017_0219bfb4_92), 0, Enum_ov017_0219bfb4_2400);
    ResetMessageWindow_02043204(messageWindow);
    if (SendPartyToTemple_ov017_0219ff58(gameResources, 0, 0, 1)) {
        unsigned char* menuTask = (unsigned char*)gameResources->unknown_ptr_array_3afc[0x14];
        ResetMenuTask_ov017_021b2174(menuTask);
        SetMenuTaskFileName_ov017_021b2ba0((MenuTask_0206f81c_2*)menuTask, &data_ov017_021d75d0);
        SetMenuTaskSetupFunction_ov017_021b2bd0(menuTask, (int)func_ov004_021689d8, OVERLAY_ID(4));
        SetMenuTaskFadeOutSkipped_ov017_021b2bf4((Struct_0206f81c_3*)menuTask, 1);
        SetMenuTaskFieldHideSkipped_ov017_021b2c0c((Struct_0206f81c_4*)menuTask, 1);
        SetMenuTaskScreenResetOnClose_ov017_021b2bdc((Struct_0206f81c_5*)menuTask, 0);
        AppendToQueue_020469b4(queue, (QueueNode_0201bdac*)menuTask);
        return;
    }

    BackgroundLoader::AddLockGlobal();
    unsigned int fileSize = 0;
    LoadFileIntoMemory(&data_ov017_021d75dc, &g_fileScratchSpace, &fileSize);
    if (fileSize == 0) {
        BackgroundLoader::RemoveLockGlobal();
        return;
    }

    char stringList[8];
    ResetStringList_020727d8((StringList_020727d8*)stringList);
    char messageNumberText[8];
    __clear(messageNumberText, 8);
    short stringId = *(int*)(party + 0x2c94);
    if (zoneId != 0) {
        stringId = zoneId;
    }
    int storyChapter = GetStoryChapter_0201079c((char*)gameState);
    for (int i = 0; i < 3; i++) {
        unsigned char firstChapterTextIndex = inline_ov017_0219bfb4(i, 0);
        unsigned char lastChapterTextIndex = inline_ov017_0219bfb4(i, 1);
        char firstChapterText[8];
        __clear(firstChapterText, 8);
        char lastChapterText[8];
        __clear(lastChapterText, 8);
        LoadStringById_02072928(stringList, (Struct_02013fb4*)&g_fileScratchSpace, fileSize, stringId, firstChapterText, firstChapterTextIndex);
        LoadStringById_02072928(stringList, (Struct_02013fb4*)&g_fileScratchSpace, fileSize, stringId, lastChapterText, lastChapterTextIndex);
        int firstChapter = 0;
        int lastChapter = 0;
        if (CompareStrings_020d3018(firstChapterText, &data_ov017_021d75fa)) {
            firstChapter = ParseDecimal_02005a94((signed char*)firstChapterText);
        }
        if (CompareStrings_020d3018(lastChapterText, &data_ov017_021d75fa)) {
            lastChapter = ParseDecimal_02005a94((signed char*)lastChapterText);
        }
        int isChapterMatched = 0;
        if (firstChapter == 0 && lastChapter == 0) {
            isChapterMatched = 1;
        } else if (storyChapter >= firstChapter && storyChapter <= lastChapter) {
            isChapterMatched = 1;
        }
        if (isChapterMatched) {
            unsigned char messageTextIndex;
            if (gameState->IsMorningDayOrEvening()) {
                messageTextIndex = (unsigned int)i * 4 + 2;
            } else {
                messageTextIndex = (unsigned int)i * 4 + 3;
            }
            LoadStringById_02072928(stringList, (Struct_02013fb4*)&g_fileScratchSpace, fileSize, stringId, messageNumberText, messageTextIndex);
            break;
        }
    }
    BackgroundLoader::RemoveLockGlobal();

    signed char messageNumber = 1;
    if (CompareStrings_020d3018(messageNumberText, &data_ov017_021d75fa)) {
        messageNumber = ParseDecimal_02005a94((signed char*)messageNumberText);
    }
    if (messageNumber != 3) {
        func_ov017_021ba90c((Struct_ov017_0219bfb4*)churchTask);
        churchTask[0x20] = visitType;
        churchTask[0x21] = messageNumber;
        AppendToQueue_020469b4(queue, (QueueNode_0201bdac*)churchTask);
    }
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
