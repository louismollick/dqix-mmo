#include <globaldefs.h>
#if defined(jpn)
enum { Enum_020ac020_30192 = 0x73b0 };
#else
enum { Enum_020ac020_30192 = 0x75f0 };
#endif

#include "std_library_functions.h"
#include "GameState/GameState.h"

// USA: GetDefeatedMonsterListEntries_020ac020
extern "C" ARM int GetDefeatedMonsterListEntries_020ac020(void* arg0, short* monsterIds, int* entries, int count) {
    int* monsterListEntries = (int*)((char*)GameState::GetInstance() + Enum_020ac020_30192);
    int i;
    for (i = 0; i < count; i++) {
        short monsterId = monsterIds[i];
        if (monsterId >= 1 && monsterId <= 0x134) {
            monsterId = monsterId - 1;
            memcpy(&entries[i], &monsterListEntries[monsterId], sizeof(int));
        }
    }
    return 1;
}
