#include <globaldefs.h>
#include "GameState/GameState.h"
#include "std_library_functions.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

struct GameResources;
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void* func_020d6c00(void);
extern "C" void MoveOwnMembersToPattyList_ov017_021b6c78(void);
struct Struct_02018300_3;
extern "C" void DisablePlayerControl_020397cc(struct Struct_02018300_3* object, int standStill);
extern "C" void OpenPlayerConnectingWindow_ov017_021afb8c(char* joinTask, char* joiningPlayerName);
extern "C" void* __clear(void* arg0, int arg1);
extern "C" void func_02042764(char* arg0, void* arg1, int arg2);
extern "C" void func_ov017_0218b5c0(int arg0, int arg1);
extern "C" void SetLoadingIndicator_020daf9c(int isShown, int isFadeWaitSkipped, int isScreenBlanked, int isMainScreenForced);
extern "C" void func_ov017_0219aa5c(unsigned char* arg0);
extern "C" int GetArrowSprites_ov017_0218d268(void* gameResources);
struct Struct_020966cc;
extern "C" void func_020966cc(struct Struct_020966cc* arg0);
extern "C" void SetGlobalFlags_020466e4(unsigned int* globalFlags, unsigned int mask);

// USA: StartPlayerJoin_ov017_021afcec
extern "C" ARM int StartPlayerJoin_ov017_021afcec(unsigned char* joinTask) {
#if defined(jpn)
 enum {Enum_ov017_021afcec_644=0x214};
#else
 enum {Enum_ov017_021afcec_644=0x284};
#endif
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    unsigned char* messageWindow = (unsigned char*)GetMessageWindow_020421a0();
    unsigned int* globalFlags = (unsigned int*)func_020d6c00();

    if (joinTask[9] == 2) {
        MoveOwnMembersToPattyList_ov017_021b6c78();
    }
    if (joinTask[Enum_ov017_021afcec_644] != 0) {
        GameObject* currentLeader = gameState->GetUnknownGameObject();
        if (currentLeader != NULL) {
            DisablePlayerControl_020397cc((struct Struct_02018300_3*)currentLeader, 0);
        }
    }
    if (joinTask[9] != 2) {
        OpenPlayerConnectingWindow_ov017_021afb8c((char*)joinTask, (char*)joinTask + 0xe);
#if defined(jpn)
        strcpy(gameResources->unknown_435c_[joinTask[0xc]], (char*)joinTask + 0xe);

#else
        char* storedName = gameResources->unknown_435c_[joinTask[0xc]];
        char decodedName[0x30];
        __clear(decodedName, 0x30);
        func_02042764((char*)joinTask + 0xe, decodedName, 1);
        strcpy(storedName, decodedName);

#endif
    }
    SetFlags04(gameResources, 0x40);
    func_ov017_0218b5c0(0, -1);
    SetLoadingIndicator_020daf9c(1, 1, 0, 1);
#if defined(jpn)
    messageWindow[0x17ff] |= 4;
#else
    messageWindow[0x1000 + 0x9d0] = 1;
#endif

    func_ov017_0219aa5c((unsigned char*)gameResources);
    func_020966cc((struct Struct_020966cc*)GetArrowSprites_ov017_0218d268(gameResources));
    SetGlobalFlags_020466e4(globalFlags, 0x40000);
    return 1;
}
