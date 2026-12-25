#if defined(jpn)
#define R(j,u) (j)
#define data_ov008_0218b490 data_ov008_0218c0f1
#define data_ov014_021896d4 data_ov014_0218a4e4
#define data_ov014_0218981c data_ov014_0218a5fc
#define data_ov015_02193d20 data_ov015_02194850
#define data_ov015_02193fe0 data_ov015_02194b20
#define data_ov015_02194052 data_ov015_02194b92
#define data_ov015_02194078 data_ov015_02194bb8
#define data_ov015_0219415c data_ov015_02194c9c
#define data_ov015_02194160 data_ov015_02194ca0
#define data_ov015_02194167 data_ov015_02194ca7
#define func_ov008_0218aee4 func_ov008_0218bb50
#else
#define R(j,u) (u)
#endif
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
