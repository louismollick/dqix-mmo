#include "GameState/BattleRecordSnapshot.h"
#include <globaldefs.h>

extern "C" int GetBattleRecords_020ac4c0(void* records);

extern "C" PlayTime_020ac4f8 GetPlayTimeWithElapsedTime_ov023_021e8fe8(PlayTime_020ac4f8 playTime, int isMultiplayerTime);
struct Struct_0209cf44 {
    int unknown_0_;
    union {
        int unknown_0_;
        float unknown1_0_;
        Struct_0209cf44* unknown2_0_;
    } unknown_4_;
};

extern "C" void SetScriptRefInt_ov017_021d6134(Struct_0209cf44* value, int number);

// USA: SetScriptRefsToMultiplayerTime_ov023_021e9c54
extern "C" ARM int SetScriptRefsToMultiplayerTime_ov023_021e9c54(void* args) {
    Struct_0209cf44* scriptRefs = (Struct_0209cf44*)args;
    BattleRecords_02061c04 records;
    GetBattleRecords_020ac4c0(&records);

    PlayTime_020ac4f8 multiplayerTime = GetPlayTimeWithElapsedTime_ov023_021e8fe8(records.playTimes_0_.multiplayerTime_4_, 1);

    SetScriptRefInt_ov017_021d6134(&scriptRefs[0], multiplayerTime.hours_0_);
    SetScriptRefInt_ov017_021d6134(&scriptRefs[1], multiplayerTime.minutes_2_);
    return 1;
}
