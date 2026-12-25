#define R(j,u) (u)
#include <globaldefs.h>

struct TextWindowManager_0205d2bc;
extern "C" void CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc(struct TextWindowManager_0205d2bc*);
extern "C" void CopyBattleRecordsToVRAM_ov008_02184968(void* battleRecords);

struct Struct_ov008_0218946c_2 { char unknown_0_[R(0x95, 0x99)]; signed char unknown_99_; };
struct Struct_ov008_0218946c_3 { char unknown_0_[R(0x97, 0x9b)]; signed char unknown_9b_; };
struct Struct_ov008_0218946c { char unknown_0_[R(0xeb8, 0xec0)]; unsigned char unknown_ec0_0_ : 1; };

// USA: func_ov008_0218946c
extern "C" ARM void func_ov008_0218946c(char* arg0) {
    if (((struct Struct_ov008_0218946c_2*)(arg0 + 0xe00))->unknown_99_ != 0) {
        CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc((struct TextWindowManager_0205d2bc*)(arg0 + 0x18));
    }
    if (((struct Struct_ov008_0218946c_3*)(arg0 + 0xe00))->unknown_9b_ == 0) return;
    if (!((struct Struct_ov008_0218946c*)arg0)->unknown_ec0_0_) return;
    CopyBattleRecordsToVRAM_ov008_02184968(arg0 + 0x2a8);
}
