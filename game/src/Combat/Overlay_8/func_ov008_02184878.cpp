#if defined(jpn)
#define R(j,u) (j)
#define data_ov005_0215cd20 data_ov005_0215e100
#define data_ov014_021894b8 data_ov014_0218a2f8
#define data_ov015_02193cfc data_ov015_0219482c
#define data_ov015_02194078 data_ov015_02194bb8
#define func_ov008_02188730 func_ov008_02189444
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>

struct TextWindowManager_0205d1e0;
extern "C" void ClearTextWindowManagerBGScreenData_0205d1e0(struct TextWindowManager_0205d1e0*);
struct TextWindowManager_0205d228;
extern "C" void DrawTextWindows_0205d228(struct TextWindowManager_0205d228*);
struct TextWindowManager_0205d274;
extern "C" void FlushTextWindowManagerBGScreenData_0205d274(struct TextWindowManager_0205d274*);
extern "C" void func_ov008_02188730(void* arg0);
extern "C" void func_ov008_02188934(void* arg0);
struct Struct_ov008_02184878;
extern "C" void func_ov008_021889f8(struct Struct_ov008_02184878* arg0);
extern "C" void DrawBattleRecordsMenuCursor_ov008_02188870(void* battleRecords);
extern "C" void DrawAccoladeDisplay_ov023_021eb4b8(void* display);

// USA: DrawBattleRecords2D_ov008_02184878
extern "C" ARM void DrawBattleRecords2D_ov008_02184878(char* battleRecords) {
    signed char state = *(signed char*)(battleRecords + 0xb10);
    if (state == 0 || state == 1 || state == 0xe) return;
    if (*(void**)(battleRecords + 0xb08) == 0) {
        ClearTextWindowManagerBGScreenData_0205d1e0((TextWindowManager_0205d1e0*)(battleRecords + 0x130));
        DrawTextWindows_0205d228((TextWindowManager_0205d228*)(battleRecords + 0x130));
        FlushTextWindowManagerBGScreenData_0205d274((TextWindowManager_0205d274*)(battleRecords + 0x130));
    }
    if (*(int*)(battleRecords + 0xb24) == 1) return;
    if (*(signed char*)(battleRecords + 0xb10) == 3 && *(unsigned char*)(battleRecords + 0xb11) < 1) return;
    func_ov008_02188730(battleRecords);
    func_ov008_02188934(battleRecords);
    func_ov008_021889f8((struct Struct_ov008_02184878*)battleRecords);
    DrawBattleRecordsMenuCursor_ov008_02188870(battleRecords);
    if (*(void**)(battleRecords + 0xb08) != 0) {
        DrawAccoladeDisplay_ov023_021eb4b8(*(void**)(battleRecords + 0xb08));
    }
}
