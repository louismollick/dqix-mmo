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

// USA: func_ov023_021ea044
extern "C" ARM int func_ov023_021ea044(void* arg0) {
    Struct_0209cf44* var0 = (Struct_0209cf44*)arg0;
    BattleRecords_02061c04 var1;
    GetBattleRecords_020ac4c0(&var1);

    PlayTime_020ac4f8 var2 = GetPlayTimeWithElapsedTime_ov023_021e8fe8(var1.unknown_68_.multiplayerTime_4_, 1);

    SetScriptRefInt_ov017_021d6134(&var0[0], var2.hours_0_);
    SetScriptRefInt_ov017_021d6134(&var0[1], var2.minutes_2_);
    return 1;
}
