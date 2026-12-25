#include <globaldefs.h>
#if defined(jpn)
enum { Enum_02072d58_14076 = 0x34ec, Enum_02072d58_336 = 0x144 };
#else
enum { Enum_02072d58_14076 = 0x36fc, Enum_02072d58_336 = 0x150 };
#endif
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

extern "C" void FormatPartyMemberAnimationName_02072c9c(int memberIndex, char* animationName);

struct QueueNode_02015438;
extern "C" int GetQueueHeadType_02046b24(struct QueueNode_02015438** queue);

extern char data_020f0cff[];

// USA: FormatPartyMemberAnimationNames_02072d58
extern "C" ARM void FormatPartyMemberAnimationNames_02072d58(int memberIndex, char* animationName, char* extraAnimationName) {
    FormatPartyMemberAnimationName_02072c9c(memberIndex, animationName);

    int gameResources = ((int)GetGameResources());
    struct QueueNode_02015438** queue = *(struct QueueNode_02015438***)((char*)gameResources + Enum_02072d58_14076);
    int var2 = 0;

    if (GetQueueHeadType_02046b24(queue) == 0xa) {
        GameObject* combatant = GameState::GetInstance()->GetCombatantByIndex(memberIndex);
        if (combatant != NULL) {
            var2 = *(unsigned char*)(*(int*)((char*)combatant + 0x138) + 0x26);
        }
    }

    if (var2 != 0) {
        sprintf(extraAnimationName, data_020f0cff, animationName, 0x62);
        sprintf(animationName, data_020f0cff, animationName, 0x66);
    } else {
        sprintf(animationName, data_020f0cff, animationName, 0x6e);
        sprintf(extraAnimationName, data_020f0cff, animationName, 0x65);
    }

    GameObject* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), memberIndex);
    if (partyMemberBase == NULL) {
        return;
    }

    int memberData = *(int*)((char*)partyMemberBase + Enum_02072d58_336);
    struct Struct_02072d58 {
        unsigned char gender_0_0_ : 1;
        unsigned char unknown_0_1_ : 7;
    };
    struct Struct_02072d58* genderByte = (struct Struct_02072d58*)(memberData + 0x49c);

    if (genderByte->gender_0_0_ == 1) {
        animationName[0] = 0x77;
    }
}
