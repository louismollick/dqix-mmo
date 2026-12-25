#include <globaldefs.h>

extern "C" void DrawBattleRecords2D_ov008_02184878(void* battleRecords);

// USA: DrawBattleRecordsTask2D_ov017_021c11f0
extern "C" ARM void DrawBattleRecordsTask2D_ov017_021c11f0(void* task) {
    void* battleRecords = *(void**)((char*)task + 0x1c);
    if (battleRecords) DrawBattleRecords2D_ov008_02184878(battleRecords);
}
