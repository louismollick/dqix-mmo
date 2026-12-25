#define R(j,u) (u)
#include <globaldefs.h>

struct TextWindowManager_0205d1e0;
extern "C" void ClearTextWindowManagerBGScreenData_0205d1e0(struct TextWindowManager_0205d1e0*);
struct TextWindowManager_0205d228;
extern "C" void DrawTextWindows_0205d228(struct TextWindowManager_0205d228*);
struct TextWindowManager_0205d274;
extern "C" void FlushTextWindowManagerBGScreenData_0205d274(struct TextWindowManager_0205d274*);
extern "C" void FillBGUnderTextWindows_0205da88(void*, int, int, int);
extern "C" void func_ov008_0218aee4(void* arg0);
extern "C" void DrawBattleRecords2D_ov008_02184878(void* battleRecords);

struct Struct_ov008_02189404 { char unknown_0_[R(0xeb8, 0xec0)]; unsigned char unknown_ec0_0_ : 1; };

// USA: func_ov008_02189404
extern "C" ARM void func_ov008_02189404(char* arg0) {
    ClearTextWindowManagerBGScreenData_0205d1e0((struct TextWindowManager_0205d1e0*)(arg0 + 0x18));
    DrawTextWindows_0205d228((struct TextWindowManager_0205d228*)(arg0 + 0x18));
    FillBGUnderTextWindows_0205da88(arg0 + 0x18, 1, 2, 1);
    FlushTextWindowManagerBGScreenData_0205d274((struct TextWindowManager_0205d274*)(arg0 + 0x18));
    func_ov008_0218aee4(arg0);
    if (*(signed char*)(arg0 + R(0xe97, 0xe9b)) == 0) return;
    if (!((struct Struct_ov008_02189404*)arg0)->unknown_ec0_0_) return;
    DrawBattleRecords2D_ov008_02184878(arg0 + 0x2a8);
}
