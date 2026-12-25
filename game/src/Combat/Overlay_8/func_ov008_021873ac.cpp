#include "Combat/TryApplyElemFields.h"
#define R(j,u) (u)
#include <globaldefs.h>
#include "std_library_functions.h"

struct TextWindowManager_0205d5d0;
extern "C" void func_ov008_02187278(void* arg0, char* arg1, int arg2, void* arg3);

struct Struct_ov008_02184968 {
    char unknown_0_[0xb8];
    char* pTextBuffer_b8_;
    char unknown_bc_[0xb18 - 0xbc];
    int flags_b18_;
};

// USA: RefreshBattleRecordsPlayTimeText_ov008_021873ac
extern "C" ARM void RefreshBattleRecordsPlayTimeText_ov008_021873ac(struct Struct_ov008_02184968* battleRecords, int playTimeIndex) {
    if (playTimeIndex == 0) {
        if (!(battleRecords->flags_b18_ & 0x800)) return;
        memset(battleRecords->pTextBuffer_b8_, 0, R(0x800,0x960));
        func_ov008_02187278(battleRecords, battleRecords->pTextBuffer_b8_, playTimeIndex, 0);
        SetTextWindowText_0205d5d0((struct TextWindowManager_0205d5d0*)((char*)battleRecords + 0x130), 1, (int)battleRecords->pTextBuffer_b8_, 1, 0);
        battleRecords->flags_b18_ &= ~0x800;
    } else if (playTimeIndex == 1) {
        if (!(battleRecords->flags_b18_ & 0x1000)) return;
        memset(battleRecords->pTextBuffer_b8_, 0, R(0x800,0x960));
        func_ov008_02187278(battleRecords, battleRecords->pTextBuffer_b8_, playTimeIndex, 0);
        SetTextWindowText_0205d5d0((struct TextWindowManager_0205d5d0*)((char*)battleRecords + 0x130), 2, (int)battleRecords->pTextBuffer_b8_, 1, 0);
        battleRecords->flags_b18_ &= ~0x1000;
    }
}
