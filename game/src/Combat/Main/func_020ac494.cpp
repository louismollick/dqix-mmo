#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"

// USA: SetBattleRecords_020ac494
extern "C" ARM int SetBattleRecords_020ac494(void* records) {
    int* recordsBase = (int*)((char*)GameState::GetInstance() + 0x104);
    memcpy((char*)(recordsBase + 0x1d00) + 0x3c, records, 0xb0);
    return 1;
}
