#define R(j,u) (u)
#include <globaldefs.h>

struct MenuLayout_0207fd88;
extern "C" unsigned int CopyMenuLayoutBGScreenDataToVRAM_0207fd88(MenuLayout_0207fd88*);
extern "C" void DrawDefeatedMonsterPage_ov014_02185c90(char*);

// USA: CopyDefeatedMonsterListToVRAM_ov014_02186dc8
extern "C" ARM void CopyDefeatedMonsterListToVRAM_ov014_02186dc8(char* defeatedMonsterList) {
    if (*(unsigned char*)(defeatedMonsterList + 0x17a) != 0) {
        CopyMenuLayoutBGScreenDataToVRAM_0207fd88((MenuLayout_0207fd88*)(*(unsigned int*)(defeatedMonsterList + 0xc0)));
    }
    DrawDefeatedMonsterPage_ov014_02185c90(defeatedMonsterList);
}
