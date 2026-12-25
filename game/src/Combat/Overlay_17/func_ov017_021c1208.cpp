#include <globaldefs.h>

extern "C" void DrawBattleRecords3D_ov008_02184918(void* battleRecords);

// USA: DrawBattleRecordsTask3D_ov017_021c1208
extern "C" ARM void DrawBattleRecordsTask3D_ov017_021c1208(void* task) {
    void* battleRecords = *(void**)((char*)task + 0x1c);
    if (battleRecords) DrawBattleRecords3D_ov008_02184918(battleRecords);
}
