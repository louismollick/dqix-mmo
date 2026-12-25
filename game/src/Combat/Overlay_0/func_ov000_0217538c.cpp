#include <globaldefs.h>

struct Struct_ov000_02184288_5 { int unknown_0_; int listedEnemyCount_4_; };
extern struct Struct_ov000_02184288_5 data_ov000_02184288;

#if defined(jpn)
enum { Enum_ov000_0217538c_7452 = 0x1f54 };
#else
enum { Enum_ov000_0217538c_7452 = 0x1d1c };
#endif

// USA: CountListedEnemyGroups_ov000_0217538c
extern "C" ARM int CountListedEnemyGroups_ov000_0217538c(void* battleUI) {
    char* battleUIBytes = (char*)battleUI;
    int previousGroupIndex = -1;
    int groupCount = 0;
    for (int i = 0; i < data_ov000_02184288.listedEnemyCount_4_; i++) {
        int groupIndex = *(int*)(battleUIBytes + i * 4 + Enum_ov000_0217538c_7452);
        if (previousGroupIndex != groupIndex) {
            previousGroupIndex = groupIndex;
            groupCount++;
        }
    }
    return groupCount;
}
