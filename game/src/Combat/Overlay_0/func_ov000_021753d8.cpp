#include <globaldefs.h>

struct Struct_ov000_02184288_5 { int unknown_0_; int listedEnemyCount_4_; };
extern struct Struct_ov000_02184288_5 data_ov000_02184288;

#if defined(jpn)
enum { Enum_ov000_021753d8_7452 = 0x1f54 };
#else
enum { Enum_ov000_021753d8_7452 = 0x1d1c };
#endif

// USA: GetListedEnemyGroupRow_ov000_021753d8
extern "C" ARM int GetListedEnemyGroupRow_ov000_021753d8(void* battleUI, int enemyTargetSlot) {
    char* battleUIBytes = (char*)battleUI;
    int groupRow = -1;
    int previousGroupIndex = -1;
    int i;
    for (i = 0; i < data_ov000_02184288.listedEnemyCount_4_; i++) {
        int groupIndex = *(int*)(battleUIBytes + i * 4 + Enum_ov000_021753d8_7452);
        if (previousGroupIndex != groupIndex) {
            previousGroupIndex = groupIndex;
            groupRow++;
        }
        if (enemyTargetSlot == i) break;
    }
    return groupRow;
}
