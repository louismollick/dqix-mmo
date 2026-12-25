#include "Combat/TryApplyElemFields.h"
#include <globaldefs.h>
#if defined(jpn)
#define LOW_REGION(j, u) (j)
#else
#define LOW_REGION(j, u) (u)
#endif

#include "std_library_functions.h"
#include "Graphics/BGLayer.h"

struct TextWindowManager_0205d5d0;
extern "C" void func_ov008_02187278(void* arg0, char* arg1, int arg2, void* arg3);
extern "C" void CopyAccoladeDisplayToVRAM_ov023_021eb4f4(char* display);
struct TextWindowManager_0205d2bc;
extern "C" void CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc(struct TextWindowManager_0205d2bc*);
struct Struct_ov008_02184968;
extern "C" void RefreshBattleRecordsPlayTimeText_ov008_021873ac(struct Struct_ov008_02184968* battleRecords, int playTimeIndex);

struct Struct_ov008_02184968_2 {
    char unknown_0_[0xb8];
    char* pTextBuffer_b8_;
    char unknown_bc_[0xb08 - 0xbc];
    char* pAccoladeDisplay_b08_;
    char unknown_b0c_[0xb10 - 0xb0c];
    signed char state_b10_;
    char unknown_b11_[0xb18 - 0xb11];
    int flags_b18_;
    char unknown_b1c_[0xb24 - 0xb1c];
    int unknown_b24_;
};

// USA: CopyBattleRecordsToVRAM_ov008_02184968
extern "C" ARM void CopyBattleRecordsToVRAM_ov008_02184968(struct Struct_ov008_02184968_2* battleRecords) {
    if (battleRecords->state_b10_ == 0 || battleRecords->state_b10_ == 1 || battleRecords->state_b10_ == 0xe) return;

    if (battleRecords->unknown_b24_ == 0) {
        ((BGLayer*)((char*)battleRecords + 0xd0))->UploadIndexBuffer((const void*)(0));
    }
    if (battleRecords->pAccoladeDisplay_b08_ != 0) {
        CopyAccoladeDisplayToVRAM_ov023_021eb4f4(battleRecords->pAccoladeDisplay_b08_);
        return;
    }

    if (battleRecords->flags_b18_ & 0x800) {
        memset(battleRecords->pTextBuffer_b8_, 0, LOW_REGION(0x800, 0x960));
        func_ov008_02187278(battleRecords, battleRecords->pTextBuffer_b8_, 0, 0);
#if defined(jpn)
        SetTextWindowText_0205d5d0((struct TextWindowManager_0205d5d0*)((char*)battleRecords + 0x130), 1, (int)battleRecords->pTextBuffer_b8_, 1);
#else
        SetTextWindowText_0205d5d0((struct TextWindowManager_0205d5d0*)((char*)battleRecords + 0x130), 1, (int)battleRecords->pTextBuffer_b8_, 1, 0);
#endif
        battleRecords->flags_b18_ &= ~0x800;
    }

    RefreshBattleRecordsPlayTimeText_ov008_021873ac((struct Struct_ov008_02184968*)battleRecords, 1);
    CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc((struct TextWindowManager_0205d2bc*)((char*)battleRecords + 0x130));
}
