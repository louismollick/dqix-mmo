#include <globaldefs.h>

#if defined(jpn)
#define REGION_OFFSET_0 0x47d
#else
#define REGION_OFFSET_0 0x43d
#endif


extern "C" int RebuildBattleMenuWindowText_ov000_02176e3c(int battleUI, void* panel, int windowId, int panelCount, int enemyTargetCount, int hasCursorMark);

struct Struct_ov000_02184288 { int unknown_0_; int listedEnemyCount_4_; int pBattleUI_8_; };
extern struct Struct_ov000_02184288 data_ov000_02184288;
extern int data_ov000_02183ff0;

// USA: RebuildCursorMarkedWindowText_ov000_02170078
extern "C" ARM void RebuildCursorMarkedWindowText_ov000_02170078(char* panel) {
    signed char windowId = *(signed char*)(panel + REGION_OFFSET_0);
    if (windowId >= 0) {
        int battleUI = data_ov000_02184288.pBattleUI_8_;
        if (battleUI != 0) {
            RebuildBattleMenuWindowText_ov000_02176e3c(battleUI, panel, windowId, data_ov000_02183ff0, data_ov000_02184288.listedEnemyCount_4_, 1);
        }
        *(signed char*)(panel + REGION_OFFSET_0) = -1;
    }
}
