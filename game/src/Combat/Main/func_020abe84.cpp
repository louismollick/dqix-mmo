#include <globaldefs.h>

#if defined(jpn)
enum { Enum_020abe84_30192 = 0x73b0 };
#else
enum { Enum_020abe84_30192 = 0x75f0 };
#endif
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "GameState/BattleRecordSnapshot.h"

struct Struct_020abe84 {
    unsigned int defeatCount_0_0_ : 10;
    unsigned int unknown_1_2_ : 22;
};

struct Struct_020abe84_2 {
    unsigned char unknown_0_[Enum_020abe84_30192];
    Struct_020abe84 unknown_75f0_[308];
};

static inline unsigned int inline_020abe84(const Struct_020abe84* arg0) { return arg0->defeatCount_0_0_; }

extern "C" int GetBattleRecords_020ac4c0(void*);
extern "C" void AddDefeatedMonsterListCount_020a0460(BattleRecords_02061c04*, unsigned int);
extern "C" int SetBattleRecords_020ac494(void*);

// USA: SetDefeatedMonsterListEntries_020abe84
extern "C" ARM int SetDefeatedMonsterListEntries_020abe84(void* arg0, short* monsterIds, Struct_020abe84* entries, int count) {
    BattleRecords_02061c04 records;
    Struct_020abe84* monsterListEntries = reinterpret_cast<Struct_020abe84_2*>(GameState::GetInstance())->unknown_75f0_;
    int newMonsterCount = 0;
    int i;
    for (i = 0; i < count; i++) {
        short entryIndex = (short)(monsterIds[i] - 1);
        Struct_020abe84* entry = &entries[i];
        if (entryIndex < 0) continue;
        if (entryIndex >= 0x134) continue;
        if (inline_020abe84(&monsterListEntries[entryIndex]) == 0 && entry->defeatCount_0_0_ != 0) {
            newMonsterCount++;
        }
        memcpy(&monsterListEntries[entryIndex], entry, sizeof(*entry));
    }
    GetBattleRecords_020ac4c0(&records);
    AddDefeatedMonsterListCount_020a0460(&records, newMonsterCount);
    SetBattleRecords_020ac494(&records);
    return 1;
}
