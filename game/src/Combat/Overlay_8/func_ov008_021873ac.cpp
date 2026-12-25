#include "Combat/TryApplyElemFields.h"
#if defined(jpn)
#define R(j,u) (j)
#define func_ov012_02189d68 func_ov012_0218a804
#define data_ov009_0218ac04 data_ov009_0218bb6c
#define data_ov013_02187d94 data_ov013_02188cd0
#define func_ov012_0218432c func_ov012_021853a0
#define func_ov012_0218adac func_ov012_0218bba0
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "std_library_functions.h"

struct TextWindowManager_0205d5d0;
#if defined(jpn)
#else
#endif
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
#if defined(jpn)
        SetTextWindowText_0205d5d0((struct TextWindowManager_0205d5d0*)((char*)battleRecords + 0x130), 1, (int)battleRecords->pTextBuffer_b8_, 1);
#else
        SetTextWindowText_0205d5d0((struct TextWindowManager_0205d5d0*)((char*)battleRecords + 0x130), 1, (int)battleRecords->pTextBuffer_b8_, 1, 0);
#endif
        battleRecords->flags_b18_ &= ~0x800;
    } else if (playTimeIndex == 1) {
        if (!(battleRecords->flags_b18_ & 0x1000)) return;
        memset(battleRecords->pTextBuffer_b8_, 0, R(0x800,0x960));
        func_ov008_02187278(battleRecords, battleRecords->pTextBuffer_b8_, playTimeIndex, 0);
#if defined(jpn)
        SetTextWindowText_0205d5d0((struct TextWindowManager_0205d5d0*)((char*)battleRecords + 0x130), 2, (int)battleRecords->pTextBuffer_b8_, 1);
#else
        SetTextWindowText_0205d5d0((struct TextWindowManager_0205d5d0*)((char*)battleRecords + 0x130), 2, (int)battleRecords->pTextBuffer_b8_, 1, 0);
#endif
        battleRecords->flags_b18_ &= ~0x1000;
    }
}
