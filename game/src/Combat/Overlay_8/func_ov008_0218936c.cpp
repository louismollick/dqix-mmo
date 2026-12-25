#define R(j,u) (u)
#include <globaldefs.h>

extern "C" void UpdateTextWindowManager_0205d0e0(void* windowManager, int ticks);
extern "C" void UpdateBattleRecordsDialogLoad_ov008_021895a8(void* battleRecordsDialog);
extern "C" void UpdateBattleRecordsDialog_ov008_02189c70(void* battleRecordsDialog);
extern "C" void func_ov008_0218af80(void* arg0);
extern "C" void UpdateBattleRecords_ov008_02184754(void* battleRecords);
extern "C" void func_ov008_0218b084(void* arg0);

struct Struct_ov008_0218936c {
    char unknown_0_[R(0xe95, 0xe99)];
    signed char unknown_e99_;
    signed char unknown_e9a_;
    signed char unknown_e9b_;
    char unknown_e9c_[R(0xeb0 - 0xe98, 0xeb8 - 0xe9c)];
    unsigned char unknown_eb8_;
};

// USA: func_ov008_0218936c
extern "C" ARM unsigned char func_ov008_0218936c(Struct_ov008_0218936c* arg0, unsigned int arg1) {
    UpdateTextWindowManager_0205d0e0((char*)arg0 + 0x18, arg1);
    switch (arg0->unknown_e99_) {
    case 0:
        UpdateBattleRecordsDialogLoad_ov008_021895a8(arg0);
        break;
    case 1:
        UpdateBattleRecordsDialog_ov008_02189c70(arg0);
        break;
    case 2:
        arg0->unknown_e9a_ = 0;
        break;
    }
    switch (arg0->unknown_e9b_) {
    case 0:
        func_ov008_0218af80(arg0);
        break;
    case 1:
        UpdateBattleRecords_ov008_02184754((char*)arg0 + 0x2a8);
        break;
    case 2:
        func_ov008_0218b084(arg0);
        break;
    }
    return arg0->unknown_eb8_;
}
