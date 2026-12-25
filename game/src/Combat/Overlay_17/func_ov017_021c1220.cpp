#include <globaldefs.h>

extern "C" void CopyBattleRecordsToVRAM_ov008_02184968(void* battleRecords);

// USA: CopyBattleRecordsTaskToVRAM_ov017_021c1220
extern "C" ARM void CopyBattleRecordsTaskToVRAM_ov017_021c1220(void* task) {
    void* battleRecords = *(void**)((char*)task + 0x1c);
    if (battleRecords) CopyBattleRecordsToVRAM_ov008_02184968(battleRecords);
}
